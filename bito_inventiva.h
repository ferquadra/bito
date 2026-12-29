#pragma once

#include <stdint.h>
#include "bito_canto.h"

// Melodías inventadas. Independiente de Arduino y solo con enteros.
//
// Reglas: escala pentatónica, compás de 4/4 o 3/4, nota del acorde en cada
// primer tiempo, pregunta que queda abierta y respuesta que empieza igual y
// cierra en la tónica, contraste más agudo y vuelta al comienzo. Entre muchas
// candidatas se queda la más cantable: grados vecinos, pocos saltos, cada salto
// compensado, una sola cumbre y cierre por grado vecino.
namespace Inventiva {
constexpr int GRADOS = 8, FRASE_MAX = 10, CANDIDATAS = 60, INTENTOS = 60;

// Do re mi sol la do re mi, la misma escala de sus canciones propias.
constexpr int ESCALA[GRADOS] = {523, 587, 659, 784, 880, 1047, 1175, 1319};

struct Nota { uint8_t grado, corcheas; };
struct Frase { Nota notas[FRASE_MAX]; uint8_t cantidad = 0; };

struct Estilo {
  bool menor;          // la menor en lugar de do mayor
  uint8_t compas;      // tiempos: 3 o 4
  const char *forma;   // A pregunta, a respuesta, B contraste
  uint16_t corcheaMs;
};

// Conjuntos de grados, un bit por nota.
constexpr uint8_t bits(int a, int b, int c = 0, int d = 0, int e = 0) {
  return uint8_t(1u << a | 1u << b | 1u << c | 1u << d | 1u << e);
}
struct Armonia { uint8_t reposo, contraste, tension, tonica; };
constexpr Armonia MAYOR = {bits(0, 2, 3, 5, 7), bits(0, 4, 5), uint8_t(1u << 1 | 1u << 3 | 1u << 6),
                           bits(0, 5)};
constexpr Armonia MENOR = {bits(0, 2, 4, 5, 7), uint8_t(1u << 1 | 1u << 4 | 1u << 6),
                           uint8_t(1u << 2 | 1u << 3 | 1u << 7), uint8_t(1u << 4)};

struct Celula { uint8_t notas; uint8_t corcheas[5]; };
constexpr Celula CUATRO[] = {{3, {2, 2, 4}}, {4, {2, 1, 1, 4}}, {4, {1, 1, 2, 4}}, {3, {3, 1, 4}},
                             {4, {2, 2, 2, 2}}, {5, {1, 1, 1, 1, 4}}, {5, {2, 2, 1, 1, 2}}};
constexpr Celula TRES[] = {{2, {4, 2}}, {3, {2, 2, 2}}, {4, {2, 1, 1, 2}}, {3, {3, 1, 2}}};
constexpr Celula CIERRE_CUATRO = {2, {2, 6}}, CIERRE_TRES = {1, {6}};

struct Azar {
  uint32_t s;
  uint32_t entre(uint32_t n) {
    s = s * 1664525u + 1013904223u;
    return (s >> 8) % n;
  }
};

struct Pieza {
  Frase pregunta, respuesta, contraste;
  const Frase &de(char c) const { return c == 'A' ? pregunta : c == 'a' ? respuesta : contraste; }
};

inline bool contiene(uint8_t conjunto, int grado) { return (conjunto >> grado) & 1; }

// Camina por la escala. "copiadas" conserva el comienzo de otra frase.
inline bool caminar(Azar &az, Frase &f, const Celula &uno, const Celula &dos, uint8_t acordeUno,
                    uint8_t acordeDos, uint8_t inicio, uint8_t final, int copiadas) {
  static const int8_t pasos[] = {-1, -1, -1, -1, -1, -1, 1, 1, 1, 1, 1, 1, 0, 2, 2, -2, -2, 3, -3};
  const int total = uno.notas + dos.notas;
  for (int intento = 0; intento < INTENTOS; ++intento) {
    int grado = 0, previo = 0, repetidas = 0, menor = GRADOS, mayor = 0;
    bool sirve = true;
    for (int i = 0; i < total && sirve; ++i) {
      if (i < copiadas) {
        if (i) previo = int(f.notas[i].grado) - grado;
        grado = f.notas[i].grado;
      } else if (!i) {
        do grado = int(az.entre(GRADOS)); while (!contiene(inicio, grado));
      } else {
        int paso = pasos[az.entre(sizeof(pasos))];
        // Después de un salto grande, volver por grado vecino.
        if (previo >= 3 && paso > -1) paso = -1;
        if (previo <= -3 && paso < 1) paso = 1;
        grado += paso;
        previo = paso;
        repetidas += !paso;
      }
      if (grado < 0 || grado >= GRADOS) { sirve = false; break; }
      if (!i && !contiene(acordeUno, grado)) sirve = false;
      if (i == uno.notas && !contiene(acordeDos, grado)) sirve = false;
      if (i == total - 1 && !contiene(final, grado)) sirve = false;
      f.notas[i] = {uint8_t(grado), i < uno.notas ? uno.corcheas[i] : dos.corcheas[i - uno.notas]};
      if (grado < menor) menor = grado;
      if (grado > mayor) mayor = grado;
    }
    if (!sirve || repetidas > 1 || mayor - menor < 2) continue;
    f.cantidad = uint8_t(total);
    return true;
  }
  return false;
}

inline int cumbre(const Frase &f) {
  int m = 0;
  for (int i = 0; i < f.cantidad; ++i) if (f.notas[i].grado > m) m = f.notas[i].grado;
  return m;
}

inline bool componer(Azar &az, const Estilo &e, Pieza &p) {
  const bool vals = e.compas == 3;
  const Celula *celulas = vals ? TRES : CUATRO;
  const int n = vals ? 4 : 7;
  const Armonia &h = e.menor ? MENOR : MAYOR;
  const int i = int(az.entre(n)), j = (i + 1 + int(az.entre(n - 1))) % n;
  int k = int(az.entre(n));
  if (k == i) k = (k + 1) % n;
  const Celula &uno = celulas[i], &dos = celulas[j], &tres = celulas[k];
  const uint8_t comienzo = e.menor ? bits(2, 4, 5) : bits(0, 2, 3);
  if (!caminar(az, p.pregunta, uno, dos, h.reposo, h.tension, comienzo, h.tension, 0)) return false;
  if (cumbre(p.pregunta) >= GRADOS - 1) return false;
  p.respuesta = p.pregunta;
  if (!caminar(az, p.respuesta, uno, vals ? CIERRE_TRES : CIERRE_CUATRO, h.reposo, h.reposo, comienzo,
               h.tonica, uno.notas)) return false;
  return caminar(az, p.contraste, tres, dos, h.contraste, h.tension,
                 uint8_t(h.contraste & 0xF0), h.tension, 0) &&
         cumbre(p.contraste) > cumbre(p.pregunta) && cumbre(p.contraste) > cumbre(p.respuesta);
}

// Mayor es mejor. No mide belleza, mide cuánto se acerca a algo cantable.
inline int puntaje(const Estilo &e, const Pieza &p) {
  int puntos = 0, vecinas = 0, pasos = 0, anterior = -1, salto = 0;
  for (const char *c = e.forma; *c; ++c) {
    const Frase &f = p.de(*c);
    for (int i = 0; i < f.cantidad; ++i) {
      const int g = f.notas[i].grado;
      if (anterior >= 0) {
        const int d = g - anterior, largo = d < 0 ? -d : d;
        ++pasos;
        if (largo == 1) ++vecinas;
        if (!largo) puntos -= 2;
        if (largo >= 4) puntos -= 12;
        if ((salto >= 3 && d >= 0) || (salto <= -3 && d <= 0)) puntos -= 8;
        salto = d;
      }
      anterior = g;
    }
    const int cierre = int(f.notas[f.cantidad - 1].grado) - int(f.notas[f.cantidad - 2].grado);
    if (cierre > 1 || cierre < -1) puntos -= 10;
  }
  int altas = 0;
  for (int i = 0; i < p.contraste.cantidad; ++i) altas += p.contraste.notas[i].grado == cumbre(p.contraste);
  return puntos + 100 * vecinas / (pasos ? pasos : 1) - 6 * (altas - 1);
}

inline uint32_t huella(const Pieza &p) {
  uint32_t h = 2166136261u;
  for (int i = 0; i < p.pregunta.cantidad; ++i)
    h = (h ^ (p.pregunta.notas[i].grado * 16u + p.pregunta.notas[i].corcheas)) * 16777619u;
  return h;
}

inline void interpretar(const Estilo &e, const Pieza &p, Melodia &m) {
  m.cantidad = 0;
  for (const char *c = e.forma; *c; ++c) {
    const Frase &f = p.de(*c);
    int pulso = 0;
    for (int i = 0; i < f.cantidad && m.cantidad < 48; ++i) {
      const Nota &n = f.notas[i];
      const bool cierra = i == f.cantidad - 1, ultima = cierra && !c[1];
      int total = n.corcheas * e.corcheaMs;
      if (ultima) total = total * 112 / 100;
      // Respirar al final de cada frase.
      int aire = cierra ? total * 30 / 100 : total * 15 / 100;
      if (aire > (cierra ? 230 : 80)) aire = cierra ? 230 : 80;
      const bool fuerte = pulso % (e.compas * 2) == 0;
      const int hz = ESCALA[n.grado];
      m.notas[m.cantidad++] = {hz - 14, hz + 14, total - aire, aire, fuerte ? 8000 : 7000};
      pulso += n.corcheas;
    }
  }
}

// Reparte el trabajo: un intento por llamada, para no frenar la animación.
struct Taller {
  Azar az{1};
  Estilo estilo{false, 4, "AaBa", 220};
  Pieza mejor, prueba;
  int candidatas = 0, puntos = 0;
  uint32_t recientes[6] = {};
  uint8_t indice = 0;

