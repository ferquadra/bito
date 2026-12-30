#pragma once

#include <stdint.h>
#include "bito_config.h"

// Emociones cortas de la niñez. No cambian la felicidad y ninguna es triste.
namespace Momentos {
enum Tipo : uint8_t { NINGUNO, CURIOSO, SORPRESA, VERGUENZA, ENTUSIASMO, TIPOS = 4 };

inline uint32_t duracion(Tipo t) {
  return t == CURIOSO ? 9000 : t == SORPRESA ? 5000 : t == VERGUENZA ? 7500 : t == ENTUSIASMO ? 6500 : 0;
}

struct Estado {
  Tipo tipo = NINGUNO, ultimo = NINGUNO;
  uint32_t desde = 0, proximo = 0;

  bool activo() const { return tipo != NINGUNO; }

  void programar(uint32_t ahora, uint32_t (*azar)(uint32_t, uint32_t)) {
    tipo = NINGUNO;
    proximo = ahora + azar(BITO_MOMENTO_MIN_MS, BITO_MOMENTO_MAX_MS);
  }
  void empezar(uint32_t ahora, Tipo t) {
    tipo = ultimo = t;
    desde = ahora;
  }
  // Devuelve true al empezar uno. Nunca repite el anterior.
  bool actualizar(uint32_t ahora, bool libre, uint32_t (*azar)(uint32_t, uint32_t)) {
    if (activo()) {
      if (ahora - desde >= duracion(tipo)) programar(ahora, azar);
      return false;
    }
    if (!proximo) programar(ahora, azar);
    if (!libre || int32_t(ahora - proximo) < 0) return false;
    if (ultimo == NINGUNO) empezar(ahora, Tipo(azar(1, TIPOS)));
    else empezar(ahora, Tipo((ultimo - 1 + azar(1, TIPOS - 1)) % TIPOS + 1));
    return true;
  }
};
}  // namespace Momentos
