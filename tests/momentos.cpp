// c++ -std=c++11 tests/momentos.cpp -o build/test_momentos && build/test_momentos
#include <cassert>
#include <cstdio>
#include "../bito_momentos.h"

static uint32_t semilla = 9;
static uint32_t azar(uint32_t a, uint32_t b) {
  semilla = semilla * 1664525u + 1013904223u;
  return a + (semilla >> 6) % (b - a + 1);
}

int main() {
  using namespace Momentos;
  Estado m;
  uint32_t t = UINT32_MAX - 3600000, fin = t;
  int vistos[TIPOS + 1] = {};
  Tipo previo = NINGUNO;
  for (int i = 0; i < 2000000; ++i, t += 40) {
    const bool estaba = m.activo();
    if (m.actualizar(t, true, azar)) {
      assert(m.tipo != previo && m.tipo >= CURIOSO && m.tipo <= ENTUSIASMO);
      if (previo) assert(t - fin >= BITO_MOMENTO_MIN_MS && t - fin <= BITO_MOMENTO_MAX_MS + 40);
      previo = m.tipo;
      ++vistos[previo];
    }
    if (estaba && !m.activo()) fin = t;
  }
  for (int i = CURIOSO; i <= ENTUSIASMO; ++i) assert(vistos[i] > 5);
  Estado quieto;
  for (uint32_t a = 1; a < 5 * BITO_MOMENTO_MAX_MS; a += 1000) assert(!quieto.actualizar(a, false, azar));
  std::puts("MOMENTOS_OK");
}
