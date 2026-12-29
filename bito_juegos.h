#pragma once

#include <math.h>
#include <stdint.h>
#include "bito_config.h"

// Juegos autónomos. Independiente de Arduino para ensayar poses y cancelaciones.
// Todas las posiciones son píxeles de pantalla. El dibujo está en bito_objetos.h.
namespace Juegos {
enum Tipo : uint8_t { NINGUNO, MARIPOSA, PELOTA, BURBUJAS, AVION, TIPOS = 4 };
enum Fase : uint8_t { ESPERA, ENTRADA, ACCION, SALIDA };
constexpr int BURBUJAS_MAX = 7, ESTELA = 9;
constexpr float PELOTA_R = 18.f, PELOTA_SUELO = 212.f;

struct Objeto {
  bool visible = false;
  float x = 0, y = 0, r = 0;
  float giro = 0;           // radianes
  float sx = 1, sy = 1;     // apertura de las alas o aplastamiento
  float rompe = 0;          // 0 entera, 1 burbuja ya deshecha
};

struct Pose {
  bool activo = false;
  bool bocaRedonda = false;
  bool detras = false;      // el objeto pasa por detrás de BITO
  float peso = 0;           // mezcla con la pose propia, 0 a 1
  float opaco = 1;          // se desvanece al cancelar
  float miradaX = 0, miradaY = 0;
  float brazo = 0, brazoDer = 0;
  float feliz = 0;
  float hojaCaida = 0;
  float altura = 0;         // de la pelota, para su sombra
  Objeto o[BURBUJAS_MAX];
  float estelaX[ESTELA], estelaY[ESTELA];
  uint8_t estela = 0;
};

inline float suave(float t) {
  if (t <= 0.f) return 0.f;
  if (t >= 1.f) return 1.f;
  return t * t * (3.f - 2.f * t);
}

inline float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }

// 1 entre a y b, con rampas de ancho r hacia afuera.
inline float tramo(float t, float a, float b, float r) {
  return suave((t - a + r) / r) * (1.f - suave((t - b) / r));
}

// Punto de una ruta con velocidad continua. "quieto" se detiene en la clave.
struct Clave { float t, x, y; bool quieto; };

inline void recorrer(const Clave *c, int n, float t, float &x, float &y) {
  if (t <= c[0].t) { x = c[0].x; y = c[0].y; return; }
  if (t >= c[n - 1].t) { x = c[n - 1].x; y = c[n - 1].y; return; }
  int i = 0;
  while (t > c[i + 1].t) ++i;
  const Clave &a = c[i], &b = c[i + 1];
  const float d = b.t - a.t, u = (t - a.t) / d;
  auto pendiente = [&](int k, float &px, float &py) {
    px = py = 0.f;
    if (c[k].quieto) return;
    const int p = k ? k - 1 : k, q = k + 1 < n ? k + 1 : k;
    px = (c[q].x - c[p].x) / (c[q].t - c[p].t) * d;
    py = (c[q].y - c[p].y) / (c[q].t - c[p].t) * d;
  };
  float ax, ay, bx, by;
  pendiente(i, ax, ay);
  pendiente(i + 1, bx, by);
  const float u2 = u * u, u3 = u2 * u;
  const float h0 = 2 * u3 - 3 * u2 + 1, h1 = u3 - 2 * u2 + u, h2 = 3 * u2 - 2 * u3, h3 = u3 - u2;
  x = h0 * a.x + h1 * ax + h2 * b.x + h3 * bx;
  y = h0 * a.y + h1 * ay + h2 * b.y + h3 * by;
}

// Cada coreografía dura "base" y repite el tramo que empieza en "desde". La pose
// al comienzo y al final de ese tramo es la misma, así la unión no se nota.
struct Guion { uint32_t base, desde, periodo; int rondas; };

inline Guion guionDe(Tipo tipo) {
  if (tipo == MARIPOSA) return {38000, 14000, 16000, BITO_JUEGO_MARIPOSA_RONDAS};
  if (tipo == PELOTA) return {20000, 2400, 14800, BITO_JUEGO_PELOTA_RONDAS};
  if (tipo == BURBUJAS) return {28000, 500, 27100, BITO_JUEGO_BURBUJAS_RONDAS};
  if (tipo == AVION) return {24000, 7400, 11400, BITO_JUEGO_AVION_RONDAS};
  return {0, 0, 1, 0};
}

inline uint32_t duracion(Tipo tipo) {
  const Guion g = guionDe(tipo);
  return g.base + g.periodo * uint32_t(g.rondas);
}

