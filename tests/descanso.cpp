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
}
