#pragma once

#include <stdint.h>
#include "bito_config.h"
#include "bito_objetos.h"

// Escena de la tormenta. Las nubes llegan de a una, se ponen grises, asustan a
// BITO y llueve por lo menos diez minutos. Tres toques en cualquier lugar la
// disipan en tres etapas. Si nadie toca, se va sola en las mismas tres.
namespace Tormenta {
enum Fase : uint8_t { NADA, LLEGAN, GRIS, SUSTO, RAYOS, LLUVIA, ALIVIO, SOL, ENOJO };
enum Suceso : uint8_t { NINGUNO, TRUENO, SALE_SOL, SE_FUE, TERMINA };

constexpr int NUBES = 5, GOLPES = 3, GOTAS = 46;
constexpr uint32_t ENTRE_NUBES_MS = 5000, CRUZA_MS = 4300;
constexpr uint32_t GRIS_MS = 7000, SUSTO_MS = 10000, RAYOS_MS = 8000;
constexpr uint32_t DURA_MS = BITO_FAST_TEST ? 40000 : BITO_TORMENTA_MS;
constexpr uint32_t ETAPA_SOLA_MS = 7000, SE_VA_MS = 1900;
constexpr uint32_t SOL_MS = 12000, ENOJO_MS = BITO_FAST_TEST ? 8000 : 60000;
constexpr uint32_t REBOTE_MS = 350;   // dos toques más juntos cuentan como uno
constexpr uint32_t ALIVIO_MS = 20000; // nubes sueltas sin tormenta: se van solas
constexpr uint32_t RAYO_MS = 320;

inline float suave(float t) { return t <= 0.f ? 0.f : t >= 1.f ? 1.f : t * t * (3.f - 2.f * t); }

struct Estado {
  Fase fase = NADA;
  uint32_t desde = 0, inicio = 0, llueveDesde = 0;
  uint32_t entra[NUBES] = {}, sale[NUBES] = {};
  bool vino[NUBES] = {}, seVa[NUBES] = {};
  uint8_t golpes = 0, necesarios = GOLPES;
  uint32_t ultimoGolpe = 0;
  bool ayudado = false, solo = false, agradecio = false, cortada = false;
  uint32_t rayo = 0, proximoRayo = 0, proximoTrueno = 0, ultimo = 0;
  uint8_t rayoNube = 0, truenos = 0;
  float gris = 0, lluvia = 0;
  uint32_t semilla = 1, proxima = 0;
  bool programada = false;

  bool activa() const { return fase != NADA; }
  // Mientras hay nubes, los toques son para la tormenta.
  bool tomaToques() const { return fase >= LLEGAN && fase <= SOL; }
  bool enojado() const { return fase == LLUVIA || fase == ENOJO; }

  uint32_t azar(uint32_t minimo, uint32_t maximo) {
    semilla = semilla * 1664525u + 1013904223u;
    return minimo + (semilla >> 8) % (maximo - minimo + 1);
  }
  void programar(uint32_t ahora, uint32_t minimo, uint32_t maximo) {
    fase = NADA;
    proxima = ahora + azar(minimo, maximo);
    programada = true;
  }
  bool vence(uint32_t ahora) const { return programada && !activa() && plazoCumplido(ahora, proxima); }

  void pasar(Fase f, uint32_t ahora) {
    fase = f;
    desde = ahora;
  }
  void empezar(uint32_t ahora) {
    const uint32_t s = semilla, p = proxima;
    *this = Estado{};
    semilla = s;
    proxima = p;
    programada = true;
    inicio = ultimo = ahora;
    pasar(LLEGAN, ahora);
    vino[0] = true;
    entra[0] = ahora;
  }

