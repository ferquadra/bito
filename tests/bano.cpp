// c++ -std=c++11 tests/bano.cpp -o build/test_bano && build/test_bano
#include <cassert>
#include <cstdio>
#include "../bito_bano.h"

static uint32_t semilla = 5;
static uint32_t azar(uint32_t a, uint32_t b) {
  semilla = semilla * 1664525u + 1013904223u;
  return b <= a ? a : a + (semilla >> 4) % (b - a + 1);
}

int main() {
  using namespace Bano;
  Estado b;
  int minimo = 86400, maximo = 0;
  uint32_t ahora = UINT32_MAX - 3600000u * 30;  // cruza el desborde de millis()
  for (int dia = 0; dia < 60; ++dia) {
    int salidas = 0;
    uint32_t salio = 0, volvio = 0;
    for (int s = 8 * 3600; s < 22 * 3600; ++s, ahora += 1000) {
      const Fase previa = b.fase;
      const bool cambio = b.actualizar(ahora, s, true, azar);
      assert(cambio == (previa != b.fase));
      if (cambio && b.fase == APURO) {
        ++salidas;
        assert(s >= DESDE_S && s <= HASTA_S);
        if (s < minimo) minimo = s;
        if (s > maximo) maximo = s;
      }
      if (cambio && b.fase == AUSENTE) salio = ahora;
      if (cambio && b.fase == VUELVE) volvio = ahora;
    }
    assert(salidas == 1 && !b.activo());
    assert(volvio - salio >= AUSENTE_MS && volvio - salio < AUSENTE_MS + 2000);
    ahora += 10u * 3600000u;
  }
  assert(minimo < DESDE_S + 1200 && maximo > HASTA_S - 1200);

  // Si nunca está libre, ese día no va. Al otro día sí.
  Estado ocupado;
  uint32_t t = 0;
  for (int s = 11 * 3600; s < 15 * 3600; ++s, t += 1000) assert(!ocupado.actualizar(t, s, s > HASTA_S, azar));
  ocupado.actualizar(t, 9 * 3600, true, azar);
  bool fue = false;
  for (int s = DESDE_S; s <= HASTA_S; ++s, t += 1000) fue |= ocupado.actualizar(t, s, true, azar);
  assert(fue);

  // Sin hora no sale. El recorrido es continuo.
  Estado quieto;
  assert(!quieto.actualizar(0, -1, true, azar));
  Estado camina;
  camina.empezar(0);
  int previo = 0;
  float asoma = 0.f;
  for (uint32_t ms = 0; camina.activo(); ms += 40) {
    camina.actualizar(ms, DESDE_S, true, azar);
    const int x = camina.lugar(ms);
    assert(x <= 0 && x >= FUERA_X && x - previo < 12 && previo - x < 12);
    const float c = camina.cartel(ms);
    assert(c - asoma < 0.15f && asoma - c < 0.15f);
    if (camina.ausente()) assert(x == FUERA_X && c > 0.99f);
    previo = x;
    asoma = c;
  }
  assert(previo == 0);
  std::puts("BANO_OK");
}
