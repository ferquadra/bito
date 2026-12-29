#include <Arduino.h>
#include <nvs.h>
#include "bito_merienda.h"
#include "bito_identidad.h"

namespace Merienda {
namespace {
Escena actual;
bool escritura;
}

void guardar() {
  if (!escritura) return;
  Apetito dato = {Vida::estado().id, actual.actividadComida, actual.comidas, 0};
  dato.crc = dato.comprobar();
  nvs_handle_t espacio = 0;
  if (nvs_open(BITO_FAST_TEST ? "bito_ensayo" : "bito_vida", NVS_READWRITE, &espacio) != ESP_OK)
    return;
  nvs_set_blob(espacio, "m", &dato, sizeof(dato));
  nvs_commit(espacio);
  nvs_close(espacio);
}

void iniciar(uint64_t id, bool puedeEscribir, uint64_t actividad, uint8_t etapa) {
  actual = {};
  escritura = puedeEscribir;
  const uint64_t base = etapa == Vida::HUEVO ? 0 : actividad;
  actual.reiniciar(base, 0, 0);
  nvs_handle_t espacio = 0;
  const bool abierto =
      nvs_open(BITO_FAST_TEST ? "bito_ensayo" : "bito_vida", NVS_READWRITE, &espacio) == ESP_OK;
  Apetito leido = {};
  size_t tam = sizeof(leido);
  const bool hay = abierto && nvs_get_blob(espacio, "m", &leido, &tam) == ESP_OK &&
                   tam == sizeof(leido) && leido.valida() && leido.id == id &&
                   leido.actividadComida <= actividad;
  if (abierto) nvs_close(espacio);
  if (hay) actual.reiniciar(leido.actividadComida, leido.comidas, 0);
  else guardar();
}

void desdeCero(uint64_t actividad) {
  actual.reiniciar(actividad, 0, 0);
  guardar();
}

const Escena &escena() { return actual; }
Escena &mutableEscena() { return actual; }

void guardarSiCome() {
  if (actual.comidaNueva) guardar();
}

void informar() {
  Serial.printf("merienda_fase=%u hambre_ms=%llu comidas=%u fruta=%d\n", unsigned(actual.fase),
                (unsigned long long)actual.hambre(Vida::estado().actividadMs),
                unsigned(actual.comidas), actual.frutaVisible());
}
}  // namespace Merienda