  int quedan() const {
    int n = 0;
    for (int i = 0; i < NUBES; ++i) n += vino[i] && !seVa[i];
    return n;
  }
  // Una etapa menos. La última se lleva todas las nubes que queden.
  void aflojar(uint32_t ahora) {
    if (golpes >= necesarios) return;
    if (!golpes) {
      const int n = quedan();
      necesarios = uint8_t(n < GOLPES ? n : GOLPES);
    }
    const int restan = necesarios - golpes, n = quedan();
    int saca = (n + restan - 1) / restan;
    // Primero las de los costados. La del medio llueve hasta el final.
    static const uint8_t orden[NUBES] = {4, 1, 3, 0, 2};
    for (int i = 0; i < NUBES && saca > 0; ++i) {
      const int k = orden[i];
      if (!vino[k] || seVa[k]) continue;
      seVa[k] = true;
      sale[k] = ahora;
      --saca;
    }
    ++golpes;
    ultimoGolpe = ahora;
  }
  // Devuelve true si el toque contó.
  bool tocar(uint32_t ahora) {
    if (fase < LLEGAN || fase > ALIVIO || golpes >= necesarios) return false;
    if (golpes && ahora - ultimoGolpe < REBOTE_MS) return false;
    ayudado = true;
    aflojar(ahora);
    if (fase != LLUVIA) pasar(ALIVIO, ahora);
    return true;
  }
  void adelantar(uint32_t ahora) {  // ensayo por serie
    for (int i = 0; i < NUBES; ++i)
      if (!vino[i]) {
        vino[i] = true;
        entra[i] = ahora;
      }
    if (golpes) return;
    pasar(LLUVIA, ahora);
    llueveDesde = proximoRayo = ahora;
    proximoTrueno = ahora + 60000;
  }
  // Le toca el turno a otra cosa: se van todas las nubes juntas, sin final.
  void disolver(uint32_t ahora) {
    if (!activa() || cortada) return;
    cortada = true;
    if (fase >= SOL) return;
    for (int i = 0; i < NUBES; ++i)
      if (vino[i] && !seVa[i]) {
        seVa[i] = true;
        sale[i] = ahora;
      }
    golpes = necesarios;
    ultimoGolpe = ahora;
  }
  void despejar() { solo = true; }  // batería baja: que termine ya

  Suceso actualizar(uint32_t ahora) {
    if (!activa()) return NINGUNO;
    if (cortada && (fase >= SOL || ahora - ultimoGolpe >= SE_VA_MS)) {
      fase = NADA;
      return TERMINA;
    }
    const uint32_t dt = ahora - desde;
    float paso = float(ahora - ultimo) / 1000.f;
    if (paso > 0.2f) paso = 0.2f;
    ultimo = ahora;
    const float parte = golpes ? float(necesarios - golpes) / float(necesarios) : 1.f;
    float quiereGris = 0.f, quiereLluvia = 0.f;
    if (fase >= GRIS && fase <= LLUVIA) quiereGris = golpes ? 0.25f + 0.6f * parte : fase == GRIS ? 0.7f : 1.f;
    if (fase == LLUVIA) quiereLluvia = parte;
    gris += (quiereGris - gris) * (1.f - 1.f / (1.f + paso * (fase == GRIS ? 0.6f : 1.4f)));
    lluvia += (quiereLluvia - lluvia) * (1.f - 1.f / (1.f + paso * 1.6f));

    // Nadie ayudó y ya duró bastante, o falta batería: afloja sola.
    if (fase == LLUVIA && ahora - llueveDesde >= DURA_MS) solo = true;
    if (solo && fase >= LLEGAN && fase <= ALIVIO && golpes < necesarios &&
        (!golpes || ahora - ultimoGolpe >= ETAPA_SOLA_MS))
      aflojar(ahora);

    if (fase >= LLEGAN && fase <= ALIVIO && golpes >= necesarios && ahora - ultimoGolpe >= SE_VA_MS) {
      rayo = 0;
      pasar(ayudado ? SOL : ENOJO, ahora);
      return ayudado ? SALE_SOL : SE_FUE;
    }

    switch (fase) {
      case LLEGAN:
        if (golpes) return NINGUNO;
        for (int i = 1; i < NUBES; ++i)
          if (!vino[i] && dt >= ENTRE_NUBES_MS * uint32_t(i)) {
            vino[i] = true;
            entra[i] = ahora;
          }
        if (dt >= ENTRE_NUBES_MS * NUBES) pasar(GRIS, ahora);
        return NINGUNO;
      case GRIS:
        if (dt >= GRIS_MS) {
          pasar(SUSTO, ahora);
          return TRUENO;
        }
        return NINGUNO;
      case SUSTO:
        if (dt >= SUSTO_MS) {
          pasar(RAYOS, ahora);
          proximoRayo = ahora;
        }
        return NINGUNO;
      case RAYOS:
      case LLUVIA:
        if (fase == RAYOS && dt >= RAYOS_MS) {
          pasar(LLUVIA, ahora);
          llueveDesde = ahora;
          proximoTrueno = ahora + 60000;
        }
        // Con la primera ayuda ya no hay más rayos.
        if (!golpes && plazoCumplido(ahora, proximoRayo)) {
          rayo = ahora ? ahora : 1;
          rayoNube = uint8_t((rayoNube + azar(1, NUBES - 1)) % NUBES);
          proximoRayo = ahora + (fase == RAYOS ? azar(1500, 2300) : azar(7000, 14000));
          if (fase == RAYOS && !(truenos++ & 1)) return TRUENO;
          if (fase == LLUVIA && plazoCumplido(ahora, proximoTrueno)) {
            proximoTrueno = ahora + azar(80000, 130000);
            return TRUENO;
          }
        }
        return NINGUNO;
      case ALIVIO:
        // Quedaron nubes sueltas y nadie volvió a tocar.
        if (dt >= ALIVIO_MS) solo = true;
        return NINGUNO;
      case SOL:
      case ENOJO:
        if (dt >= (fase == SOL ? SOL_MS : ENOJO_MS)) {
          fase = NADA;
          return TERMINA;
        }
        return NINGUNO;
      default:
        return NINGUNO;
    }
  }

