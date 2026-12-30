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

  // Quietud: apoyado, inclinado y con ruido no hay movimiento.
  Quietud q;
  uint32_t t = UINT32_MAX - 2000;
  int mg[3] = {700, 10, -710};
  for (int i = 0; i < 1000; ++i, t += 40) {
    mg[1] = i % 7 * 5;
    assert(!q.medir(t, mg));
  }
  int golpe[3] = {1200, 10, -710};
  assert(!q.medir(t, golpe));
  assert(!q.medir(t += 40, mg));
  // Un giro lento también cuenta.
  bool movido = false;
  for (int i = 0; i < 100 && !movido; ++i) {
    mg[0] -= 6;
    movido = q.medir(t += 40, mg);
  }
  assert(movido);
  assert(!q.medir(t += 40, mg));
}
