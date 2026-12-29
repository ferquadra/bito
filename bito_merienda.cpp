#include <Arduino.h>
#include <nvs.h>
#include "bito_merienda.h"
#include "bito_identidad.h"

namespace Merienda {
namespace {
Escena actual;
bool escritura;
const char *espacioNvs() { return BITO_FAST_TEST ? "bito_ensayo" : "bito_vida"; }
}

void guardar() {
  if (!escritura) return;
  Apetito dato = {Vida::estado().id, actual.actividadComida, actual.comidas, 0};
  dato.crc = dato.comprobar();
  nvs_handle_t espacio = 0;
  if (nvs_open(espacioNvs(), NVS_READWRITE, &espacio) != ESP_OK) return;
  nvs_set_blob(espacio, "m", &dato, sizeof(dato));
  nvs_commit(espacio);
  nvs_close(espacio);
}

void guardarAvisos() {
  if (!escritura) return;
  if (!actual.avisoCambio) return;
  actual.avisoCambio = false;
  Aviso dato = {};
  dato.id = Vida::estado().id;
  dato.actividadComida = actual.actividadComida;
  dato.version = 1;
  dato.ofertaConsumida = actual.ofertaConsumida ? 1 : 0;
  dato.fraseHambre = actual.fraseHambre ? 1 : 0;
  dato.crc = dato.comprobar();
  nvs_handle_t espacio = 0;
  if (nvs_open(espacioNvs(), NVS_READWRITE, &espacio) != ESP_OK) return;
  nvs_set_blob(espacio, "h", &dato, sizeof(dato));
  nvs_commit(espacio);
  nvs_close(espacio);
}

void iniciar(uint64_t id, bool puedeEscribir, uint64_t actividad, uint8_t etapa) {
  actual = {};
  escritura = puedeEscribir;
  const uint64_t base = etapa == Vida::HUEVO ? 0 : actividad;
  actual.reiniciar(base, 0, 0);
  nvs_handle_t espacio = 0;
  const bool abierto = nvs_open(espacioNvs(), NVS_READWRITE, &espacio) == ESP_OK;
  Apetito leido = {};
  size_t tam = sizeof(leido);
  const bool hay = abierto && nvs_get_blob(espacio, "m", &leido, &tam) == ESP_OK &&
                   tam == sizeof(leido) && leido.valida() && leido.id == id &&
                   leido.actividadComida <= actividad;
  Aviso aviso = {};
  size_t tamAviso = sizeof(aviso);
  const bool hayAviso = abierto && nvs_get_blob(espacio, "h", &aviso, &tamAviso) == ESP_OK &&
                        tamAviso == sizeof(aviso) && aviso.valida() && aviso.id == id;
  if (abierto) nvs_close(espacio);
  if (hay) actual.reiniciar(leido.actividadComida, leido.comidas, 0);
  else guardar();
  if (hay && hayAviso && aviso.actividadComida == actual.actividadComida) {
    actual.ofertaConsumida = aviso.ofertaConsumida != 0;
    actual.fraseHambre = aviso.fraseHambre != 0;
  } else if (hay && actual.hambre(actividad) >= OFERTA_MS) {
    // Partida migrada con hambre: la primera oferta queda silenciosa.
    actual.ofertaConsumida = true;
    actual.migradaHambre = true;
    actual.avisoCambio = true;
  }
  if (etapa != Vida::HUEVO && actual.hambre(actividad) >= HAMBRE_MS) {
    const uint32_t espera = actual.azar ? actual.azar(ESCALON_MIN_MS, ESCALON_MAX_MS)
                                       : ESCALON_MIN_MS;
    actual.proximo = espera;
  }
}

void desdeCero(uint64_t actividad) {
  actual.reiniciar(actividad, 0, 0);
  guardar();
  actual.avisoCambio = true;
  guardarAvisos();
}

const Escena &escena() { return actual; }
Escena &mutableEscena() { return actual; }

void guardarSiCome() {
  if (actual.comidaNueva) {
    guardar();
    actual.avisoCambio = true;
    guardarAvisos();
  }
}

void informar() {
  Serial.printf("merienda_fase=%u hambre_ms=%llu comidas=%u fruta=%d oferta=%d frase=%d\n",
                unsigned(actual.fase),
                (unsigned long long)actual.hambre(Vida::estado().actividadMs),
                unsigned(actual.comidas), actual.frutaVisible(),
                actual.ofertaConsumida, actual.fraseHambre);
}
}  // namespace Merienda