  // Tamaño de cada nube, 0 a 1: crece un poco al llegar y se deshace al irse.
  float entera(int i, uint32_t ahora) const {
    if (!vino[i]) return 0.f;
    return seVa[i] ? 1.f - suave(float(ahora - sale[i]) / float(SE_VA_MS)) : 1.f;
  }
  // Vuelta de BITO por la pantalla durante el susto, de -1 a 1.
  float corrida(uint32_t ahora) const {
    if (fase != SUSTO) return 0.f;
    const float t = float(ahora - desde);
    return sinf(t * 2.f * float(M_PI) / 2500.f) * suave((float(SUSTO_MS) - t) / 600.f);
  }
};

// ---- Dibujo ----
using Objetos::Tela;

inline uint32_t raiz(uint32_t v) {
  uint32_t r = 0, b = 1u << 30;
  while (b > v) b >>= 2;
  while (b) {
    if (v >= r + b) {
      v -= r + b;
      r = (r >> 1) + b;
    } else r >>= 1;
    b >>= 2;
  }
  return r;
}

// Disco con borde suavizado, todo en enteros. Radio y centro en dieciseisavos.
inline void disco(Tela &g, int cx, int cy, int r, uint16_t tinta) {
  if (r < 8) return;
  const int ro = r + 8, ri = r - 8;
  int y0 = (cy - ro) >> 4, y1 = (cy + ro) >> 4;
  if (y0 < g.origenY) y0 = g.origenY;
  if (y1 >= g.origenY + g.alto) y1 = g.origenY + g.alto - 1;
  for (int y = y0; y <= y1; ++y) {
    const int dy = (y << 4) + 8 - cy, fuera = ro * ro - dy * dy, dentro = ri * ri - dy * dy;
    if (fuera <= 0) continue;
    const int wo = int(raiz(uint32_t(fuera))), wi = dentro > 0 ? int(raiz(uint32_t(dentro))) : -1;
    uint16_t *linea = g.pixeles + (y - g.origenY) * g.ancho;
    const int a = (cx - wo) >> 4, b = (cx + wo) >> 4;
    int la = wi < 0 ? b + 1 : (cx - wi + 7) >> 4, lb = wi < 0 ? b : (cx + wi - 8) >> 4;
    auto borde = [&](int x) {
      if (x < 0 || x >= g.ancho) return;
      const int dx = (x << 4) + 8 - cx, falta = fuera - dx * dx;
      if (falta > 0) linea[x] = Objetos::mezcla(linea[x], tinta, falta * 2 / r);
    };
    if (la > lb) {
      for (int x = a; x <= b; ++x) borde(x);
      continue;
    }
    for (int x = a; x < la; ++x) borde(x);
    for (int x = lb + 1; x <= b; ++x) borde(x);
    if (la < 0) la = 0;
    if (lb >= g.ancho) lb = g.ancho - 1;
    for (int x = la; x <= lb; ++x) linea[x] = tinta;
  }
}

struct Bola { int8_t x, y, r; };
struct Nube { int16_t x, y; Bola b[6]; };
// De derecha a izquierda, en el orden en que llegan. Cada una con otra silueta.
constexpr Nube FORMAS[NUBES] = {
  {202, 28, {{-26, 9, 15}, {-6, -4, 22}, {18, -1, 18}, {34, 10, 13}, {6, 12, 15}, {0, 0, 0}}},
  {150, 25, {{-30, 10, 13}, {-14, 0, 17}, {6, -8, 19}, {24, 4, 16}, {0, 12, 15}, {36, 12, 10}}},
  {104, 31, {{-28, 8, 16}, {-4, 2, 20}, {20, -3, 18}, {34, 9, 12}, {8, 12, 13}, {0, 0, 0}}},
  {58, 24, {{-32, 11, 11}, {-18, 0, 18}, {4, 4, 17}, {22, -4, 17}, {34, 10, 12}, {4, 14, 12}}},
  {20, 30, {{-22, 4, 18}, {2, -6, 20}, {22, 6, 16}, {-2, 12, 15}, {0, 0, 0}, {0, 0, 0}}},
};

inline uint16_t tono(uint32_t claro, uint32_t oscuro, float t) {
  const int a = int(t * 64.f + 0.5f);
  int c[3];
  for (int i = 0; i < 3; ++i) {
    const int s = 16 - 8 * i, p = int(claro >> s & 255), q = int(oscuro >> s & 255);
    c[i] = p + (q - p) * a / 64;
  }
  // Redondear al color de 16 bits: truncar tiñe los grises de verde o violeta.
  return uint16_t((c[0] * 31 + 127) / 255 << 11 | (c[1] * 31 + 127) / 255 * 2 << 5 | (c[2] * 31 + 127) / 255);
}

inline float lugarNube(const Estado &e, int i, uint32_t ahora) {
  const float t = float(ahora - e.entra[i]) / float(CRUZA_MS), u = t >= 1.f ? 0.f : 1.f - t;
  const float viaje = float(290 - FORMAS[i].x) * u * u * (1.f + 0.6f * t * u);
  // Quietas arriba, respiran. Con el susto tiemblan apenas.
  float x = float(FORMAS[i].x) + viaje + 1.6f * Objetos::seno64(int(ahora / 90 + i * 13));
  if (e.fase == SUSTO || e.fase == RAYOS) x += (ahora / 80 + uint32_t(i)) & 1 ? 0.8f : -0.8f;
  return x;
}

inline void dibujarNube(Tela &g, const Estado &e, int i, uint32_t ahora) {
  const float k = e.entera(i, ahora);
  if (k <= 0.02f) return;
  const Nube &n = FORMAS[i];
  const int cx = int(lugarNube(e, i, ahora) * 16.f), cy = int((float(n.y) - 10.f * (1.f - k)) * 16.f);
  const float brilla = e.rayo && e.rayoNube == i && ahora - e.rayo < RAYO_MS ? 0.25f : 0.f;
  const float gr = e.gris > brilla ? e.gris - brilla : 0.f;
  const float vario = 0.06f * float(i % 3);
  const uint16_t luz = tono(0xF2F7FA, 0x75848F, gr + vario * gr), panza = tono(0xBFD0DC, 0x4A5863, gr);
  const int abre = int(256.f * (1.f + 0.35f * (1.f - k))), radio = int(256.f * k);
  for (int capa = 0; capa < 2; ++capa)
    for (const Bola &b : n.b) {
      if (!b.r) continue;
      const int r = b.r * radio / 16 - (capa ? 24 : 0);
      disco(g, cx + b.x * abre / 16, cy + b.y * abre / 16 + (capa ? -30 : 24), r, capa ? luz : panza);
    }
}

// Copia de las nubes para los diez minutos de lluvia. Usa la memoria de la
// planta, que nunca coincide con la tormenta. Renueva un tercio por cuadro.
struct Copia {
  static constexpr int ANCHO = 240, ALTO = 51, TIRA = 17;
  uint16_t *pixeles = nullptr;
  int listas = 0;
  uint32_t reloj = 0;

