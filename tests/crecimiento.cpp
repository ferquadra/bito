#include <cassert>
#include "../bito_crecimiento.h"
#include "../bito_identidad.h"
#include "../bito_mensajes.h"

using namespace Vida;

static uint32_t azar(uint32_t min, uint32_t max) {
  static uint32_t semilla = 27;
  semilla = 1664525u * semilla + 1013904223u;
  return min + (semilla >> 8) % (max - min + 1);
}

static void vocabulario(Etapa etapa, uint64_t ms) {
  Mensajes m;
  uint32_t ahora = 0;
  bool infantil = false, mayor = false;
  m.programar(ahora, azar);
  for (int i = 0; i < 400; ++i) {
    ahora += m.espera;
    m.actualizar(ahora, CONTENTO, false, azar, false, false, etapa, ms);
    assert(m.actual);
    const auto vocab = m.actual->vocabulario;
    if (etapa == NINEZ) {
      assert(vocab == PRIMERAS || vocab == SALUDO || vocab == INFANTIL);
      if (vocab == INFANTIL) infantil = true;
    } else assert(vocab != PRIMERAS);
    if (vocab == MAYOR) mayor = true;
    ahora += BITO_MENSAJE_MS;
    m.actualizar(ahora, CONTENTO, false, azar, false, false, etapa, ms);
  }
  assert(mayor == (etapa == VEJEZ));
  assert(infantil == (etapa == NINEZ && ms >= NINEZ_MS / 3));
}

static void aniversario(uint64_t limite, Etapa antes, Etapa despues) {
  Ficha f = nueva(19, 1);
  f.avanzar(limite - 1000, true);
  f.marcas &= ~CAMBIO_VISIBLE;
  f.cuidados = 7;
  f.felicidad = 82;
  assert(f.etapa == antes && !f.transformacionPendiente());
  assert(!f.avanzar(1000, false));
  assert(f.etapa == despues && f.edadEtapa() == 0 && f.transformacionPendiente());
  f.crc = f.comprobar();
  Ficha reinicio = f;
  assert(reinicio.valida() && reinicio.transformacionPendiente());
  reinicio.avanzar(1000, false);
  assert(reinicio.edadEtapa() == 1000 && reinicio.actividadMs == limite - 1000);
  assert(reinicio.id == 19 && reinicio.cuidados == 7 && reinicio.felicidad == 82);
  Crecimiento c;
  const uint32_t inicio = UINT32_MAX - 500;
  assert(!c.actualizar(0, despues, true, false) && !c.activo && !c.oro);
  assert(c.escala == (antes == NINEZ ? 75 : 100));
  assert(!c.actualizar(inicio, despues, true, true));
  assert(!c.actualizar(inicio + 1600, despues, true, true));
  if (despues == JUVENTUD) assert(c.escala > 75 && c.escala < 100);
  else assert(c.oro == 50);
  assert(c.actualizar(inicio + 3200, despues, true, true));
  assert(c.escala == 100 && c.oro == (despues == VEJEZ ? 100 : 0));
  reinicio.marcas &= ~CAMBIO_VISIBLE;
  reinicio.avanzar(1, true);
  assert(!reinicio.transformacionPendiente());
  assert(!c.actualizar(inicio + 3300, despues, false, true));
}

int main() {
  assert(NINEZ_MS == (BITO_FAST_TEST ? 420000ULL : 604800000ULL));
  assert(JUVENTUD_MS == (BITO_FAST_TEST ? 600000ULL : 31536000000ULL));
  aniversario(CRECER_MS, NINEZ, JUVENTUD);
  aniversario(ENVEJECER_MS, JUVENTUD, VEJEZ);
  Ficha original = nueva(38, 1);
  original.etapa = JUVENTUD;
  original.formato = FORMATO_V1;
  original.crc = original.comprobar();
  assert(original.valida());
  original.avanzar(JUVENTUD_MS - 1, true);
  assert(original.etapa == JUVENTUD && original.edadEtapa() == JUVENTUD_MS - 1);
  original.avanzar(1, true);
  assert(original.etapa == VEJEZ && !original.edadEtapa());
  Ficha viejo = nueva(123, 1);
  assert(!viejo.avanzar(ENVEJECER_MS + 5000, false));
  assert(viejo.etapa == VEJEZ && viejo.edadEtapa() == 5000);
  viejo.avanzar(5000 * DIA_MS, true);
  assert(viejo.etapa == VEJEZ && viejo.id == 123);
  vocabulario(NINEZ, 0);
  vocabulario(NINEZ, NINEZ_MS / 3);
  vocabulario(JUVENTUD, 0);
  vocabulario(VEJEZ, 0);
}
