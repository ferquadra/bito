#include <cassert>
#include <cstring>
#include "../bito_tormenta.h"

using namespace Tormenta;

int main() {
  // Sin ayuda: orden de fases, diez minutos de lluvia y tres etapas al final.
  Estado e;
  uint32_t t = UINT32_MAX - 60000;
  e.empezar(t);
  int fases[9] = {}, truenos = 0, mayor = 0;
  uint32_t llueve = 0, afloja[4] = {};
  Suceso s = NINGUNO;
  int previa = -1;
  while (s != TERMINA) {
    t += 40;
    const int antes = e.golpes;
    s = e.actualizar(t);
    truenos += s == TRUENO;
    if (e.fase != previa && e.activa()) {
      assert(int(e.fase) > previa);
      previa = e.fase;
      ++fases[e.fase];
    }
    if (e.fase == LLUVIA && !llueve) llueve = t;
    if (e.golpes != antes) afloja[e.golpes] = t;
    if (e.quedan() > mayor) mayor = e.quedan();
    assert(e.gris >= 0 && e.gris <= 1 && e.lluvia >= 0 && e.lluvia <= 1);
  }
  assert(mayor == NUBES && truenos >= 2 && !e.ayudado && fases[ENOJO] == 1 && !fases[SOL]);
  assert(afloja[1] - llueve >= DURA_MS && afloja[1] - llueve < DURA_MS + 100);
  assert(BITO_FAST_TEST || DURA_MS == 600000);
  assert(afloja[2] - afloja[1] >= ETAPA_SOLA_MS && afloja[3] > afloja[2] && !e.quedan());

  // Tocada en cualquier momento: con 1, 2 o más nubes hacen falta 1, 2 o 3 toques.
  for (uint32_t cuando = 100; cuando < 80000; cuando += 700) {
    Estado d;
    t = 5000;
    d.empezar(t);
    while (t < 5000 + cuando) d.actualizar(t += 20);
    const int nubes = d.quedan(), hacen = nubes < 3 ? nubes : 3;
    int toques = 0;
    while (d.fase < SOL) {
      const int n = d.quedan();
      if (d.tocar(t)) {
        ++toques;
        assert(d.quedan() < n && !d.tocar(t + REBOTE_MS - 1));
      }
      for (int i = 0; i < 25; ++i) d.actualizar(t += 20);
    }
    assert(toques == hacen && d.fase == SOL && d.ayudado && !d.quedan());
  }

  // Un solo toque antes de formarse: el resto se va solo y no llega a llover.
  Estado u;
  t = 1;
  u.empezar(t);
  while (t < 28000) u.actualizar(t += 40);
  assert(u.tocar(t));
  while (u.fase < SOL) {
    u.actualizar(t += 40);
    assert(u.fase != LLUVIA && t < 80000);
  }
  // Un solo toque con lluvia: queda más floja hasta que se cumple el tiempo.
  Estado w;
  t = 1;
  w.empezar(t);
  while (w.fase != LLUVIA) w.actualizar(t += 40);
  const uint32_t ll = t;
  assert(w.tocar(t));
  while (t - ll < DURA_MS - 100) w.actualizar(t += 40);
  assert(w.golpes == 1 && w.quedan() == 3 && w.lluvia < 0.7f);

  // Dibujo: por franjas da lo mismo que entero y no se sale del lienzo.
  static uint16_t todo[240 * 240], tiras[240 * 240 + 480];
  for (uint32_t paso = 0; paso < 120; ++paso) {
    Estado d;
    t = 1000;
    d.empezar(t);
    if (paso > 60) d.adelantar(t);
    while (t < 1000 + paso * 900) {
      d.actualizar(t += 60);
      if (paso > 90 && t > 3000) d.tocar(t);
    }
    memset(todo, 0, sizeof todo);
    memset(tiras, 0x5A, sizeof tiras);
    memset(tiras, 0, sizeof todo);
    Tela g{todo, 240, 240, 0};
    dibujarFondo(g, d, t);
    dibujarFrente(g, d, t, 120, 80, 60);
    for (int y = 0; y < 240; y += 40) {
      Tela f{tiras + y * 240, 240, 40, y};
      dibujarFondo(f, d, t);
      dibujarFrente(f, d, t, 120, 80, 60);
    }
    assert(!memcmp(todo, tiras, sizeof todo) && tiras[240 * 240] == 0x5A5A);
  }

  // La copia de las nubes se ve igual que dibujarlas, salvo el vaivén de unos cuadros.
  static uint16_t memoria[Copia::ANCHO * Copia::ALTO];
  Copia c;
  c.pixeles = memoria;
  Estado n;
  t = 1000;
  n.empezar(t);
  n.adelantar(t);
  const uint16_t FONDO = 0x1146;
  for (int i = 0; i < 400; ++i) {
    n.actualizar(t += 40);
    c.renovar(n, t, FONDO);
  }
  assert(c.sirve());
  c.listas = 3;
  for (int i = 0; i < 3; ++i) c.renovar(n, t, FONDO);
  for (auto &p : todo) p = FONDO;
  for (int i = 0; i < 240 * 240; ++i) tiras[i] = FONDO;
  Tela a{todo, 240, 240, 0}, b{tiras, 240, 240, 0};
  dibujarFondo(a, n, t);
  dibujarFondo(b, n, t, &c, FONDO);
  int distintos = 0;
  for (int y = 0; y < 46; ++y) for (int x = 0; x < 240; ++x) distintos += todo[y * 240 + x] != tiras[y * 240 + x];
  assert(!distintos);
  // Al irse una nube vuelve al dibujo directo.
  assert(n.tocar(t));
  c.renovar(n, t, FONDO);
  assert(!c.sirve());

  // Disolverla desde cualquier momento la termina en dos segundos, sin final.
  for (uint32_t cuando = 50; cuando < 75000; cuando += 1900) {
    Estado d;
    t = 9000;
    d.empezar(t);
    while (t < 9000 + cuando) d.actualizar(t += 20);
    if (cuando % 3 == 0) d.tocar(t);
    const uint32_t pide = t;
    Suceso r = NINGUNO;
    while (r != TERMINA) {
      d.disolver(t);
      r = d.actualizar(t += 20);
      assert(d.fase != SOL && d.fase != ENOJO && t - pide < 2200);
    }
    assert(!d.activa());
  }
}