  void renovar(const Estado &e, uint32_t ahora, uint16_t fondo) {
    if (!pixeles || e.fase != LLUVIA || (e.golpes && ahora - e.ultimoGolpe <= SE_VA_MS)) {
      listas = 0;
      return;
    }
    const int k = listas % 3;
    if (!k) reloj = ahora;
    uint16_t *inicio = pixeles + k * TIRA * ANCHO;
    for (int i = 0; i < TIRA * ANCHO; ++i) inicio[i] = fondo;
    Tela tira{inicio, ANCHO, TIRA, k * TIRA};
    for (int i = 0; i < NUBES; ++i) dibujarNube(tira, e, i, reloj);
    listas = listas == 5 ? 3 : listas + 1;
  }
  bool sirve() const { return listas >= 3; }

  void mostrar(Tela &g, const Estado &e, uint32_t ahora, uint16_t fondo) const {
    for (int y = g.origenY; y < g.origenY + g.alto && y < ALTO; ++y) {
      const uint16_t *origen = pixeles + y * ANCHO;
      uint16_t *destino = g.pixeles + (y - g.origenY) * g.ancho;
      for (int x = 0; x < ANCHO; ++x)
        if (origen[x] != fondo) destino[x] = origen[x];
    }
    // La panza que asoma debajo de la copia se dibuja directo.
    const int desde = g.origenY > ALTO ? g.origenY : ALTO, hasta = g.origenY + g.alto;
    if (desde >= hasta) return;
    Tela resto{g.pixeles + (desde - g.origenY) * g.ancho, g.ancho, hasta - desde, desde};
    for (int i = 0; i < NUBES; ++i) dibujarNube(resto, e, i, ahora);
  }
};

// Columna cubierta por una nube que sigue en su lugar.
inline bool cubierta(const Estado &e, int x) {
  for (int i = 0; i < NUBES; ++i)
    if (e.vino[i] && !e.seVa[i] && x > FORMAS[i].x - 34 && x < FORMAS[i].x + 34) return true;
  return false;
}

// Trazo inclinado de 11 filas y dos píxeles largos. x en dieciseisavos.
inline void gota(Tela &g, int x, int y, uint16_t tinta, int alfa) {
  for (int i = 0; i < 11; ++i, x -= 3) {
    const int fila = y + i - g.origenY;
    if (fila < 0 || fila >= g.alto) continue;
    uint16_t *linea = g.pixeles + fila * g.ancho;
    const int a = x - 18, b = x + 18;
    for (int p = a >> 4; p <= b >> 4; ++p) {
      if (p < 0 || p >= g.ancho) continue;
      const int izq = p * 16 > a ? p * 16 : a, der = p * 16 + 16 < b ? p * 16 + 16 : b;
      if (der > izq) linea[p] = Objetos::mezcla(linea[p], tinta, (der - izq) * alfa / 16);
    }
  }
}

inline void dibujarRayo(Tela &g, const Estado &e, uint32_t ahora) {
  if (!e.rayo || ahora - e.rayo >= RAYO_MS || e.seVa[e.rayoNube]) return;
  const float t = float(ahora - e.rayo) / float(RAYO_MS);
  const float x = float(FORMAS[e.rayoNube].x) + (e.rayoNube & 1 ? 8.f : -6.f), y = 50.f;
  const Objetos::Punto z[] = {{x + 4, y}, {x - 7, y + 17}, {x, y + 17}, {x - 5, y + 34},
                              {x + 10, y + 12}, {x + 3, y + 12}, {x + 11, y}};
  Objetos::rellenar(g, z, 7, Objetos::color(0xFFD95A), 1.f - suave((t - 0.55f) / 0.45f));
}

// Todo lo que va detrás de BITO. "techo" es la altura de su cabeza.
inline void dibujarFondo(Tela &g, const Estado &e, uint32_t ahora, const Copia *copia = nullptr,
                         uint16_t fondo = 0) {
  if (!e.activa() || e.fase == ENOJO) return;
  if (e.fase == SOL) {
    const float t = float(ahora - e.desde);
    const float u = suave(t / 900.f) * (1.f - suave((t - float(SOL_MS) + 1500.f) / 1500.f));
    if (u <= 0.02f) return;
    // Arcoíris: franjas entre radios, sin recorrer el disco entero.
    static const uint32_t TINTAS[5] = {0xF2797B, 0xF6B45E, 0xF7E27A, 0x86D6A0, 0x7FB6EE};
    const int cx = 120, cy = 215, hasta = int(-125.f + 250.f * suave((t - 300.f) / 1500.f));
    for (int y = g.origenY; y < g.origenY + g.alto && y < cy; ++y) {
      uint16_t *linea = g.pixeles + (y - g.origenY) * g.ancho;
      const int dy = cy - y;
      for (int f = 0; f < 5; ++f) {
        const int ro = 168 - f * 6, ri = ro - 6;
        if (dy >= ro) break;
        const int xo = int(raiz(uint32_t(ro * ro - dy * dy))), xi = dy < ri ? int(raiz(uint32_t(ri * ri - dy * dy))) : 0;
        const uint16_t c = Objetos::color(TINTAS[f]);
        const int alfa = int(46.f * u);
        for (int d = xi; d < xo; ++d) {
          if (d <= hasta && cx + d < g.ancho) linea[cx + d] = Objetos::mezcla(linea[cx + d], c, alfa);
          if (-d <= hasta && d && cx - d >= 0) linea[cx - d] = Objetos::mezcla(linea[cx - d], c, alfa);
        }
      }
    }
    const float sx = 206.f, sy = 34.f - 30.f * (1.f - u);
    const uint16_t oro = Objetos::color(0xFFD561);
    for (int i = 0; i < 8; ++i) {
      const int a = i * 8 + int(ahora / 220);
      const float c = Objetos::coseno64(a), s = Objetos::seno64(a);
      Objetos::linea(g, {sx + 21.f * c, sy + 21.f * s}, {sx + 27.f * c, sy + 27.f * s}, 3.f, oro, u);
    }
    disco(g, int(sx * 16), int(sy * 16), 16 * 16, oro);
    return;
  }
  if (e.lluvia > 0.02f) {
    const uint16_t agua = Objetos::color(0x7FC0EA);
    const int alfa = int(64.f * (e.lluvia > 0.5f ? 0.85f : 0.3f + e.lluvia));
    const int cuantas = int(float(GOTAS) * (0.25f + 0.75f * e.lluvia));
    for (int i = 0; i < cuantas; ++i) {
      const uint32_t ciclo = 720 + uint32_t(i * 37 % 200), t = ahora + uint32_t(i * 331);
      const uint32_t vuelta = t / ciclo;
      const int x = int((uint32_t(i) * 71u + vuelta * 97u) % 240u);
      if (!cubierta(e, x)) continue;
      const int y = 46 + int(176u * (t % ciclo) / ciclo);
      gota(g, x * 16 + 24, y, agua, alfa);
    }
  }
  dibujarRayo(g, e, ahora);
  if (copia && copia->sirve()) return copia->mostrar(g, e, ahora, fondo);
  for (int i = 0; i < NUBES; ++i) dibujarNube(g, e, i, ahora);
}

// Salpicaduras delante de BITO: sobre la cabeza y en el piso.
inline void dibujarFrente(Tela &g, const Estado &e, uint32_t ahora, float cx, float techo, float ancho) {
  if (e.lluvia < 0.08f) return;
  const uint16_t agua = Objetos::color(0xA9DAF5);
  for (int i = 0; i < 7; ++i) {
    const uint32_t ciclo = 460 + uint32_t(i * 53), t = ahora + uint32_t(i * 190), vuelta = t / ciclo;
    const float u = float(t % ciclo) / float(ciclo);
    const int azar = int((vuelta * 73u + uint32_t(i) * 41u) % 100u);
    if (u > 0.62f || float(i) >= 7.f * e.lluvia + 1.f) continue;
    float x, y;
    if (i < 4) {
      const float d = float(azar - 50) / 50.f * 0.72f;
      x = cx + d * ancho;
      y = techo + ancho * 0.42f * d * d;
    } else {
      x = float((azar * 239 + i * 61) % 240);
      y = 231.f;
    }
    if (!cubierta(e, int(x))) continue;
    const float abre = 3.f + 9.f * u, sube = 13.f * u * (1.f - u) * 2.f, op = 1.f - u / 0.62f;
    disco(g, int((x - abre) * 16), int((y - sube - 1.f) * 16), int(26.f * (0.5f + op * 0.5f)), agua);
    disco(g, int((x + abre) * 16), int((y - sube - 1.f) * 16), int(26.f * (0.5f + op * 0.5f)), agua);
  }
}
}  // namespace Tormenta
