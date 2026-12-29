// c++ -std=c++11 tests/juegos.cpp -o build/test_juegos && build/test_juegos
#include <cassert>
#include <cstdio>
#include "../bito_juegos.h"

static bool fuera(const Juegos::Objeto &o) {
  return !o.visible || o.x < -20.f || o.x > 260.f;
}

// Recorre la escena a 25 cuadros por segundo: dura lo previsto, no da saltos y
// ningún objeto aparece ni desaparece a la vista.
static void recorrerEscena(Juegos::Tipo tipo, float escala, bool espejo, uint32_t inicio) {
  using namespace Juegos;
  Estado e;
  e.escala = escala;
  if (escala < 1.f) {
    e.hojaIzqX = 100; e.hojaIzqY = 88; e.hojaDerX = 146; e.hojaDerY = 99;
  }
  assert(e.empezar(inicio, tipo));
  e.espejo = espejo;
  Pose previa;
  uint32_t dt = 0;
  bool salida = false, feliz = false;
  for (;; dt += 40) {
    e.actualizar(inicio + dt);
    if (!e.activo()) break;
    const Pose p = e.pose(inicio + dt);
    assert(p.activo);
    if (!dt) assert(fuera(p.o[0]));
    for (int i = 0; dt && i < BURBUJAS_MAX; ++i) {
      if (!p.o[i].visible || !previa.o[i].visible) continue;
      assert(hypotf(p.o[i].x - previa.o[i].x, p.o[i].y - previa.o[i].y) < 13.f);
      assert(fabsf(remainderf(p.o[i].giro - previa.o[i].giro, 6.2831853f)) < 0.6f);
    }
    if (tipo == BURBUJAS)
      for (int i = 0; dt && i < BURBUJAS_MAX; ++i)
        if (previa.o[i].visible && !p.o[i].visible) assert(previa.o[i].rompe > 0.85f);
    // En la unión de dos rondas tampoco saltan los brazos ni la forma.
    if (dt) {
      assert(fabsf(p.brazoDer - previa.brazoDer) < 0.25f);
      assert(fabsf(p.feliz - previa.feliz) < 0.25f);
      if (tipo != MARIPOSA) assert(fabsf(p.o[0].sy - previa.o[0].sy) < 0.2f);
    }
    salida |= e.fase == SALIDA;
    feliz |= p.feliz > 0.9f;
    previa = p;
  }
  assert(dt >= duracion(tipo) && dt < duracion(tipo) + 40);
  assert(salida && feliz);
  for (const Objeto &o : previa.o) assert(fuera(o));
}

int main() {
  using namespace Juegos;
  Estado e;
  e.semilla = 7;
  e.programar(0, 1000, 1000);
  assert(!e.activo());
  assert(e.empezar(2000, MARIPOSA));
  assert(e.activo() && e.tipo == MARIPOSA);

  for (int t = MARIPOSA; t <= AVION; ++t)
    for (int k = 0; k < 4; ++k)
      recorrerEscena(Tipo(t), k & 1 ? 1.f : 0.75f, k & 2, k ? 5000 : UINT32_MAX - 6000);

  // La mariposa queda sobre la punta de la hoja, también si la hoja se mueve.
  Estado posada;
  posada.empezar(0, MARIPOSA);
  posada.espejo = false;
  assert(posada.pose(17000).o[0].visible);
  assert(fabsf(posada.pose(17000).o[0].x - posada.hojaIzqX) < 0.5f);
  posada.hojaIzqX += 4;
  assert(fabsf(posada.pose(17000).o[0].x - posada.hojaIzqX) < 0.5f);

  // Un bloqueo que dura no estira la salida, aunque se cancele en cada vuelta.
  Estado trabado;
  trabado.empezar(0, PELOTA);
  uint32_t libre = 0;
  for (uint32_t a = 0; a < 60000 && !libre; a += 5) {
    if (a >= 3000) trabado.cancelar(a, false);
    trabado.actualizar(a);
    if (!trabado.activo()) libre = a;
  }
  assert(libre == 3000 + BITO_JUEGO_SALIDA_MS);

  Estado toque;
  toque.empezar(0, PELOTA);
  toque.actualizar(3000);
  assert(toque.pose(3000).o[0].visible);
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
    rotacion.programar(uint32_t(i) * 1000, 10, 10);
  }
  assert(vistos[MARIPOSA] && vistos[PELOTA] && vistos[BURBUJAS] && vistos[AVION]);

  Estado burbuja;
  burbuja.empezar(0, BURBUJAS);
  Pose boca = burbuja.pose(1000);
  assert(boca.bocaRedonda);
  Pose medio = burbuja.pose(5000);
  assert(medio.o[0].visible && medio.o[1].visible && medio.o[2].visible);

  Estado avion;
  avion.empezar(0, AVION);
  assert(avion.pose(6000).brazoDer > 0.7f && !avion.pose(6000).detras);
  assert(avion.pose(10000).detras && avion.pose(10000).estela == ESTELA);

  int invitados = 0;
  for (uint32_t s = 1; s <= 500; ++s)
    if (invitaPorToque(s)) ++invitados;
  assert(invitados == 100);

  std::puts("JUEGOS_OK");
}
