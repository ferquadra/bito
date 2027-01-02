#include <cassert>
#include "../bito_descanso.h"

int main() {
  Descanso d;
  EditorHora editor;
  assert(Descanso::clasificar(-1) == Descanso::SIN_HORA);
  for (int s = 0; s < 86400; ++s) {
    const auto fase = Descanso::clasificar(s);
    assert((fase == Descanso::NOCHE) == !editor.permiteAudio(s));
    if (s >= 28800 && s < 72000) assert(fase == Descanso::DIA);
    if (s >= 72000 && s < 77400) assert(fase == Descanso::CALMA);
    if (s >= 77400 && s < 79200) assert(fase == Descanso::SOMNOLENCIA);
  }
  uint32_t t = UINT32_MAX - 20000;
  assert(d.actualizar(79199, t, true));
  assert(d.actualizar(79200, ++t, false) && d.dormido());
  assert(d.conLuz(t + 44999) && !d.conLuz(t + 45000));
  assert(!d.actualizar(0, t + 7200000, false) && !d.conLuz(t + 7200000));
  t += 36000000;
  assert(d.actualizar(28800, t, false) && d.despertando && d.conLuz(t));
  assert(!d.actualizar(28803, t + 3199, false) && d.despertando);
  assert(!d.actualizar(28803, t + 3200, false) && !d.despertando);
  assert(d.actualizar(84600, t + 4000, true) && d.dormido());
  assert(d.actualizar(43200, t + 5000, true) && !d.despertando && !d.dormido());
  assert(d.actualizar(28799, t + 6000, true) && d.dormido());
  assert(d.actualizar(28801, t + 8000, false) && d.despertando);

  assert(Descanso::esperaUs(79200, 0) == 36000000000ULL);
  assert(Descanso::esperaUs(86399, 500) == 28800500000ULL);
  assert(Descanso::esperaUs(28799, 999) == 1000);
  assert(!Descanso::esperaUs(-1, 0) && !Descanso::esperaUs(28800, 0));
  t = UINT32_MAX - 60000;
  d.actualizar(0, t, true);
  assert(!d.agitar(t + 44999));
  t += 45000;
  for (int i = 0; i < 10; ++i) {
    assert(d.agitar(t) && !d.dormido() && d.conLuz(t) && d.despertando);
    assert(!editor.permiteAudio(120));
    assert(!d.regresoMs(t + 24999));
    assert(d.regresoMs(t + 26000) == 1000);
    assert(!d.actualizar(120, t + 29000, false));
    assert(d.regresoMs(t + 29000) == 4000);
    d.interactuar(t + 29000);
    assert(!d.regresoMs(t + 29000) && !d.regresoMs(t + 53999));
    assert(!d.actualizar(150, t + 58999, false) && d.vigilia);
    assert(d.regresoMs(t + 58999) == 4999);
    t += 59000;
    assert(d.actualizar(151, t, false) && d.dormido() && !d.conLuz(t));
    assert(!d.regresoMs(t));
  }
  assert(d.agitar(t));
  assert(d.regresoMs(t + 28000) == 3000);
  assert(d.actualizar(28800, t + 29000, false) && !d.regresoMs(t + 29000));
  assert(!d.dormido() && !d.vigilia && !d.despertando && d.conLuz(t + 40000));

  // Siesta: vence a las cuatro horas del último contacto, también cruzando millis().
  Descanso s;
  t = UINT32_MAX - 5000;
  s.actualizar(28800, t, true);
  assert(!s.tocaSiesta(t + BITO_SIESTA_MS - 1) && s.tocaSiesta(t + BITO_SIESTA_MS));
  s.contacto(t + 1000);
  assert(!s.tocaSiesta(t + BITO_SIESTA_MS) && s.tocaSiesta(t + 1000 + BITO_SIESTA_MS));
  t += 1000 + BITO_SIESTA_MS;
  // Un contacto durante el cabeceo la cancela y da otras cuatro horas.
  s.empezarCabeceo(t);
  assert(!s.regresoMs(t + 2000) && s.regresoMs(t + 4000) == 2000 && !s.dormirse(t + 6999));
  s.contacto(t + 6999);
  assert(!s.dormirse(t + 7000) && !s.dormido() && !s.tocaSiesta(t + 7000));
  t += 6999 + BITO_SIESTA_MS;
  assert(s.tocaSiesta(t));
  s.empezarCabeceo(t);
  t += 7000;
  assert(s.dormirse(t) && s.dormido() && s.conLuz(t) && !s.conLuz(t + 45000));
  // Cambiar de etapa de día no la corta. De noche sigue a oscuras.
  assert(!s.actualizar(72000, t + 50000, false) && s.siesta && s.etapa == Descanso::CALMA);
  assert(!s.conLuz(t + 50000));
  Descanso n = s;
  assert(n.actualizar(79200, t + 60000, false) && !n.siesta && n.dormido() && !n.conLuz(t + 60000));
  assert(n.actualizar(28800, t + 70000, false) && n.despertando && !n.tocaSiesta(t + 80000));
  assert(s.despertarSiesta(t + 60000) && !s.dormido() && s.despertando && s.conLuz(t + 60000));
  assert(!s.despertarSiesta(t + 60001));
  assert(!s.tocaSiesta(t + 60000 + BITO_SIESTA_MS - 1));
  assert(Descanso::esperaSiestaUs(43200, 0) == 36000000000ULL);
  assert(!Descanso::esperaSiestaUs(79200, 0) && !Descanso::esperaSiestaUs(-1, 0));

  // Pedida desde el menú: a oscuras a los dos segundos, y al despertar queda despierto.
  Descanso r;
  t = UINT32_MAX - 5000;
  r.actualizar(43200, t, true);
  r.empezarCabeceo(t);
  r.pronto = true;
  t += Descanso::CABECEO_MS;
  assert(r.dormirse(t) && r.siesta && r.conLuz(t + 1999) && !r.conLuz(t + 2000));
  assert(r.graciaMs(t + 2000) == 28000 && !r.graciaMs(t + 30000));
  assert(!r.actualizar(43300, t + 60000, false) && r.siesta);
  assert(r.despertarSiesta(t + 60000) && !r.pronto && !r.dormido() && !r.graciaMs(t + 60000));
  assert(!r.actualizar(43400, t + 60000 + Descanso::VIGILIA_MS * 4, false) && !r.dormido());
  assert(!r.tocaSiesta(t + 60000 + BITO_SIESTA_MS - 1));
  // La que llega sola por falta de contacto sigue con su luz de siempre.
  r.empezarCabeceo(t + 70000);
  assert(r.dormirse(t + 77000) && r.conLuz(t + 77000 + 44999) && !r.graciaMs(t + 77000));

  // Velada: el menú lo despierta a cualquier hora de la noche y vuelve a dormirse.
  const int HORAS[] = {79200, 86399, 0, 10800, 28700};
  for (int hora : HORAS) {
    Descanso v;
    t = UINT32_MAX - 30000;
    v.actualizar(hora, t, true);
    t += 60000;
    assert(v.dormido() && !v.conLuz(t) && !v.terminaVelada(t));
    assert(v.velar(t) && v.velada && !v.dormido() && v.conLuz(t) && v.despertando && !v.velar(t));
    assert(!v.actualizar(hora, t + Descanso::DESPERTAR_MS, false) && !v.despertando && !v.dormido());
    assert(!v.tocaSiesta(t + BITO_SIESTA_MS));
    v.ocupado = true;
    assert(!v.terminaVelada(t + BITO_VELADA_MS * 5));
    v.ocupado = false;
    assert(!v.terminaVelada(t + BITO_VELADA_MS - 1) && v.terminaVelada(t + BITO_VELADA_MS));
    t += BITO_VELADA_MS;
    v.empezarCabeceo(t);
    assert(v.dormirse(t + Descanso::CABECEO_MS) && !v.velada && !v.siesta && v.dormido());
    // Recién sacudido también se puede abrir.
    t += 60000;
    assert(v.agitar(t) && v.vigilia && !v.velar(t) && v.velada && !v.vigilia && !v.dormido());
    // A las ocho empieza el día normal.
    assert(v.actualizar(28800, t + 1000, false) && !v.velada && !v.dormido() && v.etapa == Descanso::DIA);
  }
  // A las 22 no corta lo pedido. Sin nada en curso se duerme como siempre.
  Descanso c;
  c.actualizar(79199, 1000, true);
  c.ocupado = true;
  assert(!c.actualizar(79200, 2000, false) && c.velada && !c.dormido());
  c.actualizar(79199, 3000, true);
  c.ocupado = false;
  assert(!c.velada && c.actualizar(79200, 4000, false) && c.dormido());
}
