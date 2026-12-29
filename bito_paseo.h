#pragma once

#include <stdint.h>
#include "bito_config.h"

// Distingue un paseo sostenido de una sacudida breve. No estima distancia.
namespace Paseo {
constexpr uint32_t MUESTRA_MS = 40;
constexpr uint32_t INICIO_MS = BITO_FAST_TEST ? 3000 : 8000;
constexpr uint32_t MINIMO_MS = BITO_FAST_TEST ? 4000 : 12000;
constexpr uint32_t QUIETO_MS = BITO_FAST_TEST ? 1500 : 2500;
constexpr uint32_t REGRESO_MS = 4200;
constexpr int ACTIVO_MG = 140;
constexpr int DELTA_MG = 180;

struct Estado {
  uint32_t ultimaMuestra = 0;
  uint32_t activoDesde = 0;
  uint32_t quietoDesde = 0;
  uint32_t paseoDesde = 0;
  uint32_t regresoDesde = 0;
  uint32_t huecoDesde = 0;
  int previo[3] = {0, 0, -1000};
  bool hayPrevio = false;
  bool paseando = false;
  bool regreso = false;
  bool regresoNuevo = false;

  bool enRegreso(uint32_t ahora) const {
    return regreso && ahora - regresoDesde < REGRESO_MS;
  }

  void medir(uint32_t ahora, int x, int y, int z) {
    regresoNuevo = false;
    if (ultimaMuestra && ahora - ultimaMuestra < MUESTRA_MS) return;
    ultimaMuestra = ahora;

    const int mag = abs(x) + abs(y) + abs(z);
    int delta = 0;
    if (hayPrevio)
      delta = abs(x - previo[0]) + abs(y - previo[1]) + abs(z - previo[2]);
    previo[0] = x;
    previo[1] = y;
    previo[2] = z;
    hayPrevio = true;

    const bool movimiento = abs(mag - 1000) > ACTIVO_MG || delta > DELTA_MG;
    if (movimiento) {
      quietoDesde = 0;
      huecoDesde = 0;
      if (!activoDesde) activoDesde = ahora;
      if (!paseando && ahora - activoDesde >= INICIO_MS) {
        paseando = true;
        paseoDesde = activoDesde;
      }
      return;
    }

    // Un paso tiene un instante casi quieto. No cortar el paseo por ese hueco.
    if (activoDesde && !huecoDesde) huecoDesde = ahora;
    if (activoDesde && ahora - huecoDesde < 400) return;

    activoDesde = 0;
    huecoDesde = 0;
    if (!quietoDesde) quietoDesde = ahora;
    if (paseando && ahora - quietoDesde >= QUIETO_MS) {
      const uint32_t duro = quietoDesde - paseoDesde;
      paseando = false;
      if (duro >= MINIMO_MS) {
        regreso = true;
        regresoNuevo = true;
        regresoDesde = ahora;
      }
    }
  }
};
}  // namespace Paseo
