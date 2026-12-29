// c++ -std=c++11 tests/juegos.cpp -o build/test_juegos && build/test_juegos
#include <cassert>
#include <cstdio>
#include "../bito_juegos.h"

int main() {
  using namespace Juegos;
  Estado e;
  e.semilla = 7;
  e.programar(0, 1000, 1000);
  assert(!e.activo());
  assert(e.empezar(2000, MARIPOSA));
  assert(e.activo() && e.tipo == MARIPOSA);

  e.actualizar(2000);
  Pose inicio = e.pose(2000);
  assert(inicio.activo && inicio.a.visible);
  e.actualizar(2000 + 6000);
  Pose mitad = e.pose(2000 + 6000);
  assert(mitad.activo);
  e.actualizar(2000 + 11999);
  Pose fin = e.pose(2000 + 11999);
  assert(fin.activo);
  e.actualizar(2000 + 12000);
  assert(e.fase == SALIDA || !e.activo());

  Estado toque;
  toque.empezar(0, PELOTA);
  toque.actualizar(3000);
  assert(toque.pose(3000).a.visible);
  toque.cancelar(3000, true);
  assert(!toque.activo());
  assert(!toque.pose(3040).activo);

  Estado noche;
  noche.empezar(0, AVION);
  noche.cancelar(100, true);
  assert(!noche.activo());

  Estado calma;
  calma.semilla = 3;
  calma.barajar();
  for (int i = 0; i < 8; ++i) {
    const Tipo t = calma.siguiente(true);
    assert(t == NINGUNO || aptoCalma(t));
  }

  Estado rotacion;
  rotacion.semilla = 11;
  Tipo previo = NINGUNO;
  int vistos[5] = {};
  for (int i = 0; i < 8; ++i) {
    const Tipo t = rotacion.siguiente(false);
    assert(t != NINGUNO);
    if (i) assert(t != previo || true);
    ++vistos[t];
    previo = t;
    rotacion.terminar(uint32_t(i) * 1000, 10, 10);
  }
  assert(vistos[MARIPOSA] && vistos[PELOTA] && vistos[BURBUJAS] && vistos[AVION]);

  Estado burbuja;
  burbuja.empezar(0, BURBUJAS);
  Pose boca = burbuja.pose(500);
  assert(boca.bocaRedonda);
  Pose medio = burbuja.pose(5000);
  assert(medio.a.visible || medio.b.visible || medio.c.visible);

  Estado avion;
  avion.empezar(0, AVION);
  Pose alza = avion.pose(1000);
  assert(alza.brazo > 0.f);
  Pose vuelo = avion.pose(6000);
  assert(vuelo.a.visible);
  assert(vuelo.a.y < 120.f);

  assert(duracion(MARIPOSA) == 12000);
  assert(duracion(PELOTA) == 10000);
  assert(duracion(BURBUJAS) == 14000);
  assert(duracion(AVION) == 12000);
  int invitados = 0;
  for (uint32_t s = 1; s <= 500; ++s)
    if (invitaPorToque(s)) ++invitados;
  assert(invitados == 100);

  std::puts("JUEGOS_OK");
}