inline int rondaDe(const Guion &g, uint32_t dt) {
  if (dt < g.desde) return 0;
  const uint32_t r = (dt - g.desde) / g.periodo;
  return r < uint32_t(g.rondas) ? int(r) : g.rondas;
}

inline bool habilitado(Tipo tipo) {
  if (!BITO_JUEGOS) return false;
  if (tipo == MARIPOSA) return BITO_JUEGO_MARIPOSA;
  if (tipo == PELOTA) return BITO_JUEGO_PELOTA;
  if (tipo == BURBUJAS) return BITO_JUEGO_BURBUJAS;
  if (tipo == AVION) return BITO_JUEGO_AVION;
  return false;
}

inline bool aptoCalma(Tipo tipo) { return tipo == MARIPOSA || tipo == BURBUJAS; }

inline bool invitaPorToque(uint32_t sorteo) {
  if (!BITO_JUEGOS || !BITO_JUEGO_TOQUE_UNO_DE) return false;
  return (sorteo % BITO_JUEGO_TOQUE_UNO_DE) == 0;
}

struct Estado {
  Fase fase = ESPERA;
  Tipo tipo = NINGUNO;
  uint32_t desde = 0;
  uint32_t salidaDesde = 0;
  uint32_t proximo = 0;
  uint32_t semilla = 1;
  uint8_t bolsa[TIPOS] = {MARIPOSA, PELOTA, BURBUJAS, AVION};
  uint8_t indice = TIPOS;
  uint8_t ultimo = NINGUNO;
  bool cancelado = false;
  bool espejo = false;
  // Tamaño del cuerpo y puntas de las hojas en pantalla. Los actualiza el sketch.
  float escala = 1.f;
  float hojaIzqX = 93, hojaIzqY = 42, hojaDerX = 155, hojaDerY = 57;

  uint32_t azar(uint32_t minimo, uint32_t maximo) {
    semilla = semilla * 1664525u + 1013904223u;
    if (maximo <= minimo) return minimo;
    return minimo + semilla % (maximo - minimo + 1);
  }

  void barajar() {
    uint8_t n = 0;
    for (uint8_t t = MARIPOSA; t <= AVION; ++t)
      if (habilitado(Tipo(t))) bolsa[n++] = t;
    for (uint8_t i = n; i > 1; --i) {
      const uint8_t j = uint8_t(azar(0, i - 1));
      const uint8_t tmp = bolsa[i - 1];
      bolsa[i - 1] = bolsa[j];
      bolsa[j] = tmp;
    }
    if (n > 1 && bolsa[0] == ultimo) {
      const uint8_t tmp = bolsa[0];
      bolsa[0] = bolsa[1];
      bolsa[1] = tmp;
    }
    indice = 0;
    if (!n) indice = TIPOS;
  }

  Tipo siguiente(bool calma) {
    for (int intento = 0; intento < TIPOS * 2; ++intento) {
      if (indice >= TIPOS) barajar();
      if (indice >= TIPOS) return NINGUNO;
      const Tipo elegido = Tipo(bolsa[indice++]);
      if (!habilitado(elegido)) continue;
      if (calma && !aptoCalma(elegido)) continue;
      ultimo = elegido;
      return elegido;
    }
    return NINGUNO;
  }

  void programar(uint32_t ahora, uint32_t minimo, uint32_t maximo) {
    fase = ESPERA;
    tipo = NINGUNO;
    cancelado = false;
    proximo = ahora + azar(minimo, maximo);
  }

  bool activo() const { return fase != ESPERA; }

  bool empezar(uint32_t ahora, Tipo elegido) {
    if (elegido == NINGUNO || activo()) return false;
    tipo = elegido;
    fase = ENTRADA;
    desde = ahora;
    cancelado = false;
    espejo = (azar(0, 0xFFFF) >> 7) & 1;
    return true;
  }

  // Se puede repetir en cada vuelta: la salida empieza a contar una sola vez.
  void cancelar(uint32_t ahora, bool inmediata) {
    if (!activo()) return;
    if (inmediata) {
      cancelado = true;
      fase = ESPERA;
      tipo = NINGUNO;
      return;
    }
    if (cancelado) return;
    cancelado = true;
    fase = SALIDA;
    salidaDesde = ahora;
  }

  void actualizar(uint32_t ahora) {
    if (!activo()) return;
    const uint32_t dt = ahora - desde, total = duracion(tipo);
    if (dt >= total || (cancelado && ahora - salidaDesde >= BITO_JUEGO_SALIDA_MS)) {
      fase = ESPERA;
      tipo = NINGUNO;
      return;
    }
    if (cancelado) return;
    fase = dt < 2000 ? ENTRADA : dt + 2000 >= total ? SALIDA : ACCION;
  }

