#include <Arduino.h>
#include <nvs.h>
#include "bito_config.h"
#include "bito_diario.h"

namespace Diario {
namespace {
Libreta actual;
bool escritura = false, cambio = false;
uint32_t ultimoMs = 0, guardadoMs = 0, restoMs = 0, fallas = 0;
// Propio y separado de "bito_vida".
const char *espacioNvs() { return BITO_FAST_TEST ? "bito_diario_e" : "bito_diario"; }
}  // namespace

void guardar() {
  if (!escritura || !cambio) return;
  actual.crc = actual.comprobar();
  nvs_handle_t espacio = 0;
  if (nvs_open(espacioNvs(), NVS_READWRITE, &espacio) != ESP_OK) {
    ++fallas;
    return;
  }
  const bool bien = nvs_set_blob(espacio, "d", &actual, sizeof(actual)) == ESP_OK && nvs_commit(espacio) == ESP_OK;
  nvs_close(espacio);
  if (bien) cambio = false;
  else ++fallas;
}

void iniciar(uint64_t vida, uint32_t cuidados, bool apagado, bool puedeEscribir) {
  escritura = puedeEscribir;
  Libreta leida = {};
  size_t tam = sizeof(leida);
  nvs_handle_t espacio = 0;
  bool hay = false;
  if (nvs_open(espacioNvs(), NVS_READWRITE, &espacio) == ESP_OK) {
    hay = nvs_get_blob(espacio, "d", &leida, &tam) == ESP_OK && tam == sizeof(leida) && leida.valida();
    nvs_close(espacio);
  }
  actual = hay ? leida : Libreta::nueva(vida, cuidados);
  actual.mudar(vida, cuidados);
  // La primera vez no cuenta: no se sabe qué pasó antes.
  if (hay && apagado) actual.apagon();
  cambio = true;
  ultimoMs = guardadoMs = millis();
  guardar();
}

void actualizar(uint32_t ahora) {
  restoMs += ahora - ultimoMs;
  ultimoMs = ahora;
  if (restoMs >= 1000) {
    actual.pasar(restoMs / 1000);
    restoMs %= 1000;
    cambio = true;
  }
  if (ahora - guardadoMs >= GUARDA_MS) {
    guardadoMs = ahora;
    guardar();
  }
}

const Libreta &libreta() { return actual; }
void mimo() { ++actual.mimos; cambio = true; }
void regalo() { ++actual.regalos; cambio = true; }
void cancion() { ++actual.canciones; cambio = true; }
void libro() { ++actual.libros; cambio = true; }
void tormenta() { ++actual.tormentas; cambio = true; }

void informar() {
  Serial.printf("diario apagones=%u despierto_s=%u record_s=%u mimos=%u regalos=%u canciones=%u libros=%u "
                "tormentas=%u fallas=%u\n",
                unsigned(actual.apagones), unsigned(actual.despiertoS), unsigned(actual.recordS),
                unsigned(actual.mimos), unsigned(actual.regalos), unsigned(actual.canciones),
                unsigned(actual.libros), unsigned(actual.tormentas), unsigned(fallas));
}
}  // namespace Diario
