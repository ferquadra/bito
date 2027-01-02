#pragma once

#include "bito_nave.h"

// La estrellita: una varilla de chispas que se consume en la mano de BITO y le
// ilumina la cara. Un toque le saca más chispas. No guarda nada.
namespace Bengala {
using Nave::Chispa;
using Nave::entre;
using Objetos::Marco;
using Objetos::Punto;
using Objetos::Tela;
using Objetos::color;

constexpr float PRENDE_S = 1.5f, ARDE_S = BITO_FAST_TEST ? 8.f : 40.f, COLA_S = 4.2f, LARGO = 62.f, MAS_S = 1.4f;
constexpr float APAGA_S = PRENDE_S + ARDE_S;
constexpr int CHISPAS = 48;
enum Suceso : uint8_t { PRENDIO = 1, APAGO = 2, FIN = 4 };

struct Estado {
  bool prendida = false;
  float t = 0, mas = 0, x = 0, y = 0;  // x, y: donde arde
  float manoX = 0, manoY = 0;
  uint32_t marca = 0, semilla = 1;
  uint8_t proxima = 0;
  Chispa chispas[CHISPAS];

  bool activa() const { return prendida; }
  void cerrar() { prendida = false; }
  float azar(float a, float b) {
    semilla = semilla * 1664525u + 1013904223u;
    return a + (b - a) * float(semilla >> 16) / 65536.f;
  }
  void empezar(uint32_t ahora, uint32_t azarInicial) {
    prendida = true;
    t = mas = 0.f;
    marca = ahora;
    semilla = azarInicial | 1u;
    for (Chispa &c : chispas) c.vida = 0.f;
  }
  bool arde() const { return t > PRENDE_S && t < APAGA_S; }
  bool tocar() {
    if (!arde()) return false;
    mas = MAS_S;
    return true;
  }
  float consumida() const { return entre((t - PRENDE_S) / ARDE_S, 0.f, 1.f); }
  float fuerza() const {
    if (!arde()) return 0.f;
    const float extra = entre(mas / 0.9f, 0.f, 1.f);
    return entre((t - PRENDE_S) * 2.5f, 0.f, 1.f) * (1.f + 0.7f * extra) * (t > APAGA_S - 0.6f ? 1.5f : 1.f);
  }
  // La varilla sale de la mano, apenas inclinada.
  void sostener(float mx, float my) {
    constexpr float C = 0.248f, S = -0.969f;
    manoX = mx;
    manoY = my;
    const float l = 12.f + LARGO * (1.f - consumida());
    x = mx + C * l;
    y = my + S * l;
  }
  void echar(float vx, float vy, float vida, float cae, uint32_t tinta, float r) {
    chispas[proxima] = {x, y, vx, vy, vida, cae, tinta, r};
    proxima = uint8_t((proxima + 1) % CHISPAS);
  }

