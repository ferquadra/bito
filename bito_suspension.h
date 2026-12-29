#pragma once

#include <stdint.h>

namespace Suspension {
  void iniciar();
  void probarMovimiento();
  void atenderPrueba();
  void terminarPrueba();
  bool dormir(uint64_t esperaUs, int mas, int menos);
  void prepararVigilia();
  bool leerMg(int mg[3]);
  void informar();
}
