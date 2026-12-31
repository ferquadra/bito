#include <cassert>
#include <cmath>
#include <cstring>
#include "../bito_regalos.h"

using namespace Regalos;

static uint32_t semilla = 5;
static uint32_t azar(uint32_t a, uint32_t b) {
  semilla = semilla * 1664525u + 1013904223u;
  return a + (semilla >> 8) % (b - a + 1);
}

// Aprieta y suelta. Devuelve cuántos regalos pidió.
static int apretar(Pulsador &p, uint32_t &t, uint32_t dura, bool mas, bool menos, bool puede = true) {
  int n = 0;
  for (uint32_t d = 0; d < dura; d += 5) n += p.medir(t += 5, mas, menos, puede);
  for (int i = 0; i < 20; ++i) n += p.medir(t += 5, false, false, puede);
  return n;
}

int main() {
  uint32_t t = UINT32_MAX - 3000;
  Pulsador p;
  assert(!apretar(p, t, 0, false, false));
  for (int i = 0; i < 10; ++i) assert(apretar(p, t, 150, true, false) == 1);
  assert(apretar(p, t, 1000, true, false) == 1);
  assert(!apretar(p, t, 15, true, false));      // ruido
  assert(!apretar(p, t, 5000, true, false));    // quedó apretado en una mochila
  assert(!apretar(p, t, 200, false, true));
  assert(!apretar(p, t, 3200, true, true));     // ajuste de hora
  assert(!apretar(p, t, 200, true, false, false));
  assert(apretar(p, t, 200, true, false) == 1);
  // Los dos juntos, soltando primero el «-»: tampoco es un regalo.
  for (int i = 0; i < 40; ++i) p.medir(t += 5, true, true, true);
  int n = 0;
  for (int i = 0; i < 40; ++i) n += p.medir(t += 5, true, false, true);
  for (int i = 0; i < 40; ++i) n += p.medir(t += 5, false, false, true);
  assert(!n);
  // Lo que ya estaba apretado al anularlo no cuenta. El siguiente sí.
  p.medir(t += 5, true, false, true);
  p.anular();
  assert(!apretar(p, t, 100, true, false) && apretar(p, t, 100, true, false) == 1);

  // Todos salen antes de repetir y nunca dos iguales seguidos.
  Estado e;
  int anterior = -1;
  for (int vuelta = 0; vuelta < 300; ++vuelta) {
    bool visto[TIPOS] = {};
    for (int i = 0; i < TIPOS; ++i) {
      e.pedir();
      e.empezar(t, 200.f, azar);
      assert(!visto[e.tipo] && e.tipo != anterior);
      visto[e.tipo] = true;
      anterior = e.tipo;
      e.fase = NADA;
    }
  }
  for (int i = 0; i < 9; ++i) e.pedir();
  assert(e.pedidos == COLA);

  // Recorrido continuo: cae, rebota, va a las manos y se guarda.
  e.empezar(t, 200.f, azar);
  float px = 0, py = 0, x, y, giro, talla;
  int sucesos[5] = {};
  bool primero = true;
  const uint32_t desde = t;
  while (e.activo()) {
    e.lugar(t, 120.f, 195.f, x, y, giro, talla);
    assert(talla >= 0.f && talla < 1.4f && y <= 209.f + 12.f && x > 100.f && x < 220.f);
    if (!primero) assert(fabsf(x - px) < 14.f && fabsf(y - py) < 36.f);
    primero = false;
    px = x;
    py = y;
    ++sucesos[e.actualizar(t += 20)];
  }
  assert(sucesos[TOCA_PISO] == 1 && sucesos[SE_ABRE] == 1 && sucesos[AGRADECE] == 1 && sucesos[GUARDADO] == 1);
  assert(t - desde > 8000 && t - desde < 8700);

  // Dibujo: igual entero que por franjas y sin salirse, para todas las sorpresas.
  static uint16_t todo[240 * 241], tiras[240 * 241];
  static Silueta silueta;
  for (int k = 0; k < TIPOS; ++k) {
    for (int f = CAE; f <= GUARDA; ++f) {
      e.fase = Fase(f);
      e.tipo = Tipo(k);
      e.desde = t;
      for (uint32_t d = 0; d < 1400; d += 190) {
        memset(todo, 0, sizeof todo);
        memset(tiras, 0, sizeof tiras);
        Tela g{todo, 240, 240, 0};
        lineas(g, e, t + d, 172, 160);
        dibujar(g, e, t + d, 172, 195, 7, &silueta);
        for (int fila = 0; fila < 240; fila += 40) {
          Tela s{tiras + fila * 240, 240, 40, fila};
          lineas(s, e, t + d, 172, 160);
          dibujar(s, e, t + d, 172, 195, 7, &silueta);
        }
        assert(!memcmp(todo, tiras, sizeof todo) && !todo[240 * 240]);
      }
    }
  }
  assert(TIPOS == 10);
  // La sombra oscurece alrededor del regalo sobre la panza clara, y no lejos.
  for (int k = 0; k < TIPOS; ++k) {
    silueta.preparar(Tipo(k), 1.f);
    const uint16_t panza = Objetos::color(0xF0E2FF);
    for (auto &p : todo) p = panza;
    Tela g{todo, 240, 240, 0};
    silueta.mostrar(g, 120.f, 120.f, 0.75f);
    int oscuros = 0;
    for (int y = 0; y < 240; ++y)
      for (int x = 0; x < 240; ++x)
        if (todo[y * 240 + x] != panza) {
          ++oscuros;
          assert(x > 85 && x < 160 && y > 85 && y < 160);
        }
    assert(oscuros > 500);
  }
}
