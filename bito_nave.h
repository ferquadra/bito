#pragma once

#include <math.h>
#include <stdint.h>
#include "bito_config.h"
#include "bito_objetos.h"

// La nave: tres naves, tres avioncitos para cada una. Un toque en el cielo tira
// uno hacia ese punto y vuela derecho. El choque se mide durante todo el vuelo
// contra la forma de la nave, que nunca frena: hay que tirar adelante.
// Termina con una, dos o tres estrellas. No guarda nada.
namespace Nave {
using Objetos::Marco;
using Objetos::Punto;
using Objetos::Tela;
using Objetos::color;

constexpr int NAVES = 3, TIROS = 3, CHISPAS = 44, ASTROS = 24;
constexpr int ESCALA = 56;                       // BITO más chico, para dejar cielo
constexpr float MANO_X = 168.f, MANO_Y = 171.f;  // de ahí sale el avión
constexpr uint32_t PASO_MS = 20;
constexpr float DT = 0.02f, ABURRE_S = 30.f;
constexpr int CIELO_Y = 150;                     // más abajo ya es BITO: no tira

// Para ajustar la dificultad: velocidad del avión, y de cada nave la velocidad
// en píxeles por segundo y cada cuánto cambia de idea.
constexpr float AVION_V = 220.f;
struct Nivel { float v, quiebre; };
constexpr Nivel NIVELES[NAVES] = {{91.f, 2.2f}, {136.f, 1.75f}, {188.f, 1.43f}};

enum Fase : uint8_t { NADA, VUELA, PEGADA, RAYO, ESTRELLAS };
enum Suceso : uint8_t { TIRO = 1, PEGO = 2, LUZ = 4, ENOJO = 8, ESTRELLA = 16, PREMIO = 32, FIN = 64 };
struct Chispa { float x, y, vx, vy, vida, cae; uint32_t tinta; float r; };

inline float entre(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
inline float suaviza(float u) { u = entre(u, 0.f, 1.f); return u * u * (3.f - 2.f * u); }

// El avión choca si la punta, el medio o la cola tocan el plato o la cúpula.
inline bool choca(float px, float py, float c, float s, float x, float y, float giro) {
  const float gc = cosf(giro), gs = sinf(giro);
  for (int k = 0; k < 3; ++k) {
    const float d = 14.f - 9.f * float(k), qx = px + c * d - x, qy = py + s * d - y;
    if (qx > 34.f || qx < -34.f || qy > 34.f || qy < -34.f) continue;
    const float u = qx * gc + qy * gs, v = qy * gc - qx * gs;
    if (u * u / 784.f + (v - 3.f) * (v - 3.f) / 121.f < 1.f ||
        u * u / 225.f + (v + 8.f) * (v + 8.f) / 225.f < 1.f) return true;
  }
  return false;
}

struct Estado {
  Fase fase = NADA;
  uint8_t nave = 0, quedan = 0, pegadas = 0, encendidas = 0;
  bool vuela = false, listo = false;
  float x = 0, y = 0, giro = 0, vx = 0, dir = 1, ritmo = 1, alto = 50, cambia = 0;
  float ox = 0, oy = 0;            // dónde estaba al terminar
  float d = 0, rc = 0, rs = -1;    // vuelo del avión: recorrido y rumbo
  float t = 0, total = 0, ocio = 0, enojo = 0, brazo = 0;
  uint32_t marca = 0, semilla = 1;
  Chispa chispas[CHISPAS];
  uint8_t proxima = 0;

  bool activa() const { return fase != NADA; }
  void cerrar() { fase = NADA; }
  float azar(float a, float b) {
    semilla = semilla * 1664525u + 1013904223u;
    return a + (b - a) * float(semilla >> 16) / 65536.f;
  }

  void empezar(uint32_t ahora, uint32_t azarInicial) {
    semilla = azarInicial | 1u;
    marca = ahora;
    nave = pegadas = 0;
    total = enojo = brazo = 0.f;
    for (Chispa &c : chispas) c.vida = 0.f;
    llega();
  }
  void llega() {
    const float lado = nave & 1 ? 1.f : -1.f;
    fase = VUELA;
    x = 120.f + lado * 142.f;
    y = 46.f;
    dir = -lado;
    vx = dir * NIVELES[nave].v;
    ritmo = 1.f;
    alto = azar(34.f, 66.f);
    cambia = 2.2f;
    quedan = TIROS;
    vuela = false;
    t = ocio = 0.f;
  }

  // Un toque en el cielo. En las estrellas, otra partida.
  bool tocar(int px, int py, uint32_t ahora) {
    if (fase == ESTRELLAS) {
      if (!listo) return false;
      empezar(ahora, semilla);
      return true;
    }
    if (fase != VUELA || vuela || !quedan || total < 0.8f || enojo > 0.f || py >= CIELO_Y) return false;
    const float ax = float(px) - MANO_X, ay = fminf(float(py), 110.f) - MANO_Y, l = sqrtf(ax * ax + ay * ay);
    rc = ax / l;
    rs = ay / l;
    d = ocio = 0.f;
    vuela = true;
    --quedan;
    return true;
  }

  // Devuelve los sucesos desde la última vez.
  uint8_t actualizar(uint32_t ahora) {
    uint8_t s = 0;
    if (!activa()) return 0;
    if (ahora - marca > 400) marca = ahora - 400;
    while (activa() && ahora - marca >= PASO_MS) {
      marca += PASO_MS;
      s |= paso();
    }
    return s;
  }

  void saltar(float cx, float cy, int n, float v0, float v1, float cae, const uint32_t *tintas, int k) {
    for (int i = 0; i < n; ++i) {
      const int a = int(azar(0.f, 64.f));
      const float v = azar(v0, v1);
      echar({cx, cy, v * Objetos::coseno64(a), v * Objetos::seno64(a), azar(0.35f, 0.9f), cae, tintas[i % k], azar(1.4f, 3.2f)});
    }
  }
  void echar(const Chispa &c) {
    chispas[proxima] = c;
    proxima = uint8_t((proxima + 1) % CHISPAS);
  }

  uint8_t paso() {
    static const uint32_t FIESTA[] = {0xFFD34D, 0xFFFFFF, 0xFF8A5B, 0x7CE0C3}, ORO[] = {0xFFE58A},
                          PAPEL[] = {0xFF7A6B, 0x7CE0C3, 0xFFD34D, 0x8FB8FF, 0xF7A1D0};
    uint8_t s = 0;
    t += DT;
    total += DT;
    for (Chispa &c : chispas) {
      if (c.vida <= 0.f) continue;
      c.vida -= DT;
      c.x += c.vx * DT;
      c.y += c.vy * DT;
      c.vy += c.cae * DT;
    }
    if (enojo > 0.f) enojo -= DT / 2.2f;
    const float alza = fase == VUELA && quedan + vuela > 0 && enojo <= 0.f ? (vuela && d < 77.f ? 1.f : 0.55f) : 0.f;
    brazo += (alza - brazo) * 0.19f;

    if (fase == VUELA) {
      // Va y viene, cambia de altura y a veces pega la vuelta.
      const bool borde = (x < 34.f && dir < 0.f) || (x > 206.f && dir > 0.f);
      if (t >= cambia || borde) {
        if (borde || azar(0.f, 1.f) < 0.55f) dir = x < 34.f ? 1.f : x > 206.f ? -1.f : -dir;
        ritmo = azar(0.8f, 1.25f);
        alto = azar(28.f, 80.f);
        cambia = t + NIVELES[nave].quiebre * azar(0.6f, 1.5f);
      }
      vx += (dir * NIVELES[nave].v * ritmo - vx) * 0.165f;
      x += vx * DT;
      y += (alto - y) * 0.036f;
      giro = entre(vx * 0.0022f, -0.35f, 0.35f) + 0.05f * sinf(t * 9.f);
      ox = x;
      oy = y;
      if (vuela) {
        // De a dos píxeles y pico: no puede atravesarla entre cuadro y cuadro.
        for (int k = 0; k < 2 && vuela; ++k) {
          d += AVION_V * DT / 2.f;
          if (!choca(MANO_X + rc * d, MANO_Y + rs * d, rc, rs, x, y, giro)) continue;
          vuela = false;
          fase = PEGADA;
          t = 0.f;
          ++pegadas;
          saltar(x, y, 30, 50.f, 190.f, 120.f, FIESTA, 4);
          s |= PEGO;
        }
        const float ax = MANO_X + rc * d, ay = MANO_Y + rs * d;
        if (vuela && (ay < -18.f || ax < -20.f || ax > 260.f)) {
          vuela = false;
          if (!quedan) {
            fase = RAYO;
            t = 0.f;
          }
        }
      } else if ((ocio += DT) > ABURRE_S) {
        fase = NADA;  // nadie juega: se va sin decir nada
        s |= FIN;
      }
    } else if (fase == PEGADA) {
      giro = sinf(t * 9.f) * 0.9f;
      if (t > 0.35f) {
        x = entre(x + sinf(t * 8.f) * 3.5f, 20.f, 220.f);
        y -= 1.65f * suaviza((t - 0.5f) / 0.6f);
      }
      if (t > 2.1f) sigue();
    } else if (fase == RAYO) {
      const float antes = t - DT;
      if (t < 0.8f) {
        const float u = suaviza(t / 0.7f);
        x = ox + (120.f - ox) * u;
        y = oy + (34.f - oy) * u;
        giro = 0.2f * sinf(t * 6.f);
      } else if (t < 3.9f) {
        x = 120.f + 3.f * sinf(t * 5.f);
        y = 34.f + 2.f * sinf(t * 7.f);
        giro = 0.08f * sinf(t * 12.f);
      } else {
        if (x < 320.f) x += 15.f * (t - 3.8f);
        y -= 1.25f;
        giro = 0.3f;
      }
      if (antes < 0.8f && t >= 0.8f) s |= LUZ;
      if (antes < 3.55f && t >= 3.55f) {
        enojo = 1.f;
        s |= ENOJO;
      }
      if (t > 5.9f) sigue();
    } else if (fase == ESTRELLAS) {
      const int n = estrellas();
      if (encendidas < n && t >= 0.6f + 0.6f * float(encendidas)) {
        float ex, ey;
        lugar(encendidas, ex, ey);
        saltar(ex, ey, 12, 60.f, 150.f, 60.f, ORO, 1);
        ++encendidas;
        s |= ESTRELLA;
      }
      const float fin = 0.7f + 0.6f * float(n);
      if (!listo && t >= fin) {
        listo = true;
        s |= PREMIO;
      }
      if (n == 3 && t > fin && azar(0.f, 1.f) < 0.34f)
        echar({azar(0.f, 240.f), -4.f, azar(-20.f, 20.f), azar(50.f, 110.f), 2.6f, 15.f, PAPEL[int(azar(0.f, 4.99f))], azar(1.8f, 3.2f)});
      if (t > fin + 6.f) {
        fase = NADA;
        s |= FIN;
      }
    }
    return s;
  }
  // Siempre al menos una, por haber jugado.
  int estrellas() const { return pegadas > 1 ? pegadas : 1; }
  void sigue() {
    if (++nave < NAVES) return llega();
    fase = ESTRELLAS;
    t = 0.f;
    encendidas = 0;
    listo = false;
    vuela = false;
  }
  static void lugar(int i, float &ex, float &ey) {
    ex = 120.f + float(i - 1) * 66.f;
    ey = i == 1 ? 74.f : 84.f;
  }
  // Cuánto lo levanta la luz, en píxeles, y cuánto brilla.
  float levanta() const {
    if (fase != RAYO) return 0.f;
    const float cae = t < 3.3f ? 1.f : fmaxf(0.f, 1.f - (t - 3.3f) * (t - 3.3f) * 14.f);
    return 34.f * suaviza((t - 1.1f) / 0.8f) * cae;
  }
  float luz() const { return fase == RAYO ? entre((t - 0.8f) * 4.f, 0.f, 1.f) * entre((3.5f - t) * 4.f, 0.f, 1.f) : 0.f; }
};

// ---- Dibujo ----

// Un punto redondo con borde suave, barato: son muchos por cuadro.
inline void punto(Tela &g, float x, float y, float r, uint16_t tinta, float opaco) {
  if (opaco <= 0.02f) return;
  const int x0 = int(x - r - 1.f), x1 = int(x + r + 1.f), y0 = int(y - r - 1.f), y1 = int(y + r + 1.f);
  const int a = int(opaco * 64.f);
  for (int j = y0; j <= y1; ++j) {
    if (j < g.origenY || j >= g.origenY + g.alto) continue;
    for (int i = x0; i <= x1; ++i) {
      if (i < 0 || i >= g.ancho) continue;
      const float dx = float(i) - x, dy = float(j) - y, falta = (r + 0.5f) * (r + 0.5f) - dx * dx - dy * dy;
      if (falta <= 0.f) continue;
      uint16_t &p = g.pixeles[(j - g.origenY) * g.ancho + i];
      p = Objetos::mezcla(p, tinta, falta < r ? int(float(a) * falta / r) : a);
    }
  }
}

// Cielo de noche detrás de BITO: solo pinta donde quedó el color de fondo.
inline void cielo(Tela &g, uint16_t fondo, float velo, float total) {
  static uint8_t loma[2][240];
  static bool listas = false;
  if (!listas) {
    for (int x = 0; x < 240; ++x) {
      const float a = (float(x) - 60.f) / 150.f, b = (float(x) - 205.f) / 120.f;
      loma[0][x] = uint8_t(262.f - 46.f * sqrtf(fmaxf(0.f, 1.f - a * a)) < 240.f ? 262.f - 46.f * sqrtf(fmaxf(0.f, 1.f - a * a)) : 240.f);
      loma[1][x] = uint8_t(266.f - 48.f * sqrtf(fmaxf(0.f, 1.f - b * b)) < 240.f ? 266.f - 48.f * sqrtf(fmaxf(0.f, 1.f - b * b)) : 240.f);
    }
    listas = true;
  }
  const int alfa = int(entre(velo, 0.f, 1.f) * 64.f);
  const uint16_t cerca = Objetos::mezcla(fondo, color(0x1B3C48), alfa), lejos = Objetos::mezcla(fondo, color(0x17333F), alfa);
  for (int f = 0; f < g.alto; ++f) {
    const int y = f + g.origenY, u = y < 215 ? y : 215;
    const uint32_t c = uint32_t(14 + u * 30 / 215) << 16 | uint32_t(20 + u * 38 / 215) << 8 | uint32_t(52 + u * 52 / 215);
    const uint16_t tinta = Objetos::mezcla(fondo, color(c), alfa);
    uint16_t *p = g.pixeles + f * g.ancho;
    for (int x = 0; x < g.ancho; ++x)
      if (p[x] == fondo) p[x] = y >= loma[1][x] ? cerca : y >= loma[0][x] ? lejos : tinta;
    // Las estrellas titilan de a poco, y no tapan a nadie.
    for (int i = 0; i < ASTROS; ++i) {
      const int ey = (i * 61 + 17) % 158 + 4, ex = (i * 97 + 31) % 232 + 4;
      if (y != ey || p[ex] != tinta) continue;
      const int brillo = 26 + int(18.f * Objetos::seno64(int(total * 14.f) + i * 11));
      p[ex] = Objetos::mezcla(tinta, color(0xFFF6D8), (i % 3 ? brillo : brillo + 18) * alfa / 64);
    }
  }
}

inline void astro(Tela &g, float x, float y, float r, float giro, uint32_t tinta, float opaco = 1.f) {
  static const Punto P[] = {{0, -1}, {.294f, -.405f}, {.951f, -.309f}, {.476f, .155f}, {.588f, .809f},
                            {0, .5f}, {-.588f, .809f}, {-.476f, .155f}, {-.951f, -.309f}, {-.294f, -.405f}};
  Objetos::forma(g, Marco(x, y, giro, r, r), P, 10, color(tinta), opaco);
}

inline void ovni(Tela &g, const Estado &e) {
  const Marco m(e.x, e.y, e.giro);
  auto o = [&](float x, float y, float rx, float ry, uint32_t c) { Objetos::elipse(g, m, x, y, rx, ry, color(c)); };
  o(0, -8, 15, 15, 0x3E6D86), o(0, -8, 13, 13, 0xBFEFF5), o(0, -6, 7.5f, 8.5f, 0x6DBB4A), o(0, -7, 6.5f, 7.5f, 0x9BE36C);
  for (int l = -1; l <= 1; l += 2) {
    const float ojo = 3.f * float(l);
    if (e.fase == PEGADA) {
      Objetos::linea(g, m.llevar(ojo - 1.8f, -9.8f), m.llevar(ojo + 1.8f, -6.2f), 1.3f, color(0x173322));
      Objetos::linea(g, m.llevar(ojo + 1.8f, -9.8f), m.llevar(ojo - 1.8f, -6.2f), 1.3f, color(0x173322));
    } else o(ojo, -8, 1.8f, 2.6f, 0x173322);
  }
  if (e.fase == RAYO && e.t > 3.f) o(0, -3.5f, 2.6f, 1.6f, 0x8A2F3B);
  o(0, 4, 31, 9.5f, 0x4A3F78), o(0, 3, 29, 7.6f, 0xB49BEF), o(0, 1, 24, 4, 0xD9CCFF);
  static const uint32_t L[] = {0xFFD34D, 0xFF7A6B, 0x7CE0C3};
  for (int i = -2; i <= 2; ++i)
    o(10.5f * float(i), 5.5f - 0.9f * float(i < 0 ? -i : i), 2.5f, 2.1f, L[(i + 2 + int(e.total * 6.f)) % 3]);
}

inline void papel(Tela &g, float x, float y, float giro, float talla) {
  static const Punto borde[] = {{23, 0}, {-19, -16}, {-13, 0}, {-19, 16}}, ala[] = {{21, -.4f}, {-17, -14}, {-12, -.4f}},
                     otra[] = {{21, .4f}, {-12, .4f}, {-17, 14}}, quilla[] = {{20, .4f}, {-12, .4f}, {-9, 8.5f}};
  const Marco m(x, y, giro, talla, talla);
  Objetos::forma(g, m, borde, 4, color(0x35617A));
  Objetos::forma(g, m, ala, 3, color(0xFFF8DF));
  Objetos::forma(g, m, otra, 3, color(0x9EDBEB));
  Objetos::forma(g, m, quilla, 3, color(0x5C9BBA));
}

// Va sobre BITO ya dibujado. manoX y manoY son las de la pose visible.
inline void dibujar(Tela &g, const Estado &e, float manoX, float manoY) {
  if (e.fase == ESTRELLAS) {
    const float aparece = entre((e.t - 0.1f) * 3.f, 0.f, 1.f);
    for (int i = 0; i < 3; ++i) {
      float x, y;
      Estado::lugar(i, x, y);
      const float r = i == 1 ? 33.f : 29.f, giro = 0.2f * float(i - 1);
      const float u = (e.t - 0.6f - 0.6f * float(i)) / 0.32f;
      if (i >= e.encendidas || u < 1.f) {
        astro(g, x, y, r + 3.5f, giro, 0x33405F, 0.9f * aparece);
        astro(g, x, y, r - 0.5f, giro, 0x4A5880, 0.9f * aparece);
      }
      if (i >= e.encendidas) continue;
      const float s = u < 1.f ? u * (1.f + 0.9f * sinf(u * 3.1416f)) : 1.f + 0.03f * sinf(e.t * 5.f + float(i));
      astro(g, x, y, (r + 3.5f) * s, giro, 0xC77A12);
      astro(g, x, y, (r - 0.5f) * s, giro, 0xFFC93C);
      astro(g, x - 1.5f, y - 2.f, r * 0.62f * s, giro, 0xFFE58A);
    }
  } else {
    const float luz = e.luz();
    if (luz > 0.f) {
      const Punto ancha[] = {{e.x - 13, e.y + 8}, {e.x + 13, e.y + 8}, {e.x + 52, 216}, {e.x - 52, 216}};
      const Punto fina[] = {{e.x - 7, e.y + 8}, {e.x + 7, e.y + 8}, {e.x + 30, 216}, {e.x - 30, 216}};
      Objetos::rellenar(g, ancha, 4, color(0xC9FF8A), 0.26f * luz);
      Objetos::rellenar(g, fina, 4, color(0xF2FFD0), 0.25f * luz);
    }
    // Los que le quedan, en el rincón. El de la mano también cuenta.
    for (int i = 0; i < e.quedan; ++i) papel(g, 220.f, 230.f - 19.f * float(i), -0.5f, 0.46f);
    if (e.fase == VUELA && !e.vuela && e.quedan && e.enojo <= 0.f) papel(g, manoX + 3.f, manoY - 7.f, -0.9f, 0.62f);
    ovni(g, e);
    if (e.vuela) {
      for (int k = 1; k < 8; ++k) {
        const float atras = e.d - 8.f - 9.f * float(k);
        if (atras > 0.f) punto(g, MANO_X + e.rc * atras, MANO_Y + e.rs * atras, 1.5f, color(0xCFEFF5), 0.8f - 0.1f * float(k));
      }
      papel(g, MANO_X + e.rc * e.d, MANO_Y + e.rs * e.d, atan2f(e.rs, e.rc), 0.62f);
    }
    if (e.fase == PEGADA) {
      const float u = e.t / 0.34f;
      if (u < 1.f) {
        Objetos::elipse(g, Marco(e.x, e.y), 0, 0, 16.f + 58.f * u, 16.f + 58.f * u, color(0xFFF7C9), 0.85f * (1.f - u));
        astro(g, e.x, e.y, 58.f - 15.f * u, e.t * 3.f, 0xFFE27A, 1.f - u);
      }
      for (int k = 0; k < 3; ++k) {
        const int a = int(e.t * 71.f) + k * 21;
        astro(g, e.x + 21.f * Objetos::coseno64(a), e.y - 22.f + 6.f * Objetos::seno64(a), 4.2f, 0.1f * float(a), 0xFFD34D);
      }
    }
  }
  for (const Chispa &c : e.chispas)
    if (c.vida > 0.f) punto(g, c.x, c.y, c.r, color(c.tinta), entre(c.vida * 3.f, 0.f, 1.f));
}
}  // namespace Nave