  uint8_t actualizar(uint32_t ahora) {
    uint8_t s = 0;
    if (!prendida) return 0;
    if (ahora - marca > 400) marca = ahora - 400;
    while (prendida && ahora - marca >= Nave::PASO_MS) {
      marca += Nave::PASO_MS;
      const float antes = t;
      t += Nave::DT;
      if (mas > 0.f) mas -= Nave::DT;
      for (Chispa &c : chispas) {
        if (c.vida <= 0.f) continue;
        c.vida -= Nave::DT;
        c.x += c.vx * Nave::DT;
        c.y += c.vy * Nave::DT;
        c.vy += c.cae * Nave::DT;
      }
      if (antes <= PRENDE_S && t > PRENDE_S) s |= PRENDIO;
      if (arde() && azar(0.f, 1.f) < (mas > 0.f ? 0.95f : 0.4f))
        echar(azar(-45.f, 45.f), azar(-60.f, 25.f), azar(0.5f, 1.1f), 150.f, 0xFFB03A, azar(0.9f, 1.7f));
      if (antes < APAGA_S && t >= APAGA_S) {
        s |= APAGO;
        mas = 0.f;
        for (int k = 0; k < 40; ++k) {
          const int a = int(azar(0.f, 64.f));
          const float v = azar(60.f, 170.f);
          echar(v * Objetos::coseno64(a), v * Objetos::seno64(a), azar(0.4f, 1.f), 110.f, k & 1 ? 0xFFF3B0 : 0xFFC04A, azar(1.f, 2.4f));
        }
      }
      if (t >= APAGA_S + COLA_S) {
        prendida = false;
        s |= FIN;
      }
    }
    return s;
  }
  // Cuánto se oscurece todo lo demás.
  float penumbra() const { return entre(t / 1.2f, 0.f, 1.f) * entre(APAGA_S + 2.4f - t, 0.f, 1.f); }
};

// La bengala es la única luz: oscurece la pantalla y entibia lo que está cerca.
// Todo con enteros y tablas, porque toca cada píxel en cada cuadro.
inline void iluminar(Tela &g, const Estado &e) {
  const float osc = e.penumbra();
  if (osc <= 0.01f) return;
  static uint8_t lejos[901];
  static bool lista = false;
  if (!lista) {
    for (int i = 0; i <= 900; ++i) lejos[i] = uint8_t(255.f / (1.f + float(i) * 128.f / 3600.f));
    lista = true;
  }
  // El parpadeo cambia pocas veces por segundo: menos píxeles para mandar.
  const int tic = int(e.t * 9.f);
  const float par = 1.f + 0.06f * Objetos::seno64(tic * 23) + 0.04f * Objetos::seno64(tic * 41);
  const float amb = 1.f - 0.62f * osc, f = e.fuerza() * par;
  static uint16_t R[256], V[256], A[256], S[256];
  for (int k = 0; k < 256; ++k) {
    const float u = f * float(k) / 255.f;
    R[k] = uint16_t(256.f * (amb + 1.05f * u));
    V[k] = uint16_t(256.f * (amb + 0.66f * u));
    A[k] = uint16_t(256.f * (amb + 0.60f * u));
    S[k] = uint16_t(7.f * u);
  }
  const int px = int(e.x), py = int(e.y);
  for (int fila = 0; fila < g.alto; ++fila) {
    const int dy = fila + g.origenY - py, dy2 = dy * dy;
    uint16_t *p = g.pixeles + fila * g.ancho;
    for (int x = 0; x < g.ancho; ++x) {
      const int dx = x - px;
      int d = (dx * dx + dy2) >> 7;
      const int k = lejos[d > 900 ? 900 : d];
      const uint32_t c = p[x];
      uint32_t r = ((c >> 11) * R[k] >> 8) + S[k], v = (((c >> 5) & 63) * V[k] >> 8) + S[k], a = (c & 31) * A[k] >> 8;
      if (r > 31) r = 31;
      if (v > 63) v = 63;
      if (a > 31) a = 31;
      p[x] = uint16_t(r << 11 | v << 5 | a);
    }
  }
}

inline void varilla(Tela &g, const Estado &e) {
  constexpr float C = 0.248f, S = -0.969f;
  const Punto pie = {e.manoX - 9.f * C, e.manoY - 9.f * S}, base = {e.manoX + 12.f * C, e.manoY + 12.f * S},
              punta = {e.manoX + (12.f + LARGO) * C, e.manoY + (12.f + LARGO) * S}, arde = {e.x, e.y};
  const float q = e.consumida();
  Objetos::linea(g, pie, punta, 2.f, color(0x8A8F99));
  if (q < 1.f) Objetos::linea(g, base, arde, 4.6f, color(0xB9BEC9));
  if (q > 0.f) Objetos::linea(g, arde, punta, 2.4f, color(0x4A4038));
}

inline void chispas(Tela &g, const Estado &e) {
  const float f = e.fuerza();
  if (f > 0.f) {
    // Los rayos cambian en cada cuadro, pero son los mismos en todas las franjas.
    uint32_t s = uint32_t(e.t * 50.f) * 2654435761u | 1u;
    auto azar = [&s](float a, float b) {
      s = s * 1664525u + 1013904223u;
      return a + (b - a) * float(s >> 16) / 65536.f;
    };
    static const uint32_t T[] = {0xFFFFFF, 0xFFF3B0, 0xFFD34D, 0xFFB35C};
    const int n = int(13.f * f);
    for (int k = 0; k < n; ++k) {
      const int a = int(azar(0.f, 64.f));
      const float c = Objetos::coseno64(a), sn = Objetos::seno64(a), l0 = azar(3.f, 10.f), l1 = l0 + azar(7.f, 27.f) * fminf(1.5f, f);
      const Punto fin = {e.x + c * l1, e.y + sn * l1};
      Objetos::linea(g, {e.x + c * l0, e.y + sn * l0}, fin, 1.5f, color(T[int(azar(0.f, 3.99f))]), 0.95f);
      if (k % 3) continue;
      for (int z = -1; z <= 1; ++z)
        Objetos::linea(g, fin, {fin.x + 5.f * Objetos::coseno64(a + 9 * z), fin.y + 5.f * Objetos::seno64(a + 9 * z)}, 1.1f, color(0xFFF3B0), 0.9f);
    }
    Nave::punto(g, e.x, e.y, 7.f * f, color(0xFFE9A0), 0.55f);
    Nave::punto(g, e.x, e.y, 4.2f, 0xFFFF, 1.f);
  }
  if (e.t > APAGA_S) {
    const float u = e.t - APAGA_S;
    for (int k = 0; k < 7; ++k) {
      const float h = 9.f * float(k) + 16.f * u;
      Nave::punto(g, e.x + 6.f * sinf(h * 0.09f + u * 2.f), e.y - 6.f - h, 3.f + 0.9f * float(k), color(0xB8C2CC),
                  0.34f * entre(u * 2.f, 0.f, 1.f) * entre(2.6f - u, 0.f, 1.f) * (1.f - float(k) / 7.f));
    }
  }
  for (const Chispa &c : e.chispas)
    if (c.vida > 0.f) Nave::punto(g, c.x, c.y, c.r, color(c.tinta), entre(c.vida * 3.f, 0.f, 1.f));
}
}  // namespace Bengala
