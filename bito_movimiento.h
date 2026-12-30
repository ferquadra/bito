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

// Para la siesta cuenta cualquier movimiento, también uno lento. Comparar con
// la última posición quieta. Inclinado o de costado, en reposo no mide nada.
struct Quietud {
  static constexpr uint32_t MUESTRA_MS = 40;
  static constexpr int CAMBIO_MG = 180;
  int base[3] = {0, 0, 0};
  bool hayBase = false;
  uint8_t fuera = 0;
  uint32_t ultima = 0;

  void olvidar() { hayBase = false; }
  bool medir(uint32_t ahora, const int *mg) {
    if (hayBase && ahora - ultima < MUESTRA_MS) return false;
    ultima = ahora;
    int cambio = 0;
    for (int i = 0; i < 3; ++i) {
      const int d = mg[i] - base[i];
      cambio += d < 0 ? -d : d;
    }
    // Una muestra suelta no alcanza.
    if (hayBase && (cambio < CAMBIO_MG || ++fuera < 2)) {
      if (cambio < CAMBIO_MG) fuera = 0;
      return false;
    }
    const bool movido = hayBase;
    for (int i = 0; i < 3; ++i) base[i] = mg[i];
    hayBase = true;
    fuera = 0;
    return movido;
  }
};
