#include <Arduino.h>
#include <Preferences.h>
#include <esp_timer.h>
#include <esp_sleep.h>
#include "bito_energia.h"

namespace Bateria {
namespace {
constexpr uint8_t ADC_BAT = 0;
constexpr int CAPACIDAD = 144;
struct Muestra {
  uint32_t segundo;
  uint16_t mv;
  bool luz, canto;
};
Muestra registros[CAPACIDAD];
int indice = 0, cantidad = 0;
int64_t ultima = 0;
Energia estado;
Preferences memoria;
bool persistencia = false;

void medir(bool luz, bool canto) {
  uint32_t suma = 0;
  for (int i = 0; i < 8; ++i) suma += analogReadMilliVolts(ADC_BAT);
  const uint16_t mv = suma * 3 / 8;
  ultima = esp_timer_get_time();
  registros[indice] = {uint32_t(ultima / 1000000), mv, luz, canto};
  indice = (indice + 1) % CAPACIDAD;
  if (cantidad < CAPACIDAD) ++cantidad;
  const bool anterior = estado.critica;
  estado.medir(mv, canto, BITO_ENSAYO_BLOQUEO);
  if (anterior != estado.critica) {
    if (!persistencia || !memoria.putBool("critica", estado.critica)) {
      Serial.println("Bateria: no se pudo guardar transicion");
      if (anterior) estado.restaurar(true);
    }
  }
}
}  // namespace

void iniciar() {
  analogSetPinAttenuation(ADC_BAT, ADC_11db);
  if (BITO_ENSAYO_BLOQUEO) {
    persistencia = memoria.begin("bito-energia", false);
    if (!persistencia) Serial.println("Bateria: NVS no disponible");
    estado.restaurar(persistencia && memoria.getBool("critica", false));
  }
  if (bloqueada()) return;
  medir(false, false);
  // No mostrar el reloj durante la confirmación de un arranque crítico.
  if (BITO_ENSAYO_BLOQUEO && estado.filtrada && estado.filtrada <= BITO_BAT_CRITICA) {
    for (int i = 0; i < 2; ++i) {
      delay(500);
      medir(false, false);
    }
  }
}

void actualizar(bool luz, bool canto) {
  const int64_t dt = esp_timer_get_time() - ultima;
  const Muestra &previa = registros[(indice + CAPACIDAD - 1) % CAPACIDAD];
  if (dt >= (canto ? 1000000 : 5000000) ||
      ((previa.luz != luz || previa.canto != canto) && dt >= 100000))
    medir(luz, canto);
}

uint64_t hastaControlUs() {
  const int64_t intervalo = estado.baja || estado.filtrada <= BITO_BAT_BAJA
                                ? 60000000LL : 900000000LL;
  const int64_t falta = intervalo - (esp_timer_get_time() - ultima);
  return falta > 0 ? uint64_t(falta) : 0;
}

bool baja() { return estado.baja; }
bool bloqueada() { return BITO_ENSAYO_BLOQUEO && estado.critica; }
uint16_t milivoltios() {
  return cantidad ? registros[(indice + CAPACIDAD - 1) % CAPACIDAD].mv : 0;
}
uint16_t filtrada() { return estado.filtrada; }
void esperarRecarga() {
  // No armar botones ni IMU. Si falla light-sleep, conservar el intervalo
  // para que un fallo no se confunda con varios minutos de carga.
  esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
  while (bloqueada()) {
    const int64_t fin = esp_timer_get_time() + 60000000LL;
    if (esp_sleep_enable_timer_wakeup(60000000ULL) == ESP_OK) esp_light_sleep_start();
    esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_TIMER);
    const int64_t falta = fin - esp_timer_get_time();
    if (falta > 0) delay(uint32_t(falta / 1000) + 1);
    medir(false, false);
  }
}

void informar(bool historial) {
  Serial.printf("bat_mv=%u filtrada=%u baja=%d critica=%d ensayo=%d muestras=%d\n",
                registros[(indice + CAPACIDAD - 1) % CAPACIDAD].mv, estado.filtrada,
                baja(), bloqueada(), BITO_ENSAYO_BLOQUEO, cantidad);
  if (!historial) return;
  Serial.println("segundo,mV,luz,PA");
  for (int i = 0; i < cantidad; ++i) {
    const Muestra &r = registros[(indice + CAPACIDAD - cantidad + i) % CAPACIDAD];
    Serial.printf("%u,%u,%d,%d\n", unsigned(r.segundo), r.mv, r.luz, r.canto);
  }
}
}  // namespace Bateria
