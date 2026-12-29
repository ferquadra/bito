#pragma once

#include <stdint.h>
#include "bito_config.h"

// Juegos autónomos. Independiente de Arduino para ensayar poses y cancelaciones.
namespace Juegos {
enum Tipo : uint8_t { NINGUNO, MARIPOSA, PELOTA, BURBUJAS, AVION, TIPOS = 4 };
enum Fase : uint8_t { ESPERA, ENTRADA, ACCION, SALIDA };

struct Objeto {
  bool visible = false;
  float x = 0, y = 0, r = 0, giro = 0;
  float extra = 0;
};

struct Pose {
  bool activo = false;
  bool ojosCerrados = false;
  bool bocaRedonda = false;
  float miradaX = 0, miradaY = 0;
  float brazo = 0;
  float bocaCurva = 0, bocaAbierta = 0, bocaAncho = 28;
  float hojaCaida = 0, hojaBaja = 0;
  Objeto a, b, c, d, e;
};

inline float suave(float t) {
  if (t <= 0.f) return 0.f;
  if (t >= 1.f) return 1.f;
  return t * t * (3.f - 2.f * t);
}

inline float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }

inline uint32_t duracion(Tipo tipo) {
  if (tipo == MARIPOSA) return 12000;
  if (tipo == PELOTA) return 10000;
  if (tipo == BURBUJAS) return 14000;
  if (tipo == AVION) return 12000;
  return 0;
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
  uint32_t proximo = 0;
  uint32_t semilla = 1;
  uint8_t bolsa[TIPOS] = {MARIPOSA, PELOTA, BURBUJAS, AVION};
  uint8_t indice = TIPOS;
  uint8_t ultimo = NINGUNO;
  bool cancelado = false;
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
    return true;
  }

  void cancelar(uint32_t ahora, bool inmediata) {
    if (!activo()) return;
    cancelado = true;
    if (inmediata) {
      fase = ESPERA;
      tipo = NINGUNO;
      return;
    }
    fase = SALIDA;
    desde = ahora;
  }

  void terminar(uint32_t ahora, uint32_t minimo, uint32_t maximo) {
    fase = ESPERA;
    tipo = NINGUNO;
    cancelado = false;
    proximo = ahora + azar(minimo, maximo);
  }

  void actualizar(uint32_t ahora) {
    if (!activo()) return;
    const uint32_t dt = ahora - desde;
    if (fase == SALIDA) {
      if (dt >= BITO_JUEGO_SALIDA_MS) {
        fase = ESPERA;
        tipo = NINGUNO;
      }
      return;
    }
    const uint32_t total = duracion(tipo);
    if (dt >= total) {
      fase = SALIDA;
      desde = ahora;
      return;
    }
    if (dt < 2000) fase = ENTRADA;
    else if (dt + 2000 >= total) fase = SALIDA;
    else fase = ACCION;
  }

  Pose pose(uint32_t ahora) const {
    Pose p;
    if (!activo()) return p;
    p.activo = true;
    const uint32_t dt = ahora - desde;
    const float t = float(dt) / 1000.f;
    if (fase == SALIDA && cancelado) {
      const float u = 1.f - suave(float(dt) / float(BITO_JUEGO_SALIDA_MS));
      p.brazo = 0.2f * u;
      return p;
    }
    if (tipo == MARIPOSA) mariposa(p, t);
    else if (tipo == PELOTA) pelota(p, t);
    else if (tipo == BURBUJAS) burbujas(p, t);
    else if (tipo == AVION) avion(p, t);
    return p;
  }

  void mariposa(Pose &p, float t) const {
    const float lado = (semilla & 1) ? 1.f : -1.f;
    const float hojaX = lado < 0 ? hojaIzqX : hojaDerX;
    const float hojaY = lado < 0 ? hojaIzqY : hojaDerY;
    p.a.visible = true;
    p.a.r = 13.f;
    p.a.extra = 0.55f + 0.45f * (0.5f + 0.5f * ((int(t * 7.f) & 1) ? 1.f : -1.f));
    if (t < 3.f) {
      const float u = suave(t / 3.f);
      p.a.x = lado < 0 ? -10.f + 70.f * u : 250.f - 70.f * u;
      p.a.y = 78.f + 8.f * u;
      p.miradaX = (p.a.x - 120.f) * 0.08f;
      p.miradaY = -4.f;
    } else if (t < 7.f) {
      const float u = (t - 3.f) / 4.f;
      p.a.x = 50.f + 140.f * u * (lado < 0 ? 1.f : -1.f) + (lado < 0 ? 0.f : 140.f);
      if (lado >= 0) p.a.x = 190.f - 140.f * u;
      p.a.y = 70.f + 18.f * (4.f * u * (1.f - u));
      p.miradaX = clampf((p.a.x - 120.f) * 0.07f, -6.f, 6.f);
      p.miradaY = -5.f;
    } else if (t < 10.f) {
      const float u = suave((t - 7.f) / 1.2f);
      p.a.x = hojaX;
      p.a.y = hojaY;
      p.a.extra = 0.25f;
      p.hojaBaja = 2.f * u;
      p.ojosCerrados = u > 0.45f;
      p.bocaCurva = 0.9f;
      p.miradaX = (hojaX - 120.f) * 0.04f;
    } else {
      const float u = suave((t - 10.f) / 2.f);
      p.a.x = hojaX + lado * 80.f * u;
      p.a.y = hojaY - 20.f * u;
      p.hojaBaja = 2.f * (1.f - u);
      p.ojosCerrados = u < 0.4f;
      p.bocaCurva = 0.7f;
    }
  }

  void pelota(Pose &p, float t) const {
    p.a.visible = true;
    p.a.r = 14.f;
    const float suelo = 206.f;
    if (t < 1.f) {
      p.a.x = 168.f;
      p.a.y = suelo - 8.f;
      p.brazo = 0.55f * suave(t);
      p.miradaX = 5.f;
      p.miradaY = 4.f;
      return;
    }
    const float alturas[4] = {64.f, 38.f, 20.f, 9.f};
    const float vuelos[4] = {1.6f, 1.25f, 0.95f, 0.7f};
    float resto = t - 1.f;
    int arco = 0;
    while (arco < 4 && resto > vuelos[arco]) {
      resto -= vuelos[arco];
      ++arco;
    }
    if (arco >= 4) {
      const float u = suave((t - 8.f) / 2.f);
      p.a.x = 150.f - 18.f * u;
      p.a.y = suelo - 10.f;
      p.brazo = 0.7f;
      p.miradaX = 3.f;
      p.miradaY = 3.f;
      return;
    }
    const float u = resto / vuelos[arco];
    const float h = 4.f * alturas[arco] * u * (1.f - u);
    p.a.x = 168.f - 18.f * float(arco) - 18.f * u;
    p.a.y = suelo - h;
    p.a.extra = (u < 0.08f || u > 0.92f) ? 1.5f : 0.f;
    p.miradaX = clampf((p.a.x - 120.f) * 0.08f, -6.f, 6.f);
    p.miradaY = clampf((p.a.y - 140.f) * 0.05f, -4.f, 5.f);
    p.brazo = t > 8.f ? 0.65f : 0.25f;
  }

  void burbujas(Pose &p, float t) const {
    if (t < 2.f) {
      p.bocaRedonda = true;
      p.bocaAbierta = 0.7f;
      p.bocaAncho = 22.f;
      return;
    }
    const float radios[3] = {6.f, 10.f, 15.f};
    Objeto *objs[3] = {&p.a, &p.b, &p.c};
    for (int i = 0; i < 3; ++i) {
      const float nace = 2.f + 0.7f * float(i);
      if (t < nace) continue;
      const float u = t - nace;
      Objeto &o = *objs[i];
      o.visible = true;
      o.r = radios[i] * clampf(u / 0.6f, 0.2f, 1.f);
      o.x = 138.f + 10.f * float(i) + 8.f * u;
      o.y = 168.f - 18.f * u - 6.f * float(i);
      if (u > 3.4f) {
        o.extra = clampf((u - 3.4f) / 0.2f, 0.f, 1.f);
        if (o.extra >= 1.f) o.visible = false;
      }
    }
    p.miradaX = 5.f;
    p.miradaY = -3.f;
    if (t > 12.f) {
      p.bocaCurva = 0.9f;
      p.ojosCerrados = t > 12.6f && t < 12.9f;
    }
  }

  void avion(Pose &p, float t) const {
    p.a.visible = true;
    p.a.r = 16.f;
    if (t < 2.f) {
      const float u = suave(t / 2.f);
      p.brazo = 0.9f * u;
      p.a.x = 168.f;
      p.a.y = 150.f - 20.f * u;
      p.miradaX = 4.f;
      return;
    }
    if (t < 10.f) {
      const float u = (t - 2.f) / 8.f;
      const float ang = u * 6.2832f;
      p.a.x = 120.f + 78.f * (u < 0.5f ? (u * 2.f) : (2.f - u * 2.f)) - 20.f;
      if (u < 0.5f) p.a.x = 150.f + 50.f * (u * 2.f);
      else p.a.x = 200.f - 70.f * ((u - 0.5f) * 2.f);
      p.a.y = 88.f - 28.f * (4.f * u * (1.f - u));
      p.a.giro = ang;
      p.brazo = 0.35f;
      p.miradaX = clampf((p.a.x - 120.f) * 0.06f, -6.f, 6.f);
      p.miradaY = -6.f;
      p.b.visible = true;
      p.b.x = p.a.x - 10.f;
      p.b.y = p.a.y + 4.f;
      p.b.r = 2.f;
      return;
    }
    const float u = suave((t - 10.f) / 2.f);
    p.a.x = 150.f - 10.f * u;
    p.a.y = 140.f + 10.f * u;
    p.brazo = 0.8f * (1.f - u);
    p.hojaCaida = 0.1f * (1.f - u);
  }
};
}  // namespace Juegos