  void empezar(uint32_t semilla, const Estilo &e) {
    az.s = semilla;
    estilo = e;
    candidatas = 0;
  }
  bool lista() const { return candidatas >= CANDIDATAS; }

  void avanzar() {
    if (lista() || !componer(az, estilo, prueba)) return;
    // Tiene que entrar completa en una Melodia.
    int notas = 0;
    for (const char *c = estilo.forma; *c; ++c) notas += prueba.de(*c).cantidad;
    if (notas > 48) return;
    const uint32_t h = huella(prueba);
    for (uint32_t r : recientes) if (r == h) return;
    const int p = puntaje(estilo, prueba);
    if (!candidatas || p > puntos) {
      mejor = prueba;
      puntos = p;
    }
    ++candidatas;
  }

  void entregar(Melodia &m) {
    interpretar(estilo, mejor, m);
    recientes[indice] = huella(mejor);
    indice = uint8_t((indice + 1) % 6);
    candidatas = 0;
  }
};

// Corta y simple en la niñez, más larga después. Al atardecer, lenta y en menor.
inline Estilo elegirEstilo(Azar &az, bool ninez, bool vejez, bool calma) {
  Estilo e;
  e.menor = calma;
  e.compas = az.entre(3) == 0 ? 3 : 4;
  if (ninez || calma) e.forma = "AaBa";
  else e.forma = e.compas == 3 ? "AaAaBBAa" : "AaBaBa";
  e.corcheaMs = uint16_t(calma ? 300 + az.entre(40) : 205 + az.entre(45));
  if (vejez) e.corcheaMs = uint16_t(e.corcheaMs * 112 / 100);
  return e;
}
}  // namespace Inventiva
