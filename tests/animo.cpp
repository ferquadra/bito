#include <cassert>
#include "../bito_animo.h"
#include "../bito_mensajes.h"

static uint32_t opcion, rama;
static int sorteos;
static uint32_t azar(uint32_t minimo, uint32_t maximo) {
  if (minimo == 0 && maximo == 2) return sorteos++ ? rama : opcion;
  return minimo;
}

int main() {
  for (opcion = 0; opcion < 3; ++opcion) {
    for (rama = 0; rama < 3; ++rama) {
      Animo a;
      a.solo = true;
      sorteos = 0;
      uint32_t t = UINT32_MAX - 10000;
      a.programar(t, azar);
      a.actualizar(t += 9000000, false, false, false, azar);
      assert(!a.activo() && a.transcurrido == 0);
      a.actualizar(t += 2699999, false, false, true, azar);
      assert(!a.activo());
      a.actualizar(++t, false, false, true, azar);
      if (!opcion) {
        assert(!a.activo());
        continue;
      }
      assert(a.fase == (opcion == 1 ? Animo::EXPLORA : Animo::PIENSA));
      a.actualizar(t += 7000, false, true, true, azar);
      assert(a.transcurrido == 0);
      a.actualizar(t += a.duracion, false, false, true, azar);
      if (opcion == 2 && !rama) {
        assert(a.fase == Animo::PENA && a.visible(MUY_CONTENTO) == TRISTE);
        Mensajes m;
        m.programar(t, azar);
        m.actualizar(t + m.espera, a.visible(MUY_CONTENTO), false, azar);
        assert(m.actual && m.actual->contexto == CUALQUIERA);
        a.actualizar(t += 60000, false, false, true, azar);
      }
      assert(a.fase == Animo::RECUPERA);
      a.actualizar(t += 8000, false, false, true, azar);
      assert(!a.activo() && a.visible(MUY_CONTENTO) == MUY_CONTENTO);
    }
  }
  // Acompañado nunca le da pena al azar.
  {
    Animo b;
    uint32_t t = 1000;
    opcion = 2, rama = 0;
    b.programar(t, azar);
    for (int i = 0; i < 200; ++i) {
      sorteos = 0;
      b.actualizar(t += 60000, false, false, true, azar);
      assert(b.fase != Animo::PENA);
    }
  }
  Animo a;
  a.pensar(0, 180000);
  a.actualizar(19999, false, false, true, azar);
  assert(a.visible(MUY_CONTENTO) == SERIO);
  a.actualizar(20000, false, false, true, azar);
  assert(a.visible(MUY_CONTENTO) == TRISTE && a.duracion == 180000);
  a.programar(21000, azar); // Caricia
  assert(!a.activo() && a.visible(CONTENTO) == CONTENTO);
  a.pensar(22000, 60000);
  a.actualizar(42000, false, false, true, azar);
  a.actualizar(43000, true, false, true, azar); // Sueño o energía
  assert(!a.activo());
}
