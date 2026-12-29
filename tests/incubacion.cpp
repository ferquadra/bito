#include <cassert>
#include "../bito_identidad.h"
#include "../bito_reloj.h"
#include "../bito_toque.h"

using namespace Vida;

static void simular(bool mimos, bool noche, bool sinAudio) {
  Ficha f = nueva(123, 1);
  HoraLocal reloj = {};
  reloj.fijar(noche ? 22 * 60 : 9 * 60, 0);
  Secuencia s;
  int nacimientos = 0, llamadas = 0, motivos = 0, golpes = 0;
  const uint32_t nacer = mimos ? NACER_TOQUE_MS : NACER_MS;
  const uint32_t preludio = preludioDe(nacer);
  for (uint32_t t = 0; t <= nacer + 5000; t += 40) {
    if (mimos && t % 1000 == 0) ++f.cuidados;
    if (mimos && !noche && t == 60000) reloj.fijar(8 * 60, t);
    const bool dia = !esNoche(reloj.segundoDelDia(t) / 60);
    const bool nacio = f.avanzar(t ? 40 : 0, dia);
    nacimientos += nacio;
    if (nacio) {
      assert(f.etapa == NINEZ && f.edadMs == NACER_MS);
    } else if (f.etapa == HUEVO) {
      assert(f.edadMs == t && t < nacer);
    } else {
      assert(f.edadMs == NACER_MS + (t - nacer));
    }
    assert(nacio == (t == nacer));
    const auto sonido = s.actualizar(f.edadMs, nacio, dia, dia && !sinAudio, plazoNacer(f.cuidados));
    if (sonido == Secuencia::LLAMADA) { ++llamadas; assert(t == preludio); }
    if (sonido == Secuencia::MOTIVO) { ++motivos; assert(f.edadMs >= NACER_MS + 2100); }
    if (sonido == Secuencia::TOC) ++golpes;
    if (!dia || sinAudio) assert(sonido == Secuencia::NADA);
    if (nacio) assert(s.presentando == dia);
  }
  assert(!s.presentando && nacimientos == 1);
  assert(llamadas == (!noche && !sinAudio) && motivos == llamadas);
  assert((golpes > 0) == (!noche && !sinAudio));
}

int main() {
  assert(NACER_MS == (BITO_FAST_TEST ? 180000u : 10800000u));
  assert(fase(0) == INTACTO && fase(NACER_MS / 3) == GOLPES);
  assert(fase(NACER_MS * 2 / 3) == GRIETAS);
  assert(fase(PRELUDIO_MS - 1) == GRIETAS && fase(PRELUDIO_MS) == PRELUDIO);
  assert(fase(NACER_MS - 1) == PRELUDIO && fase(NACER_MS) == NACIDO);
  assert(plazoNacer(9) == NACER_MS && plazoNacer(10) == NACER_TOQUE_MS);
  assert(fase(0, NACER_TOQUE_MS) == INTACTO);
  assert(fase(NACER_TOQUE_MS / 2, NACER_TOQUE_MS) == GOLPES);
  if (NACER_TOQUE_MS * 2 / 3 < preludioDe(NACER_TOQUE_MS))
    assert(fase(NACER_TOQUE_MS * 2 / 3, NACER_TOQUE_MS) == GRIETAS);
  assert(fase(NACER_TOQUE_MS, NACER_TOQUE_MS) == NACIDO);
  Ficha lento = nueva(56, 1);
  lento.cuidados = 9;
  assert(!lento.avanzar(NACER_TOQUE_MS, true) && lento.etapa == HUEVO);
  Ficha rapido = nueva(55, 1);
  rapido.cuidados = 10;
  assert(!rapido.avanzar(NACER_TOQUE_MS - 1, true) && rapido.etapa == HUEVO);
  assert(rapido.avanzar(1, true) && rapido.etapa == NINEZ && rapido.edadMs == NACER_MS);
  rapido.crc = rapido.comprobar();
  assert(rapido.valida());
  simular(false, false, false);
  simular(true, false, false);
  simular(true, true, false);
  simular(false, false, true);

  Ficha f = nueva(77, 1);
  assert(!f.avanzar(NACER_MS - 1000, true) && f.etapa == HUEVO);
  assert(f.avanzar(1000, true) && f.etapa == NINEZ && !f.edadEtapa());
  f.crc = f.comprobar();
  Ficha reinicio = f;
  assert(reinicio.valida() && !reinicio.avanzar(1000, true) && reinicio.edadEtapa() == 1000);
  Secuencia s;
  assert(s.actualizar(reinicio.edadMs, false, true, true) == Secuencia::NADA && !s.presentando);
  Ficha dormido = nueva(78, 1);
  assert(dormido.avanzar(NACER_MS + 76543, false));
  assert(dormido.edadEtapa() == 76543 && !dormido.actividadMs);
  assert(s.actualizar(dormido.edadMs, true, true, true) == Secuencia::NADA && !s.presentando);
  Ficha anterior = nueva(79, 1);
  anterior.formato = FORMATO_V1;
  anterior.etapa = VISTA_JUVENIL;
  anterior.crc = anterior.comprobar();
  assert(anterior.valida() && !anterior.avanzar(NACER_MS, true) && anterior.etapa == VISTA_JUVENIL);
  Contacto dedo;
  dedo.iniciar(110, 160, 0);
  assert(!dedo.acariciar(110, 195) && dedo.acariciar(110, 195));
  assert(!dedo.acariciar(110, 195));
}
