#include <cassert>
#include "../bito_brillo.h"
#include "../bito_carga.h"

int main() {
  Brillo b;
  uint32_t t = UINT32_MAX - 3000;
  assert(!Brillo::toca(t + BITO_TENUE_MS - 1, t) && Brillo::toca(t + BITO_TENUE_MS, t));
  assert(BITO_TENUE_MS < BITO_PRESENCIA_MS && BITO_PRESENCIA_MS < BITO_SIESTA_MS);
  assert(BITO_TENUE_MS == (BITO_FAST_TEST ? 30000u : 600000u));
  assert(b.actualizar(t, false) == 255);
  // Baja de a poco, sin escalones grandes, y no sale del rango.
  int previo = b.actualizar(t, true);
  assert(previo == 255);
  for (int i = 0; i < 200; ++i) {
    const int n = b.actualizar(t += 40, true);
    assert(n <= previo && previo - n <= 4 && n >= BITO_BRILLO_TENUE);
    previo = n;
  }
  assert(previo == BITO_BRILLO_TENUE);
  // Un contacto lo devuelve en 0,3 s, también a mitad de la bajada.
  b.actualizar(t, false);
  assert(b.actualizar(t + 300, false) == 255);
  b.actualizar(t += 1000, true);
  const int medio = b.actualizar(t + 2000, true);
  assert(medio > BITO_BRILLO_TENUE && medio < 255);
  assert(b.actualizar(t + 2000, false) == medio && b.actualizar(t + 2300, false) == 255);

  // Al bajar la luz la batería se recupera un poco: no es un cargador.
  DetectorCarga d;
  uint32_t m = 1000;
  for (; m < 60000; m += 5000) d.medir(m, 3800, 3800, false, false, 255);
  for (int i = 0; i < 40; ++i, m += 5000)
    d.medir(m, 0, uint16_t(3800 + (i < 5 ? i * 6 : 30)), false, false, i ? 90 : 170);
  assert(d.estable == CARGA_DESCONECTADA && !d.sesion);
  // Un cargador de verdad se sigue viendo con la luz baja.
  for (int i = 0; i < 12; ++i, m += 5000) d.medir(m, 0, uint16_t(3830 + i * 8), false, false, 90);
  assert(d.estable == CARGA_CARGANDO);
}
