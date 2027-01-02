#include <cassert>
#include <cstdio>
#include <cstring>
#include "../bito_bengala.h"

using namespace Nave;

// Un jugador con demora y dedo impreciso. Le apunta a donde ve la nave, o
// calcula adónde va a estar.
static int partida(uint32_t semilla, bool adelanta, int &tiros) {
  Estado e, dado;
  dado.semilla = semilla * 31u + 7u;
  uint32_t t = UINT32_MAX - 20000, ultimo = t;
  e.empezar(t, semilla);
  int estrellas = 0, pegos = 0, sumaS = 0;
  float hx[8] = {}, hy[8] = {}, espera = 1.5f;
  for (int i = 0; i < 300 * 25 && e.activa(); ++i) {
    const uint8_t s = e.actualizar(t += 40);
    pegos += !!(s & PEGO);
    estrellas += !!(s & ESTRELLA);
    sumaS += !!(s & PREMIO);
    assert(e.x > -60.f && e.x < 420.f && e.quedan <= TIROS && e.pegadas <= NAVES);
    for (int k = 7; k; --k) hx[k] = hx[k - 1], hy[k] = hy[k - 1];
    hx[0] = e.x, hy[0] = e.y;
    if (e.fase == VUELA && !e.vuela && float(t - ultimo) > espera * 1000.f && e.x > 26.f && e.x < 214.f) {
      const float dx = hx[4] - MANO_X, dy = hy[4] - MANO_Y, v = (hx[4] - hx[6]) / 0.08f;
      const float d = (sqrtf(dx * dx + dy * dy) - 16.f) / AVION_V + 0.16f;
      const int tx = int(entre(hx[4] + (adelanta ? v * d : 0.f), 8.f, 232.f) + dado.azar(-9.f, 9.f)), ty = int(hy[4] + dado.azar(-8.f, 8.f));
      if (e.tocar(tx, ty, t)) ++tiros, ultimo = t, espera = 1.5f + dado.azar(0.2f, 1.1f);
      assert(!e.vuela || !e.tocar(tx, ty, t));  // de a un avión
    }
    if (e.fase == ESTRELLAS && e.listo && e.t > 3.f) break;
  }
  assert(e.fase == ESTRELLAS && pegos == e.pegadas && estrellas == e.estrellas() && sumaS == 1);
  assert(e.estrellas() == (pegos > 1 ? pegos : 1));
  // Un toque en las estrellas empieza otra.
  assert(e.tocar(120, 200, t) && e.fase == VUELA && !e.pegadas && e.nave == 0);
  return pegos;
}

int main() {
  int tirosA = 0, tirosB = 0, a = 0, b = 0, cuenta[2][4] = {};
  const int N = 1500;
  for (int i = 0; i < N; ++i) {
    const int x = partida(i * 7919u + 3u, false, tirosA), y = partida(i * 7919u + 3u, true, tirosB);
    a += x, b += y;
    ++cuenta[0][x], ++cuenta[1][y];
  }
  printf("apunta: %d%% de tiros, 3 estrellas %d%%  adelanta: %d%%, %d%%\n", a * 100 / tirosA, cuenta[0][3] * 100 / N,
         b * 100 / tirosB, cuenta[1][3] * 100 / N);
  // Adelantarse tiene que valer la pena, y nunca ser seguro.
  // La dificultad que aprobó Fer: apuntar a la nave casi nunca alcanza.
  const int pa = a * 100 / tirosA, pb = b * 100 / tirosB;
  assert(pa >= 10 && pa <= 24 && pb >= 32 && pb <= 52 && pb > pa * 3 / 2);
  assert(cuenta[0][3] < N * 16 / 100 && cuenta[1][3] > N * 30 / 100 && cuenta[1][3] < N * 65 / 100);

  // Sin nadie jugando se va sola. Abajo no tira.
  Estado e;
  uint32_t t = 1000;
  e.empezar(t, 5);
  bool fin = false;
  while (e.activa() && t < 60000) {
    fin = e.actualizar(t += 40) & FIN;
    assert(!e.tocar(120, CIELO_Y, t) && e.quedan == TIROS);
  }
  assert(fin && !e.activa() && t > 29000 && t < 33000);
  // Un bloqueo largo no la hace saltar.
  e.empezar(t, 5);
  e.actualizar(t + 90000);
  assert(e.total < 0.5f);

  // El choque cubre el plato y la cúpula, no las esquinas.
  assert(choca(120, 60, 0, -1, 120, 50, 0) && !choca(120, 95, 0, -1, 120, 50, 0) && !choca(165, 50, 0, -1, 120, 50, 0));

  // Dibujo: por franjas igual que entero, y sin salirse.
  static uint16_t todo[240 * 241], tiras[240 * 241];
  const uint16_t fondo = color(0x102936);
  auto comparar = [&](void (*dibuja)(Tela &, const void *), const void *q) {
    for (int i = 0; i < 240 * 240; ++i) todo[i] = tiras[i] = (i / 240 > 130 && i % 240 > 70 && i % 240 < 170) ? 0x86DF : fondo;
    todo[240 * 240] = tiras[240 * 240] = 0x1234;
    Tela g{todo, 240, 240, 0};
    dibuja(g, q);
    for (int y = 0; y < 240; y += 40) {
      Tela f{tiras + y * 240, 240, 40, y};
      dibuja(f, q);
    }
    assert(!memcmp(todo, tiras, sizeof todo) && todo[240 * 240] == 0x1234);
  };
  auto dn = [](Tela &g, const void *q) {
    const Estado &n = *static_cast<const Estado *>(q);
    cielo(g, color(0x102936), n.total * 2.5f, n.total);
    dibujar(g, n, 168.f, 180.f);
  };
  for (uint32_t semilla = 1; semilla < 4; ++semilla) {
    t = 5000;
    e.empezar(t, semilla);
    for (int i = 0; i < 2600 && e.activa(); ++i) {
      e.actualizar(t += 40);
      if (i % 9 == 0) e.tocar(int(e.x), int(e.y), t);
      if (i % 23 == 0) comparar(dn, &e);
    }
  }
  Bengala::Estado v;
  t = UINT32_MAX - 9000;
  v.empezar(t, 9);
  assert(!v.tocar());
  auto db = [](Tela &g, const void *q) {
    const Bengala::Estado &n = *static_cast<const Bengala::Estado *>(q);
    cielo(g, color(0x102936), n.t, n.t);
    Bengala::varilla(g, n);
    Bengala::iluminar(g, n);
    Bengala::chispas(g, n);
  };
  int prendio = 0, apago = 0, i = 0;
  float previo = 0;
  for (; v.activa(); ++i) {
    const uint8_t s = v.actualizar(t += 40);
    v.sostener(203.f, 126.f);
    prendio += !!(s & Bengala::PRENDIO), apago += !!(s & Bengala::APAGO);
    assert(v.consumida() >= previo && v.fuerza() >= 0.f && v.fuerza() < 2.6f);
    previo = v.consumida();
    if (i == 100) assert(v.tocar() && v.mas > 0.f);
    if (i % 37 == 0) comparar(db, &v);
  }
  assert(prendio == 1 && apago == 1 && previo == 1.f);
  assert(i * 0.04f > Bengala::APAGA_S + 4.f && i * 0.04f < Bengala::APAGA_S + 4.5f);
  puts("NAVE_OK");
}
