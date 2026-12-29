#include <cassert>
#include <cmath>
#include "../bito_movimiento.h"

int main() {
  Agitacion mesa, apoyo, giro, vibracion;
  for (int i = 0; i < 64; ++i) {
    assert(!mesa.medir(i % 5, 0, -1000));
    assert(!apoyo.medir(0, 0, i == 12 ? -1750 : -1000));
    assert(!giro.medir(i * 12, 0, -1000 + i * 4));
    assert(!vibracion.medir(i % 2 ? 120 : -120, 0, -1000));
  }
  for (int eje = 0; eje < 3; ++eje) {
    Agitacion gesto;
    bool aceptado = false;
    for (int i = 0; i < 64; ++i) {
      int mg[3] = {0, 0, -1000};
      mg[eje] += int(330 * std::sin(i * 0.22));
      if (gesto.medir(mg[0], mg[1], mg[2])) aceptado = true;
    }
    assert(aceptado);
  }
}
