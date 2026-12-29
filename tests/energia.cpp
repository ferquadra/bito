#include <cassert>
#include <initializer_list>
#include "../bito_energia.h"
#include "../bito_descanso.h"

int main() {
  Energia e;
  e.medir(3900, false, true);
  for (int i = 0; i < 15; ++i) e.medir(3150, true, true);
  e.medir(3100, false, true);
  e.medir(0, false, true);
  e.medir(3900, false, true);
  assert(!e.baja && !e.critica);

  // Histéresis y confirmación de varias muestras incluso en calibración.
  for (int i = 0; i < 12; ++i) e.medir(3300, false, false);
  assert(e.baja && !e.critica);
  for (int i = 0; i < 10; ++i) e.medir(3650, false, false);
  assert(e.baja);
  for (int i = 0; i < 12; ++i) e.medir(3850, false, false);
  assert(!e.baja);

  for (int segundo : {0, 28800, 43200}) {
    e.restaurar(false);
    e.medir(3300, false, true);
    e.medir(3300, false, true);
    assert(!e.critica);
    e.medir(3300, false, true);
    assert(e.critica);
    const bool retenida = e.critica;
    Energia reinicio;
    reinicio.restaurar(retenida);
    // Rebote sostenido sin subida posterior y conexión breve.
    for (int i = 0; i < 10; ++i) reinicio.medir(3810, false, true);
    assert(reinicio.critica);
    for (int i = 0; i < 3; ++i) reinicio.medir(4050, false, true);
    reinicio.medir(3500, false, true);
    assert(reinicio.critica);
    for (int i = 0; i < 10; ++i) reinicio.medir(3980, false, true);
    assert(!reinicio.critica && !reinicio.baja);
    Descanso d;
    d.actualizar(segundo, 0, true);
    assert(d.dormido() == (segundo == 0));
  }
}
