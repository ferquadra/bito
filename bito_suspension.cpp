#include <Arduino.h>
#include <driver/gpio.h>
#include <esp_sleep.h>
#include <esp_timer.h>
#include "bito_suspension.h"
#include "bito_movimiento.h"
#include "bito_audio.h"
#include "bito_energia.h"

// Bus de Hall compartido con el táctil. Solo lo usa el coordinador.
bool i2cLeer(uint8_t addr, uint8_t registro, uint8_t *datos, size_t cantidad);
bool i2cEscribir(uint8_t addr, uint8_t registro, uint8_t valor);

namespace Suspension {
namespace {
constexpr uint8_t QMI = 0x6B, CTRL1 = 2, CTRL2 = 3, CTRL7 = 8, CTRL8 = 9, CTRL9 = 10;
constexpr uint8_t CAL1_L = 11, CAL1_H = 12, STATUS_INT = 0x2D, STATUS1 = 0x2F;
constexpr gpio_num_t INT_IMU = GPIO_NUM_10;
constexpr uint8_t UMBRAL_MG = 140;
int salida = 0;
bool armada = false, prueba = false, midiendo = false;
uint32_t inicioPrueba = 0;
uint32_t ciclos = 0, aceptadas = 0, descartadas = 0, errores = 0;
int ultimaCausa = 0;
const char *despertoPor = "nada";

bool escribir(uint8_t reg, uint8_t valor) {
  return i2cEscribir(QMI, reg, valor);
}

bool leer(uint8_t reg, uint8_t &dato) {
  return i2cLeer(QMI, reg, &dato, 1);
}

bool reiniciar() {
  if (!escribir(0x60, 0xB0)) return false;
  delay(35);
  uint8_t resultado;
  return leer(0x4D, resultado) && resultado == 0x80 &&
         escribir(CTRL1, 0x40) && escribir(CTRL7, 0);
}

bool comando(uint8_t valor) {
  if (!escribir(CTRL9, valor)) return false;
  uint8_t estado = 0;
  for (int i = 0; i < 50; ++i) {
    if (!leer(STATUS_INT, estado)) return false;
    if (bool(estado & 0x80) == bool(valor)) return true;
    delay(1);
  }
  Serial.printf("QMI CTRL9=%02x sin confirmar STATUS_INT=%02x\n", valor, estado);
  return false;
}

// Wake-on-motion, acelerómetro solo, ±2 g, 128 Hz de bajo consumo.
// Comprobar el nivel de reposo al armar, antes de permitir la suspensión.
bool configurar(int pin, bool alto) {
  const uint8_t seleccion = (pin == 2 ? 0x40 : 0) | (alto ? 0x80 : 0);
  if (!reiniciar() || !escribir(CTRL8, 0x80) || !escribir(CTRL2, 0x0C) ||
      !escribir(CAL1_L, UMBRAL_MG) || !escribir(CAL1_H, seleccion | 24) ||
      !comando(0x08) || !comando(0) || !escribir(CTRL7, 1) ||
      !escribir(CTRL1, pin == 1 ? 0x48 : 0x50)) return false;
  // En la prueba inicial esperar las 24 muestras de inhibición a 128 Hz.
  delay(salida ? 12 : 230);
  uint8_t estado;
  if (!leer(STATUS1, estado)) return false;
  delay(2);
  if (!salida) Serial.printf("INT%d reposo=%d GPIO10=%d STATUS1=%02x\n",
                             pin, alto, digitalRead(INT_IMU), estado);
  return digitalRead(INT_IMU) == int(alto);
}

void apagar() {
  if (armada || midiendo) escribir(CTRL7, 0);
  armada = false;
  midiendo = false;
}

void fallo(const char *motivo) {
  apagar();
  salida = 0;
  ++errores;
  Serial.printf("QMI8658: %s; quedan temporizador y botones\n", motivo);
}

bool armar() {
  if (!salida) return false;
  if (!armada) {
    armada = true;
    if (!configurar(salida, false)) fallo("no se pudo armar INT");
  }
  return armada;
}

bool acelerometro() {
  midiendo = false;
  if (!reiniciar() || !escribir(CTRL2, 0x24) || !escribir(CTRL7, 1)) return false;
  // Esperar datos válidos en lugar de leer el valor de arranque 0x8000.
  for (int i = 0; i < 50; ++i) {
    uint8_t estado;
    delay(2);
    if (!leer(0x2E, estado)) return false;
    if (estado & 1) {
      // La primera indicación puede preceder a la actualización de AX..AZ.
      delay(6);
      midiendo = true;
      return true;
    }
  }
  return false;
}

bool muestra(int *mg) {
  uint8_t d[6];
  if (!i2cLeer(QMI, 0x35, d, sizeof(d))) return false;
  if (d[0] == 0 && d[1] == 0x80 && d[2] == 0 && d[3] == 0x80 &&
      d[4] == 0 && d[5] == 0x80) return false;
  for (int i = 0; i < 3; ++i) {
    const int16_t crudo = int16_t(d[i * 2] | (d[i * 2 + 1] << 8));
    mg[i] = int(crudo) * 1000 / 4096;
  }
  return true;
}

bool validar() {
  uint8_t estado;
  if (!leer(STATUS1, estado)) {
    fallo("sin estado de movimiento");
    return false;
  }
  if (!(estado & 4)) {
    fallo("INT sin evento de movimiento");
    return false;
  }
  // En WoM no hay muestras crudas. Volver a medida normal para corroborar
  // la agitación antes de encender la pantalla. Ventana máxima: 640 ms.
  if (!acelerometro()) {
    fallo("sin acelerometro");
    return false;
  }
  // Mientras continúa la agitación, WoM puede mantener INT alta. Revisar
  // la línea al salir de WoM, no en mitad del movimiento que la activó.
  const bool libre = !digitalRead(INT_IMU);
  if (prueba) Serial.printf("GPIO10 activo alto, STATUS1=%02x liberada=%d\n", estado, libre);
  if (!libre) {
    fallo("INT retenida tras salir de WoM");
    return false;
  }
  Agitacion filtro;
  bool ok = false;
  for (int i = 0; i < 64 && !ok; ++i) {
    int mg[3];
    if (!muestra(mg)) {
      fallo("lectura de ejes");
      return false;
    }
    ok = filtro.medir(mg[0], mg[1], mg[2]);
    if (!ok) delay(10);
  }
  apagar();
  if (ok) ++aceptadas;
  else ++descartadas;
  return ok;
}
}  // namespace

void iniciar() {
  pinMode(INT_IMU, INPUT_PULLDOWN);
  uint8_t id = 0;
  int mg[3];
  if (!leer(0, id) || id != 5) return fallo("WHO_AM_I incorrecto");
  armada = true;
  const bool listo = acelerometro();
  if (!listo || !muestra(mg)) {
    Serial.printf("QMI listo=%d ", listo);
    for (int reg : {1,2,3,8,9,0x2D,0x2E,0x2F,0x35,0x36,0x37,0x38,0x39,0x3A,0x4D}) {
      uint8_t dato = 0;
      if (leer(reg, dato)) Serial.printf("%02x:%02x ", reg, dato);
    }
    Serial.println();
    if (!escribir(CTRL7, 0) || !escribir(CTRL1, 0x40) || !escribir(CTRL2, 0x24) ||
        !escribir(4, 0x54) || !escribir(CTRL7, 3)) return fallo("configuracion Hall");
    delay(80);
    if (!muestra(mg)) return fallo("sin muestra con configuracion Hall");
  }
  Serial.printf("QMI8658 id=%02x mg=%d,%d,%d\n", id, mg[0], mg[1], mg[2]);
  // Identificar el cableado en vigilia: el GPIO debe seguir ambas polaridades.
  for (int pin = 1; pin <= 2; ++pin) {
    if (configurar(pin, true) && configurar(pin, false)) {
      salida = pin;
      break;
    }
  }
  if (!salida) return fallo("GPIO10 no sigue las polaridades de INT1/INT2");
  apagar();
  Serial.printf("QMI8658 INT%d en GPIO10; m prueba 30 s sin suspender\n", salida);
}

void probarMovimiento() {
  if (!salida) iniciar();
  prueba = armar();
  inicioPrueba = millis();
  informar();
}

void terminarPrueba() {
  if (prueba) apagar();
  prueba = false;
}

void atenderPrueba() {
  if (!prueba) return;
  if (millis() - inicioPrueba >= 30000) {
    terminarPrueba();
    informar();
  } else if (digitalRead(INT_IMU)) {
    validar();
    prueba = armar();
    informar();
  }
}

bool dormir(uint64_t esperaUs, int mas, int menos, int tactil, bool conMovimiento) {
  const bool siesta = tactil >= 0;
  const gpio_num_t t = gpio_num_t(siesta ? tactil : 0);
  const int64_t inicio = esp_timer_get_time();
  if (!digitalRead(mas) || !digitalRead(menos) || !AudioBito::pausar()) {
    delay(5);
    return false;
  }
  const gpio_num_t a = gpio_num_t(mas), b = gpio_num_t(menos);
  const int64_t proximoControl = inicio + Bateria::hastaControlUs();
  const bool movimiento = conMovimiento && armar();
  if (!conMovimiento) apagar();
  const int64_t limite = inicio + int64_t(esperaUs);
  const int64_t restante = (limite < proximoControl ? limite : proximoControl) - esp_timer_get_time();
  if (restante < 20000) {
    apagar();
    AudioBito::reanudar();
    delay(20);
    return false;
  }
  bool listo = gpio_wakeup_enable(a, GPIO_INTR_LOW_LEVEL) == ESP_OK &&
               gpio_wakeup_enable(b, GPIO_INTR_LOW_LEVEL) == ESP_OK &&
               esp_sleep_enable_gpio_wakeup() == ESP_OK &&
               esp_sleep_enable_timer_wakeup(uint64_t(restante)) == ESP_OK;
  if (siesta && listo) {
    // El CST816 avisa con pulsos bajos. Conservar el pin como entrada al dormir.
    gpio_sleep_sel_dis(t);
    if (gpio_wakeup_enable(t, GPIO_INTR_LOW_LEVEL) != ESP_OK) {
      ++errores;
      Serial.println("El tactil no admite despertar; quedan movimiento y botones");
    }
  }
  if (movimiento && gpio_wakeup_enable(INT_IMU, GPIO_INTR_HIGH_LEVEL) != ESP_OK)
    fallo("GPIO10 no admite despertar");
  const esp_err_t resultado = listo ? esp_light_sleep_start() : ESP_FAIL;
  ultimaCausa = resultado == ESP_OK ? int(esp_sleep_get_wakeup_cause()) : -1;
  gpio_wakeup_disable(a);
  gpio_wakeup_disable(b);
  if (siesta) gpio_wakeup_disable(t);
  if (movimiento) gpio_wakeup_disable(INT_IMU);
  esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_GPIO);
  esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_TIMER);
  AudioBito::reanudar();
  if (resultado == ESP_OK) ++ciclos;
  Bateria::actualizar(false, false);
  if (Bateria::bloqueada()) {
    apagar();
    return false;
  }
  if (siesta && resultado == ESP_OK && ultimaCausa == int(ESP_SLEEP_WAKEUP_GPIO)) {
    // El pulso del táctil dura cerca de 1 ms: al volver ya pasó. Si no fueron
    // los botones ni el movimiento, fue la pantalla.
    const bool boton = !digitalRead(mas) || !digitalRead(menos);
    despertoPor = boton ? "boton" : armada && digitalRead(INT_IMU) ? "movimiento" : "pantalla";
    apagar();
    return true;
  }
  const bool gesto = armada && digitalRead(INT_IMU) && digitalRead(mas) && digitalRead(menos);
  if (gesto) return validar();
  apagar();
  if (resultado != ESP_OK) {
    if (++errores == 1) Serial.printf("Light-sleep: %d\n", int(resultado));
    delay(100);
  }
  return false;
}

void prepararVigilia() {
  if (prueba || armada || midiendo) return;
  acelerometro();
}

bool leerMg(int mg[3]) {
  if (prueba || armada || !midiendo) return false;
  return muestra(mg);
}

void informar() {
  Serial.printf("imu_int=%d gpio10=%d prueba=%d ciclos=%u causa=%d agitaciones=%u descartes=%u errores=%u desperto=%s\n",
                salida, digitalRead(INT_IMU), prueba, unsigned(ciclos), ultimaCausa,
                unsigned(aceptadas), unsigned(descartadas), unsigned(errores), despertoPor);
}
}  // namespace Suspension
