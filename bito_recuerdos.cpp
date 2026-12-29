#include <Arduino.h>
#include <nvs.h>
#include "bito_recuerdos.h"
#include "bito_config.h"
#include "bito_identidad.h"

namespace Recuerdos {
namespace {
Libro actual;
bool escritura;

void guardar() {
  if (!escritura) return;
  actual.crc = actual.comprobar();
  nvs_handle_t espacio = 0;
  if (nvs_open(BITO_FAST_TEST ? "bito_ensayo" : "bito_vida", NVS_READWRITE, &espacio) != ESP_OK)
    return;
  nvs_set_blob(espacio, "r", &actual, sizeof(actual));
  nvs_commit(espacio);
  nvs_close(espacio);
}
}  // namespace

void iniciar(uint64_t id, bool puedeEscribir) {
  actual = {};
  escritura = puedeEscribir;
  actual.id = id;
  nvs_handle_t espacio = 0;
  const bool abierto =
      nvs_open(BITO_FAST_TEST ? "bito_ensayo" : "bito_vida", NVS_READWRITE, &espacio) == ESP_OK;
  Libro leido = {};
  size_t tam = sizeof(leido);
  const bool hay = abierto && nvs_get_blob(espacio, "r", &leido, &tam) == ESP_OK &&
                   tam == sizeof(leido) && leido.valida() && leido.id == id;
  if (abierto) nvs_close(espacio);
  if (hay) actual = leido;
  else guardar();
}

const Libro &libro() { return actual; }

bool anotar(Marca marca) {
  bool cambio = false;
  if (!(actual.marcas & marca)) {
    actual.marcas |= marca;
    cambio = true;
  }
  if (marca == PASEO && actual.paseos < UINT32_MAX) {
    ++actual.paseos;
    cambio = true;
  }
  if (marca == MERIENDA && actual.comidas < UINT32_MAX) {
    ++actual.comidas;
    cambio = true;
  }
  if (cambio) guardar();
  return cambio;
}

void informar() {
  Serial.printf("recuerdos=%u paseos=%u comidas_recuerdo=%u\n", unsigned(actual.marcas),
                unsigned(actual.paseos), unsigned(actual.comidas));
}
}  // namespace Recuerdos
