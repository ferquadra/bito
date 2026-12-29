// Desde BITO: c++ -std=c++11 tests/toque.cpp -o build/test_toque && build/test_toque
#include <cassert>
#include <initializer_list>
#include "../bito_toque.h"

int main() {
  // Lecturas reales del CST816: ojos de izquierda a derecha, panza, hoja y pie.
  const PuntoToque sensor[] = {{76, 128}, {171, 130}, {136, 204}, {95, 25}, {202, 230}};
  const PuntoToque dibujo[] = {{87, 136}, {153, 136}, {120, 195}, {93, 42}, {154, 219}};
  for (int i = 0; i < 5; ++i) {
    const auto p = PuntoToque::desdeSensor(sensor[i].x, sensor[i].y);
    assert(abs(p.x - dibujo[i].x) <= 11 && abs(p.y - dibujo[i].y) <= 4);
  }
  assert(PuntoToque::desdeSensor(95, 25).enCabeza());
  assert(PuntoToque::desdeSensor(136, 204).enPanza());
  for (const auto &eje : {BITO_CAL_X, BITO_CAL_Y}) {
    assert(calibrarEje(0, eje) == 0);
    for (int i = 1; i <= BITO_LCD_MAX; ++i)
      assert(calibrarEje(i, eje) >= calibrarEje(i - 1, eje));
    assert(calibrarEje(BITO_LCD_MAX, eje) == BITO_LCD_MAX);
  }

  Contacto dedo;

  // Un pico aislado no convierte un toque en una caricia.
  dedo.iniciar(104, 80, 0);
  assert(dedo.mover(184, 82) == REACCION_NADA);
  assert(dedo.mover(104, 80) == REACCION_NADA);
  assert(dedo.soltar(130) == REACCION_ATENCION);

  // Dos muestras en una posición distante ya no quedan bloqueadas.
  dedo.iniciar(172, 80, 200);
  assert(dedo.mover(104, 80) == REACCION_NADA);
  assert(dedo.mover(104, 80) == REACCION_CARICIA);
  assert(dedo.mover(172, 80) == REACCION_NADA);
  assert(dedo.mover(172, 80) == REACCION_NADA);
  assert(dedo.soltar(600) == REACCION_NADA);

  // Deslizamiento suave sobre la frente.
  dedo.iniciar(90, 90, 700);
  for (int x = 95; x <= 110; x += 5) assert(dedo.mover(x, 91) == REACCION_NADA);
  assert(dedo.mover(115, 91) == REACCION_CARICIA);
  assert(dedo.soltar(990) == REACCION_NADA);

  // En ambos sentidos, un vaivén sobre la panza dispara una sola risa.
  for (int dir = -1; dir <= 1; dir += 2) {
    dedo.iniciar(120, 195, 1000);
    assert(dedo.mover(120 + dir * 15, 193) == REACCION_NADA);
    assert(dedo.mover(120 + dir * 30, 194) == REACCION_NADA);
    assert(dedo.mover(120 + dir * 35, 196) == REACCION_COSQUILLAS);
    assert(dedo.mover(120, 195) == REACCION_NADA);
    assert(dedo.mover(120, 195) == REACCION_NADA);
    assert(dedo.soltar(1400) == REACCION_NADA);
  }

  // No sumar el movimiento de la cara a la panza ni aceptar un arrastre vertical.
  dedo.iniciar(75, 135, 1500);
  assert(dedo.mover(120, 160) == REACCION_NADA);
  assert(dedo.mover(120, 160) == REACCION_NADA);
  assert(dedo.mover(122, 210) == REACCION_NADA);
  assert(dedo.mover(122, 210) == REACCION_NADA);
  assert(dedo.soltar(2000) == REACCION_NADA);

  dedo.iniciar(120, 195, 2100);
  for (int i = 0; i < 500; ++i) assert(dedo.mover(120 + i % 5, 195) == REACCION_NADA);
  assert(dedo.soltar(7100) == REACCION_NADA);
}
