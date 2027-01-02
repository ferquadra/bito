#pragma once

#include <stdint.h>

namespace Suspension {
  void iniciar();
  void probarMovimiento();
  void atenderPrueba();
  void terminarPrueba();
  // De noche solo despierta una sacudida. Con táctil (siesta), también un toque,
  // un botón o cualquier movimiento.
  // conMovimiento = false: solo un toque, un botón o el tiempo.
  bool dormir(uint64_t esperaUs, int mas, int menos, int tactil = -1, bool conMovimiento = true);
  void prepararVigilia();
  bool leerMg(int mg[3]);
  void informar();
}