  Pose pose(uint32_t ahora) const {
    Pose p;
    if (!activo()) return p;
    p.activo = true;
    const float t = float(ahora - desde) / 1000.f;
    const float fin = float(duracion(tipo)) / 1000.f;
    p.peso = suave(t / 0.5f) * suave((fin - t) / 0.6f);
    if (cancelado) {
      p.opaco = 1.f - suave(float(ahora - salidaDesde) / float(BITO_JUEGO_SALIDA_MS));
      p.peso *= p.opaco;
    }
    const Guion g = guionDe(tipo);
    const int ronda = rondaDe(g, ahora - desde);
    const float e = float(ahora - desde - g.periodo * uint32_t(ronda)) / 1000.f;
    if (tipo == MARIPOSA) mariposa(p, e, t);
    else if (tipo == PELOTA) pelota(p, e, ronda);
    else if (tipo == BURBUJAS) burbujas(p, e, ronda);
    else if (tipo == AVION) avion(p, e);
    return p;
  }

  // Altura en pantalla de un punto del cuerpo dibujado a tamaño completo.
  float cuerpoY(float y) const { return BITO_SOMBRA_Y + (y - BITO_SOMBRA_Y) * escala; }

  void mirar(Pose &p, float x, float y) const {
    p.miradaX = clampf((x - BITO_CENTER_X) * 0.07f, -6.f, 6.f);
    p.miradaY = clampf((y - cuerpoY(136.f)) * 0.07f, -5.f, 5.f);
  }

  // Entra por un costado y se posa en la hojita opuesta. Cada ronda descansa,
  // da una vuelta alrededor de BITO y vuelve a la hoja. "reloj" mueve las alas.
  void mariposa(Pose &p, float t, float reloj) const {
    const float lado = espejo ? -1.f : 1.f;
    const float hx = espejo ? hojaDerX : hojaIzqX;
    const float hy = (espejo ? hojaDerY : hojaIzqY) - 7.f;
    const float alto = fmaxf(24.f, fminf(hojaIzqY, hojaDerY) - 24.f);
    const Clave c[] = {
      {0.f, 120.f + lado * 148.f, alto + 45.f, false},
      {2.6f, 120.f + lado * 84.f, alto + 24.f, false},
      {5.f, 120.f + lado * 97.f, cuerpoY(120.f), false},
      {7.4f, 120.f + lado * 68.f, alto + 8.f, false},
      {9.8f, 120.f - lado * 10.f, alto, false},
      {12.f, 120.f - lado * 88.f, alto + 28.f, false},
      {14.f, hx, hy, true},
      {20.f, hx, hy, true},
      {21.8f, 120.f - lado * 74.f, fmaxf(28.f, hy - 20.f), false},
      {23.6f, 120.f - lado * 96.f, cuerpoY(112.f), false},
      {25.4f, 120.f - lado * 66.f, alto + 6.f, false},
      {27.2f, 120.f + lado * 30.f, alto, false},
      {28.7f, 120.f + lado * 24.f, alto + 12.f, false},
      {30.f, hx, hy, true},
      {34.f, hx, hy, true},
      {36.f, 120.f - lado * 78.f, fmaxf(28.f, hy - 24.f), false},
      {38.f, 120.f - lado * 150.f, alto + 20.f, false}};
    constexpr int N = sizeof(c) / sizeof(c[0]);
    Objeto &m = p.o[0];
    float x0, y0;
    recorrer(c, N, t, m.x, m.y);
    recorrer(c, N, t - 0.12f, x0, y0);
    const float posada = fmaxf(tramo(t, 14.f, 20.f, 0.8f), tramo(t, 30.f, 34.f, 0.8f));
    m.visible = true;
    m.giro = clampf((m.x - x0) * 0.055f, -0.5f, 0.5f) * (1.f - posada);
    m.y += 3.f * sinf(reloj * 7.f) * (1.f - posada);
    const float vuelo = 0.62f + 0.36f * sinf(reloj * 21.f);
    const float calma = 0.62f + 0.34f * sinf(reloj * 2.6f);
    m.sx = vuelo + (calma - vuelo) * posada;
    p.hojaCaida = 0.09f * posada;
    p.feliz = fmaxf(tramo(t, 14.8f, 19.4f, 0.4f), tramo(t, 30.8f, 33.6f, 0.4f));
    mirar(p, m.x, m.y);
  }

