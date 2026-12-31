#pragma once

#include <stdint.h>
#include "bito_config.h"

// Nivel de la luz de pantalla, de 0 a 255. Baja despacio y vuelve enseguida.
struct Brillo {
  static constexpr int PLENO = 255;
  static constexpr uint32_t BAJA_MS = 4000, SUBE_MS = 300;
  int desde = PLENO, hasta = PLENO;
  uint32_t inicio = 0;

  static bool toca(uint32_t ahora, uint32_t ultimoContacto) {
    return ahora - ultimoContacto >= BITO_TENUE_MS;
  }
  int nivel(uint32_t ahora) const {
    const uint32_t dura = hasta < desde ? BAJA_MS : SUBE_MS, dt = ahora - inicio;
    if (dt >= dura) return hasta;
    return desde + (hasta - desde) * int(dt) / int(dura);
  }
  int actualizar(uint32_t ahora, bool tenue) {
    const int actual = nivel(ahora), quiere = tenue ? BITO_BRILLO_TENUE : PLENO;
    if (quiere != hasta) {
      desde = actual;
      hasta = quiere;
      inicio = ahora;
    } else if (actual == hasta) {
      // Ya llegó: que el reloj de millis() no reabra una transición vieja.
      desde = hasta;
    }
    return actual;
  }
};
