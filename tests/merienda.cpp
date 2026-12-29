// c++ -std=c++11 tests/merienda.cpp -o build/test_merienda && build/test_merienda
#include <cassert>
#include <cstdio>
#include "../bito_merienda.h"

static uint32_t fijo(uint32_t minimo, uint32_t) { return minimo; }

int main() {
  Merienda::Escena e;
  e.azar = fijo;
  e.reiniciar(0, 0, 0);
  const uint8_t vivo = Vida::NINEZ;

  e.actualizar(1000, Merienda::INDICIO_MS - 1, vivo, true);
  assert(e.fase == Merienda::CALMA);

  e.actualizar(2000, Merienda::INDICIO_MS, vivo, true);
  assert(e.fase == Merienda::INDICIO);
  e.actualizar(2000 + Merienda::INDICIO_DUR_MS, Merienda::INDICIO_MS + 2000, vivo, true);
  assert(e.fase == Merienda::CALMA);

  // El sueño no avanza la vigilia: el mismo hambre no reabre el indicio.
  e.actualizar(2000 + Merienda::INDICIO_DUR_MS + 10, Merienda::INDICIO_MS + 2000, vivo, false);
  assert(e.fase == Merienda::CALMA);

  e.proximo = 0;
  e.actualizar(2000 + Merienda::INDICIO_DUR_MS + Merienda::CALMA_INDICIO_MIN_MS + 20,
               Merienda::OFERTA_MS, vivo, true);
  assert(e.fase == Merienda::CRECE);
  assert(e.inclina[0] == 0);
  const uint32_t creceDesde = e.desde;
  e.actualizar(creceDesde + Merienda::CRECE_MS, Merienda::OFERTA_MS + Merienda::CRECE_MS, vivo, true);
  assert(e.fase == Merienda::ESPERA);
  assert(Merienda::ESPERA_MS >= (BITO_FAST_TEST ? 30000u : 30u * 60000u));
  int manzanaX = 0, manzanaY = 0, manzanaR = 0;
  e.fruta(e.desde + 10, manzanaX, manzanaY, manzanaR);
  assert(e.enFruta(manzanaX, manzanaY, e.desde + 10));
  assert(e.enFruta(manzanaX - 20, manzanaY, e.desde + 10));
  assert(!e.enFruta(120, 180, e.desde + 10));
  assert(!e.enFruta(90, 100, e.desde + 10));

  const uint32_t esperaDesde = e.desde;
  e.actualizar(esperaDesde + Merienda::ESPERA_MS, Merienda::OFERTA_MS + Merienda::ESPERA_MS, vivo, true);
  assert(e.fase == Merienda::GUARDA);
  e.actualizar(e.desde + Merienda::GUARDA_MS, Merienda::OFERTA_MS + Merienda::ESPERA_MS + 1000, vivo, true);
  assert(e.fase == Merienda::CALMA);
  assert(!e.frutaVisible());

  // Tras una ausencia larga, una sola oferta.
  e.proximo = 0;
  e.actualizar(e.desde + 1, Merienda::OFERTA_MS + 600000, vivo, true);
  assert(e.fase == Merienda::CRECE);
  e.actualizar(e.desde + Merienda::CRECE_MS, Merienda::OFERTA_MS + 600000 + Merienda::CRECE_MS, vivo, true);
  assert(e.empezarComida(e.desde + 20));
  e.actualizar(e.desde + Merienda::ACERCAR_MS + 1500, Merienda::OFERTA_MS + 603000, vivo, true);
  assert(e.comidaNueva && e.comidas == 1);
  e.actualizar(e.desde + Merienda::ACERCAR_MS + 1600, Merienda::OFERTA_MS + 603100, vivo, true);
  assert(!e.comidaNueva && e.comidas == 1);
  e.actualizar(e.desde + Merienda::COMIDA_MS, Merienda::OFERTA_MS + 604000, vivo, true);
  assert(e.fase == Merienda::CALMA);
  assert(e.hambre(Merienda::OFERTA_MS + 604000) == 1000);
  assert(!e.pideFrase(Merienda::OFERTA_MS + 604000, vivo));

  Merienda::Escena huevo;
  huevo.reiniciar(0, 0, 0);
  huevo.actualizar(5000, Merienda::HAMBRE_MS + 1000, Vida::HUEVO, true);
  assert(huevo.fase == Merienda::CALMA);
  assert(!huevo.pideFrase(Merienda::HAMBRE_MS + 1000, Vida::HUEVO));

  Merienda::Escena tarde;
  tarde.azar = fijo;
  tarde.reiniciar(0, 0, 0);
  tarde.actualizar(10, Merienda::HAMBRE_MS, vivo, true);
  assert(tarde.pideFrase(Merienda::HAMBRE_MS, vivo));
  assert(tarde.fase == Merienda::CRECE);
  assert(tarde.inclina[0] == 0);

  Merienda::Apetito a = {7, 1000, 2, 0};
  a.crc = a.comprobar();
  assert(a.valida());
  a.comidas = 3;
  assert(!a.valida());

  std::puts("MERIENDA_OK");
}
