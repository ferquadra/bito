// c++ -std=c++11 tests/paseo.cpp -o build/test_paseo && build/test_paseo
#include <cassert>
#include <cmath>
#include "../bito_paseo.h"

static void quieto(Paseo::Estado &e, uint32_t &ahora, int muestras) {
  for (int i = 0; i < muestras; ++i) {
    ahora += Paseo::MUESTRA_MS;
    e.medir(ahora, i % 3, 0, -1000);
  }
}

static void caminar(Paseo::Estado &e, uint32_t &ahora, int muestras) {
  for (int i = 0; i < muestras; ++i) {
    ahora += Paseo::MUESTRA_MS;
    const int paso = int(220 * std::sin(i * 0.55));
    e.medir(ahora, paso, 40, -1000 + paso / 3);
  }
}

static void sacudir(Paseo::Estado &e, uint32_t &ahora, int muestras) {
  for (int i = 0; i < muestras; ++i) {
    ahora += Paseo::MUESTRA_MS;
    e.medir(ahora, int(360 * std::sin(i * 0.7)), int(280 * std::cos(i * 0.7)), -1000);
  }
}

int main() {
  Paseo::Estado mesa;
  uint32_t ahora = 0;
  quieto(mesa, ahora, 400);
  assert(!mesa.paseando && !mesa.regreso);

  Paseo::Estado golpe;
  ahora = 0;
  quieto(golpe, ahora, 10);
  sacudir(golpe, ahora, 20);
  quieto(golpe, ahora, 80);
  assert(!golpe.paseando && !golpe.regreso);

  Paseo::Estado paseo;
  ahora = 0;
  quieto(paseo, ahora, 8);
  caminar(paseo, ahora, int(Paseo::MINIMO_MS / Paseo::MUESTRA_MS) + 40);
  assert(paseo.paseando);
  bool vioRegreso = false;
  for (int i = 0; i < int(Paseo::QUIETO_MS / Paseo::MUESTRA_MS) + 20; ++i) {
    ahora += Paseo::MUESTRA_MS;
    paseo.medir(ahora, i % 3, 0, -1000);
    vioRegreso = vioRegreso || paseo.regresoNuevo;
  }
  assert(!paseo.paseando && paseo.regreso && vioRegreso);

  Paseo::Estado corto;
  ahora = 0;
  caminar(corto, ahora, int((Paseo::INICIO_MS + 200) / Paseo::MUESTRA_MS));
  assert(corto.paseando);
  quieto(corto, ahora, int(Paseo::QUIETO_MS / Paseo::MUESTRA_MS) + 20);
  assert(!corto.paseando && !corto.regreso);
}
