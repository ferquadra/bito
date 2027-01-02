// c++ -std=c++11 tests/merienda.cpp -o build/test_merienda && build/test_merienda
#include <cassert>
#include <cstdio>
#include <initializer_list>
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

  e.actualizar(2000 + Merienda::INDICIO_DUR_MS + 10, Merienda::INDICIO_MS + 2000, vivo, false);
  assert(e.fase == Merienda::CALMA);

  e.proximo = 0;
  e.actualizar(2000 + Merienda::INDICIO_DUR_MS + Merienda::CALMA_INDICIO_MIN_MS + 20,
               Merienda::OFERTA_MS, vivo, true);
  assert(e.fase == Merienda::CRECE);
  assert(e.ofertaConsumida);
  assert(e.especie < Merienda::ESPECIES);
  const uint8_t primera = e.especie;
  assert(Merienda::CRECE_MS == (BITO_FAST_TEST ? 4000u : 180000u));
  const uint32_t creceDesde = e.desde;
  float crecido = 0.f;
  for (uint32_t dt = 0; dt < Merienda::CRECE_MS; dt += 40) {
    const float ahora = e.crecimiento(creceDesde + dt);
    assert(ahora >= crecido && ahora - crecido < 0.02f);
    crecido = ahora;
    assert(!e.enFruta(200, 140, creceDesde + dt));
  }
  assert(crecido > 0.98f);
  e.actualizar(creceDesde + Merienda::CRECE_MS, Merienda::OFERTA_MS + Merienda::CRECE_MS, vivo, true);
  assert(e.fase == Merienda::ESPERA);
  assert(Merienda::ESPERA_MS >= (BITO_FAST_TEST ? 10000u : 10u * 60000u));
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

  e.proximo = 0;
  e.actualizar(e.desde + 1, Merienda::OFERTA_MS + 600000, vivo, true);
  assert(e.fase == Merienda::CRECE);
  assert(e.especie < Merienda::ESPECIES && e.especie != primera);
  e.actualizar(e.desde + Merienda::CRECE_MS, Merienda::OFERTA_MS + 600000 + Merienda::CRECE_MS, vivo, true);
  assert(e.empezarComida(e.desde + 20));
  e.actualizar(e.desde + Merienda::ACERCAR_MS + 1500, Merienda::OFERTA_MS + 603000, vivo, true);
  assert(e.comidaNueva && e.comidas == 1);
  e.actualizar(e.desde + Merienda::ACERCAR_MS + 1600, Merienda::OFERTA_MS + 603100, vivo, true);
  assert(!e.comidaNueva && e.comidas == 1);
  e.actualizar(e.desde + Merienda::COMIDA_MS, Merienda::OFERTA_MS + 604000, vivo, true);
  assert(e.fase == Merienda::CALMA);
  // La fruta saca cuarenta puntos, no todo.
  if (!BITO_FAST_TEST) assert(e.hambre(Merienda::OFERTA_MS + 604000) == Merienda::OFERTA_MS + 603000 - Merienda::FRUTA_MS + 1000);
  assert(!e.pideFrase(Merienda::OFERTA_MS + 604000, vivo));
  assert(!e.ofertaConsumida);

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
  tarde.marcarFrase();
  assert(!tarde.pideFrase(Merienda::HAMBRE_MS, vivo));
  assert(tarde.fase == Merienda::CRECE);

  Merienda::Escena antes;
  antes.azar = fijo;
  antes.reiniciar(0, 0, 0);
  antes.actualizar(10, Merienda::OFERTA_MS - 1, vivo, true);
  assert(antes.fase != Merienda::CRECE);

  // Todas las plantas tienen la fruta dentro de la pantalla y de su zona de toque.
  Merienda::Escena siembra;
  bool vistas[Merienda::ESPECIES] = {};
  uint8_t previa = Merienda::NINGUNA;
  for (int i = 0; i < 200; ++i) {
    siembra.sembrar();
    assert(siembra.especie < Merienda::ESPECIES && siembra.especie != previa);
    previa = siembra.especie;
    vistas[previa] = true;
    siembra.fase = Merienda::ESPERA;
    siembra.desde = 0;
    int x, y, radio;
    siembra.fruta(10, x, y, radio);
    assert(x - radio > 160 && x + radio < 240 && y - radio > 40 && y + radio < Merienda::MACETA_Y);
    for (int dx : {-14, 0, 14, 40}) assert(siembra.enFruta(x + dx, y, 10));
    assert(!siembra.enFruta(96, y, 10));
  }
  for (bool vista : vistas) assert(vista);

  Merienda::Apetito a = {7, 1000, 2, 0};
  a.crc = a.comprobar();
  assert(a.valida());
  a.comidas = 3;
  assert(!a.valida());

  Merienda::Aviso aviso = {};
  aviso.id = 7;
  aviso.actividadComida = 1000;
  aviso.version = 1;
  aviso.ofertaConsumida = 1;
  aviso.crc = aviso.comprobar();
  assert(aviso.valida());
  aviso.fraseHambre = 1;
  assert(!aviso.valida());

  // Cada fruta baja cuarenta puntos. La siguiente no viene sola: se pide.
  const struct { int hambre, una, dos; } CASOS[] = {{10, 0, 0}, {40, 0, 0}, {60, 20, 0}, {80, 40, 0}, {100, 60, 20}, {500, 60, 20}};
  for (const auto &c : CASOS) {
    Merienda::Escena m;
    m.azar = fijo;
    const uint64_t vida = 10 * Merienda::HAMBRE_MS;
    m.reiniciar(vida - Merienda::HAMBRE_MS * c.hambre / 100, 0, 0);
    uint32_t t = 1000;
    for (int n = 1; n <= 2; ++n) {
      assert(m.ofrecer(t));
      do {
        m.actualizar(t += 20, vida, vivo, true);
        if (m.fase == Merienda::ESPERA) m.empezarComida(t);
      } while (m.fase != Merienda::CALMA);
      assert(m.comidas == uint32_t(n));
      assert(m.hambre(vida) * 100 / Merienda::HAMBRE_MS == uint64_t(n == 1 ? c.una : c.dos));
      if (n == 1) for (int i = 0; i < 500; ++i) {
        m.actualizar(t += 20, vida, vivo, true);
        assert(m.fase == Merienda::CALMA);
      }
    }
  }

  std::puts("MERIENDA_OK");

  {
    // Desde el menú: crece rápido sin hambre, se come y la siguiente es normal.
    Merienda::Escena p;
    p.reiniciar(0, 3, 1000);
    uint32_t t = 1000;
    assert(p.ofrecer(t) && p.fase == Merienda::CRECE && !p.ofrecer(t));
    assert(p.crecimiento(t + Merienda::CRECE_PEDIDA_MS / 2) > 0.3f);
    p.actualizar(t + Merienda::CRECE_PEDIDA_MS - 1, 10, 1, true);
    assert(p.fase == Merienda::CRECE);
    p.actualizar(t += Merienda::CRECE_PEDIDA_MS, 10, 1, true);
    assert(p.aceptaFruta() && p.crecimiento(t) == 1.f);
    assert(p.empezarComida(t));
    p.actualizar(t + Merienda::COMIDA_MS, 20, 1, true);
    p.actualizar(t + Merienda::COMIDA_MS + 1, 20, 1, true);
    assert(p.comidas == 4 && p.fase == Merienda::CALMA && p.hambre(20) == 0);
    p.actualizar(t += Merienda::COMIDA_MS + Merienda::CALMA_INDICIO_MAX_MS * 2, 20 + Merienda::HAMBRE_MS, 1, true);
    assert(p.fase == Merienda::CRECE && p.tardaMs == Merienda::CRECE_MS);
  }
}
