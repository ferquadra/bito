#include <Arduino.h>
#include <nvs.h>
#include "bito_partitura.h"

namespace Partituras {
namespace {
Libro actual;
bool guardado;
int variante = 1;
bool fragmentoForzado = false;
}

void iniciar(uint64_t id, bool escritura) {
  actual = {};
  guardado = false;
  nvs_handle_t espacio = 0;
  const bool abierto = nvs_open(BITO_FAST_TEST ? "bito_ensayo" : "bito_vida", NVS_READWRITE, &espacio) == ESP_OK;
  Libro leido = {};
  size_t tam = sizeof(leido);
  const bool hay = abierto && nvs_get_blob(espacio, "p", &leido, &tam) == ESP_OK &&
                   tam == sizeof(leido) && leido.valida() && leido.id == id;
  if (hay) {
    actual = leido;
    guardado = true;
  } else {
    componerLibro(actual, id);
    if (escritura && abierto && actual.valida()) {
      Libro prueba = {};
      if (nvs_set_blob(espacio, "p", &actual, sizeof(actual)) == ESP_OK &&
          nvs_commit(espacio) == ESP_OK) {
        tam = sizeof(prueba);
        guardado = nvs_get_blob(espacio, "p", &prueba, &tam) == ESP_OK &&
                   tam == sizeof(prueba) && !memcmp(&prueba, &actual, sizeof(actual));
      }
      if (!guardado) Serial.println("Temas: fallo al verificar guardado");
    }
  }
  if (abierto) nvs_close(espacio);
}

const Libro &libro() { return actual; }
bool persistido() { return guardado; }
void pedirVariante(int v) { variante = v < 1 || v > VARIANTES ? 1 : v; }
int variantePedida() { return variante; }
void pedirFragmento(bool activo) { fragmentoForzado = activo; }
bool fragmentoPedido() { return fragmentoForzado; }

void informar() {
  Serial.printf("temas=%d generador_musica=%u temas_nvs=%d dur_ms=%d,%d,%d notas=%u,%u,%u frases=%u,%u,%u\n",
                TEMAS, unsigned(actual.generador), guardado,
                duracionMs(actual.temas[0]), duracionMs(actual.temas[1]), duracionMs(actual.temas[2]),
                actual.temas[0].cantidad, actual.temas[1].cantidad, actual.temas[2].cantidad,
                actual.temas[0].frases, actual.temas[1].frases, actual.temas[2].frases);
  Serial.printf("variantes=%d variante=%d\n", VARIANTES, variante);
}
}  // namespace Partituras
