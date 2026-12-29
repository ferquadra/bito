#pragma once

#include <stdint.h>

// Aceleración en milésimas de g. Un golpe aislado o un giro lento no bastan:
// pedir cambios de sentido separados sobre el mismo eje.
struct Agitacion {
  struct Eje {
    int extremo = 0, sentido = 0, tramo = 0;
    int inversiones = 0;

    void medir(int valor, int muestra) {
      if (!muestra) extremo = valor;
      const int delta = valor - extremo;
      if (sentido && delta * sentido > 0) {
        extremo = valor;
        return;
      }
      if (delta > -180 && delta < 180) return;
      if (sentido && muestra - tramo >= 4) ++inversiones;
      sentido = delta > 0 ? 1 : -1;
      extremo = valor;
      tramo = muestra;
    }
  } ejes[3];
  int muestras = 0;

  bool medir(int x, int y, int z) {
    ejes[0].medir(x, muestras);
    ejes[1].medir(y, muestras);
    ejes[2].medir(z, muestras);
    ++muestras;
    for (const auto &eje : ejes)
      if (eje.inversiones >= 2) return true;
    return false;
  }
};