  // Llega rodando. En cada ronda BITO la hace picar y la abraza. Al final la suelta.
  void pelota(Pose &p, float t, int ronda) const {
    static const float alturas[] = {34, 62, 92, 68, 96, 58, 92, 44, 20, 8};
    constexpr int ARCOS = 10;
    constexpr float RUEDA = 2.4f, ABRAZO = 12.6f, SUELTA = 17.2f, FIN = 20.f;
    const float lugar = fminf(217.f, 120.f + 80.f * escala + PELOTA_R + 1.f);
    const float cerca = lugar - 9.f;
    Objeto &o = p.o[0];
    o.visible = true;
    o.r = PELOTA_R;
    o.x = lugar;
    float h = 0.f, aplasta = 0.f, inicio = RUEDA;
    if (t < RUEDA) {
      const float u = 1.f - t / RUEDA;
      o.x = lugar + (264.f - lugar) * u * u;
      p.brazoDer = 0.8f * tramo(t, RUEDA - 0.04f, RUEDA + 0.1f, 0.3f);
    } else {
      for (int i = 0; i < ARCOS; ++i) {
        const float vuelo = 0.135f * sqrtf(alturas[i]);
        // La mano acompaña cada pique que gana altura.
        if (!i || alturas[i] > alturas[i - 1])
          p.brazoDer = fmaxf(p.brazoDer, 0.8f * tramo(t, inicio - 0.04f, inicio + 0.1f, 0.3f));
        if (t >= inicio && t < inicio + vuelo) {
          const float u = (t - inicio) / vuelo;
          h = 4.f * alturas[i] * u * (1.f - u);
          const float vecina = u < 0.5f ? (i ? alturas[i - 1] : -alturas[0]) : (i + 1 < ARCOS ? alturas[i + 1] : 0.f);
          aplasta = 0.2f * clampf(1.f - h / 9.f, 0.f, 1.f) * sqrtf(vecina < 0.f ? 0.f : fmaxf(alturas[i], vecina) / 96.f);
          o.x += 3.f * sinf(float(M_PI) * u) * (i & 1 ? 1.f : -1.f);
        }
        inicio += vuelo;
      }
      if (t >= inicio) {
        // Balanceo corto mientras la sostiene. Después acelera hasta salir.
        o.x += (cerca - lugar) * suave((t - inicio) / 0.8f) *
               (1.f - suave((t - SUELTA + 1.f) / 0.9f));
        o.x += 2.f * sinf((t - ABRAZO) * 2.4f) * tramo(t, ABRAZO + 0.8f, SUELTA - 0.8f, 0.8f);
        if (t > SUELTA) {
          const float u = clampf((t - SUELTA) / (FIN - 0.3f - SUELTA), 0.f, 1.f);
          o.x += (264.f - lugar) * u * u;
        }
      }
    }
    o.sy = 1.f - aplasta;
    o.sx = 1.f + aplasta * 0.6f;
    o.y = PELOTA_SUELO - h + PELOTA_R * (1.f - o.sy);
    o.giro = (o.x - 264.f) / PELOTA_R + 2.1f * (clampf(t - RUEDA, 0.f, inicio - RUEDA) + float(ronda) * (inicio - RUEDA));
    p.altura = h;
    p.brazoDer = fmaxf(p.brazoDer, 0.35f * tramo(t, ABRAZO, SUELTA - 0.8f, 0.5f));
    p.brazoDer = fmaxf(p.brazoDer, 0.8f * tramo(t, SUELTA - 0.04f, SUELTA + 0.1f, 0.3f));
    p.feliz = tramo(t, ABRAZO + 0.4f, SUELTA - 0.9f, 0.4f);
    mirar(p, o.x, o.y);
  }

  // Tres soplidos. Cada burbuja crece en la boca, sube y se deshace en gotitas.
  void burbujas(Pose &p, float t, int ronda) const {
    struct Soplo { float nace, vive, r, lado, techo; };
    static const Soplo s[BURBUJAS_MAX] = {
      {1.0f, 6.0f, 9, 1, 74}, {1.9f, 6.8f, 13, 1, 52}, {2.7f, 5.4f, 7, 1, 98},
      {9.6f, 6.6f, 12, -1, 58}, {10.5f, 5.8f, 8, -1, 88}, {11.3f, 7.0f, 15, -1, 78},
      {18.6f, 7.2f, 22, 1, 56}};
    const float bocaY = cuerpoY(170.f), dir = espejo != bool(ronda & 1) ? -1.f : 1.f;
    float mayor = 0.f;
    for (int i = 0; i < BURBUJAS_MAX; ++i) {
      const float u = t - s[i].nace;
      if (tramo(t, s[i].nace - 0.35f, s[i].nace + 0.55f, 0.1f) > 0.5f) p.bocaRedonda = true;
      if (u < 0.f || u >= s[i].vive) continue;
      Objeto &o = p.o[i];
      const float f = clampf((u - 0.35f) / (s[i].vive - 0.35f), 0.f, 1.f);
      const float aparta = 1.f - (1.f - f) * (1.f - f) * (1.f - f);
      const float avance = f * f * (1.6f - 0.6f * f);
      o.visible = true;
      o.r = s[i].r * suave(0.12f + u / 1.1f);
      o.x = 120.f + dir * s[i].lado * (232.f - 120.f - s[i].r) * aparta +
            2.5f * sinf(u * 2.3f + float(i)) * f;
      o.y = bocaY + (s[i].techo - bocaY) * (0.35f * f + 0.65f * avance);
      o.rompe = clampf((u - s[i].vive + 0.45f) / 0.45f, 0.f, 1.f);
      if (o.r > mayor) {
        mayor = o.r;
        mirar(p, o.x, o.y);
      }
    }
    // Festeja cuando se rompe la más grande.
    p.feliz = tramo(t, 25.6f, 27.2f, 0.3f);
    p.brazo = 0.45f * p.feliz;
  }

  // Aparece por detrás, BITO lo atrapa, lo hace dar una vuelta y lo suelta.
  void avion(Pose &p, float t) const {
    constexpr float ALZA = 0.75f, TOMA = 4.8f, TIRA = 7.4f, VUELVE = 15.8f, ULTIMO = 18.8f;
    constexpr float QUIETO = -1.9f;
    const float mx = 120.f + (72.f + 18.f * ALZA) * escala;
    const float my = cuerpoY(175.f - 52.f * ALZA) - 8.f;
    const float alto = fmaxf(24.f, fminf(hojaIzqY, hojaDerY) - 26.f);
    const float medio = cuerpoY(165.f);
    const Clave c[] = {
      {0.f, -30.f, medio - 40.f, false}, {1.6f, 50.f, medio, false},
      {3.f, 160.f, medio + 26.f, false}, {4.f, 206.f, medio + 6.f, false},
      {TOMA, mx, my, true}, {TIRA, mx, my, true},
      {9.f, 158.f, alto + 6.f, false}, {10.6f, 66.f, alto + 14.f, false},
      {12.f, 27.f, cuerpoY(120.f), false}, {13.2f, 74.f, medio + 14.f, false},
      {14.4f, 176.f, medio + 20.f, false}, {15.1f, 208.f, medio - 2.f, false},
      {VUELVE, mx, my, true}, {ULTIMO, mx, my, true},
      {20.4f, 156.f, alto + 4.f, false}, {22.f, 70.f, alto + 8.f, false},
      {24.1f, -36.f, alto + 30.f, false}};
    constexpr int N = sizeof(c) / sizeof(c[0]);
    Objeto &o = p.o[0];
    recorrer(c, N, t, o.x, o.y);
    float x0, y0, x1, y1;
    recorrer(c, N, t - 0.06f, x0, y0);
    recorrer(c, N, t + 0.06f, x1, y1);
    const float mano = fmaxf(tramo(t, TOMA, TIRA, 0.45f), tramo(t, VUELVE, ULTIMO, 0.45f));
    const float dx = x1 - x0, dy = y1 - y0;
    float rumbo = dx * dx + dy * dy > 0.02f ? atan2f(dy, dx) : QUIETO;
    float falta = QUIETO - rumbo;
    while (falta > float(M_PI)) falta -= 2.f * float(M_PI);
    while (falta < -float(M_PI)) falta += 2.f * float(M_PI);
    o.giro = rumbo + falta * mano;
    o.visible = true;
    // Todo el vuelo pasa por detrás. Nunca cruza la cara.
    p.detras = t < 4.2f || (t > 8.3f && t < 15.2f) || t > 19.7f;
    for (int i = 0; i < ESTELA; ++i) {
      const float antes = t - 0.24f - 0.11f * float(i);
      const bool vuela = antes > 0.f && mano < 0.3f &&
                         !(antes > TOMA && antes < TIRA) && !(antes > VUELVE && antes < ULTIMO);
      if (!vuela) break;
      recorrer(c, N, antes, p.estelaX[i], p.estelaY[i]);
      p.estela = uint8_t(i + 1);
    }
    p.brazoDer = ALZA * fmaxf(tramo(t, TOMA - 0.1f, TIRA, 0.6f), tramo(t, VUELVE - 0.1f, ULTIMO, 0.6f));
    p.feliz = tramo(t, VUELVE + 0.3f, ULTIMO - 0.5f, 0.3f);
    mirar(p, o.x, o.y);
  }
};
}  // namespace Juegos
