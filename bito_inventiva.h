#pragma once

#include <stdint.h>
#include "bito_canto.h"

// Melodías inventadas. Independiente de Arduino y solo con enteros.
//
// Usa la escala completa de siete notas, mayor o menor, sobre una progresión de
// acordes. Los sostenidos aparecen por dos motivos, y siempre resuelven medio
// tono arriba: porque los pide el acorde (dominantes secundarias y menor
// armónica) o como nota de paso cromática.
//
// Forma: pregunta que queda abierta en la dominante, respuesta que empieza igual
// y cierra dominante-tónica, contraste más agudo y vuelta al comienzo. Entre
// muchas candidatas se queda la más cantable.
namespace Inventiva {
constexpr int GRADOS = 10, FRASE_MAX = 10, CANDIDATAS = 60, INTENTOS = 60, NOTAS_MAX = 48;

// Do5 a mi6, en semitonos desde do.
constexpr int SEMITONO[GRADOS] = {0, 2, 4, 5, 7, 9, 11, 12, 14, 16};
constexpr int TONO_MIN = -3, TONO_MAX = 3;
// No llamarla HZ: en la placa ese nombre es una macro del sistema.
constexpr int FRECUENCIAS[24] = {440, 466, 494, 523, 554, 587, 622, 659, 698, 740, 784, 831,
                        880, 932, 988, 1047, 1109, 1175, 1245, 1319, 1397, 1480, 1568, 1661};

struct Nota { uint8_t grado, corcheas, alza; };
struct Frase { Nota notas[FRASE_MAX]; uint8_t cantidad = 0; };

struct Estilo {
  bool menor;          // la menor en lugar de do mayor
  uint8_t compas;      // tiempos: 3 o 4
  const char *forma;   // A pregunta, a respuesta, B contraste
  uint16_t corcheaMs;
  int8_t tono;         // transporte en semitonos
  bool balanceo;       // corcheas largas y cortas
};

// Grados del acorde dentro de la octava. "alza" es el que lleva sostenido.
struct Acorde { uint8_t a, b, c; int8_t alza; };
enum Funcion : uint8_t { G_I, G_II, G_III, G_IV, G_V, G_VI, V_DE_V, V_DE_VI, V_DE_II };
constexpr Acorde ACORDES[] = {{0, 2, 4, -1}, {1, 3, 5, -1}, {2, 4, 6, -1}, {3, 5, 0, -1}, {4, 6, 1, -1},
                              {5, 0, 2, -1}, {1, 3, 5, 3}, {2, 4, 6, 4}, {5, 0, 2, 0}};
struct Progresion { Funcion f[4]; };
constexpr Progresion MAYOR_A[] = {{{G_I, G_I, G_VI, G_V}}, {{G_I, G_VI, G_II, G_V}}, {{G_I, G_IV, V_DE_V, G_V}},
                                  {{G_I, V_DE_VI, G_VI, G_V}}, {{G_I, G_I, G_IV, G_V}}, {{G_I, V_DE_II, G_II, G_V}}};
constexpr Progresion MAYOR_B[] = {{{G_IV, G_I, V_DE_V, G_V}}, {{G_VI, V_DE_II, G_II, G_V}}, {{G_II, V_DE_VI, G_VI, G_V}},
                                  {{G_IV, V_DE_V, G_V, G_V}}, {{G_VI, G_III, G_IV, G_V}}};
constexpr Progresion MENOR_A[] = {{{G_VI, G_VI, G_II, V_DE_VI}}, {{G_VI, G_IV, G_II, V_DE_VI}},
                                  {{G_VI, G_V, G_IV, V_DE_VI}}, {{G_VI, G_III, G_IV, V_DE_VI}}};
constexpr Progresion MENOR_B[] = {{{G_I, G_V, G_IV, V_DE_VI}}, {{G_IV, G_V, G_I, V_DE_VI}}, {{V_DE_II, G_II, G_VI, V_DE_VI}}};

inline bool esDelAcorde(const Acorde &a, int grado) {
  const int g = grado % 7;
  return g == a.a || g == a.b || g == a.c;
}
inline int altura(const Nota &n) { return SEMITONO[n.grado] + n.alza; }

// Cada célula ocupa media frase: un compás de 4/4 o dos de 3/4.
struct Celula { uint8_t notas; uint8_t corcheas[5]; };
constexpr Celula CUATRO[] = {{3, {2, 2, 4}}, {4, {2, 1, 1, 4}}, {4, {1, 1, 2, 4}}, {3, {3, 1, 4}},
                             {4, {2, 2, 2, 2}}, {5, {1, 1, 1, 1, 4}}, {5, {2, 2, 1, 1, 2}},
                             {3, {3, 3, 2}}, {4, {1, 2, 1, 4}}, {4, {3, 1, 2, 2}}};
constexpr Celula TRES[] = {{3, {4, 2, 6}}, {4, {2, 2, 2, 6}}, {5, {2, 1, 1, 2, 6}}, {4, {3, 1, 2, 6}},
                           {4, {4, 2, 4, 2}}, {4, {6, 2, 2, 2}}, {5, {2, 2, 2, 4, 2}}};
constexpr Celula CIERRE_CUATRO[] = {{3, {2, 2, 4}}, {2, {4, 4}}, {4, {1, 1, 2, 4}}};
constexpr Celula CIERRE_TRES[] = {{4, {2, 2, 2, 6}}, {3, {4, 2, 6}}};

struct Azar {
  uint32_t s;
  uint32_t entre(uint32_t n) {
    s = s * 1664525u + 1013904223u;
    return (s >> 8) % n;
  }
};

struct Pieza {
  Frase pregunta, respuesta, contraste;
  Progresion pa, pr, pc;
  const Frase &de(char c) const { return c == 'A' ? pregunta : c == 'a' ? respuesta : contraste; }
  const Progresion &acordes(char c) const { return c == 'A' ? pa : c == 'a' ? pr : pc; }
};

// Camina por la escala siguiendo los acordes. "copiadas" conserva el comienzo.
inline bool caminar(Azar &az, Frase &f, const Celula &uno, const Celula &dos, const Progresion &prog,
                    int tramo, int inicioMin, int inicioMax, int tonica, int copiadas) {
  static const int8_t pasos[] = {-1, -1, -1, -1, -1, 1, 1, 1, 1, 1, 0, 2, 2, 2, -2, -2, -2, 3, -3, 4, -4};
  const int total = uno.notas + dos.notas;
  for (int intento = 0; intento < INTENTOS; ++intento) {
    int pos = 0, previo = 0, repetidas = 0, menor = GRADOS, mayor = 0;
    bool sirve = true;
    for (int i = 0; i < total && sirve; ++i) {
      const Acorde &acorde = ACORDES[prog.f[pos / tramo]];
      const bool fuerte = pos % tramo == 0;
      Nota &n = f.notas[i];
      if (i >= copiadas) {
        n.corcheas = i < uno.notas ? uno.corcheas[i] : dos.corcheas[i - uno.notas];
        int grado;
        if (!i) {
          do grado = inicioMin + int(az.entre(uint32_t(inicioMax - inicioMin + 1)));
          while (!esDelAcorde(acorde, grado));
        } else {
          int paso = pasos[az.entre(sizeof(pasos))];
          if (f.notas[i - 1].alza) paso = 1;             // la sensible sube
          else if (previo >= 3 && paso > -1) paso = -1;  // después de un salto, volver
          else if (previo <= -3 && paso < 1) paso = 1;
          grado = int(f.notas[i - 1].grado) + paso;
          previo = paso;
          repetidas += !paso;
        }
        if (grado < 0 || grado >= GRADOS) { sirve = false; break; }
        n.grado = uint8_t(grado);
        n.alza = acorde.alza >= 0 && grado % 7 == acorde.alza;
        if (fuerte && !esDelAcorde(acorde, grado)) sirve = false;
        if (i) {
          const Nota &a = f.notas[i - 1];
          int d = altura(n) - altura(a);
          if (d < 0) d = -d;
          // Ni tritono ni una sensible que no resuelva.
          if (d == 6 || d > 9 || (a.alza && altura(n) - altura(a) != 1)) sirve = false;
        }
      } else if (i) {
        previo = int(n.grado) - int(f.notas[i - 1].grado);
      }
      if (n.grado < menor) menor = n.grado;
      if (n.grado > mayor) mayor = n.grado;
      pos += n.corcheas;
    }
    if (!sirve || repetidas > 1 || mayor - menor < 3) continue;
    const Nota &ultima = f.notas[total - 1];
    if (ultima.alza) continue;
    if (tonica >= 0 ? ultima.grado % 7 != tonica : !esDelAcorde(ACORDES[prog.f[3]], ultima.grado)) continue;
    // Las notas ajenas al acorde entran y salen por grado vecino.
    pos = 0;
    for (int i = 0; i < total && sirve; pos += f.notas[i].corcheas, ++i) {
      if (esDelAcorde(ACORDES[prog.f[pos / tramo]], f.notas[i].grado)) continue;
      const int sale = i + 1 < total ? int(f.notas[i + 1].grado) - int(f.notas[i].grado) : 9;
      if (sale > 1 || sale < -1) sirve = false;
    }
    if (!sirve) continue;
    f.cantidad = uint8_t(total);
    // Una nota de paso cromática, corta y en tiempo débil.
    if (az.entre(2)) return true;
    pos = 0;
    for (int i = 0; i + 1 < total; pos += f.notas[i].corcheas, ++i) {
      Nota &n = f.notas[i];
      if (i < copiadas || !i || n.alza || n.corcheas > 2 || pos % tramo == 0) continue;
      const Nota &a = f.notas[i - 1], &b = f.notas[i + 1];
      const int entra = altura(n) + 1 - altura(a);
      if (b.alza || a.alza || altura(b) - altura(n) != 2 || entra > 3 || entra < -3) continue;
      n.alza = 1;
      break;
    }
    return true;
  }
  return false;
}

inline int cumbre(const Frase &f) {
  int m = 0;
  for (int i = 0; i < f.cantidad; ++i) if (altura(f.notas[i]) > m) m = altura(f.notas[i]);
  return m;
}

template <typename T, int N> inline const T &elegir(Azar &az, const T (&lista)[N]) {
  return lista[az.entre(N)];
}

inline bool componer(Azar &az, const Estilo &e, Pieza &p) {
  const bool vals = e.compas == 3;
  const Celula *celulas = vals ? TRES : CUATRO;
  const int n = vals ? 7 : 10, tramo = vals ? 6 : 4;
  const int i = int(az.entre(n)), j = (i + 1 + int(az.entre(n - 1))) % n;
  int k = int(az.entre(n));
  if (k == i) k = (k + 1) % n;
  const Celula &uno = celulas[i], &dos = celulas[j], &tres = celulas[k];
  const Celula &cierre = vals ? elegir(az, CIERRE_TRES) : elegir(az, CIERRE_CUATRO);
  p.pa = e.menor ? elegir(az, MENOR_A) : elegir(az, MAYOR_A);
  p.pc = e.menor ? elegir(az, MENOR_B) : elegir(az, MAYOR_B);
  p.pr = p.pa;
  p.pr.f[2] = e.menor ? V_DE_VI : G_V;
  p.pr.f[3] = e.menor ? G_VI : G_I;
  if (!caminar(az, p.pregunta, uno, dos, p.pa, tramo, e.menor ? 2 : 0, e.menor ? 7 : 5, -1, 0)) return false;
  if (cumbre(p.pregunta) >= SEMITONO[GRADOS - 1]) return false;
  p.respuesta = p.pregunta;
  if (!caminar(az, p.respuesta, uno, cierre, p.pr, tramo, 0, GRADOS - 1, e.menor ? 5 : 0, uno.notas)) return false;
  return caminar(az, p.contraste, tres, dos, p.pc, tramo, 4, 8, -1, 0) &&
         cumbre(p.contraste) > cumbre(p.pregunta) && cumbre(p.contraste) > cumbre(p.respuesta);
}

inline int sostenidos(const Pieza &p) {
  int n = 0;
  for (const char *c = "AaB"; *c; ++c)
    for (int i = 0; i < p.de(*c).cantidad; ++i) n += p.de(*c).notas[i].alza;
  return n;
}

// Mayor es mejor. No mide belleza, mide cuánto se acerca a algo cantable.
inline int puntaje(const Estilo &e, const Pieza &p) {
  int puntos = 0, vecinas = 0, pasos = 0, salto = 0, propias = 0;
  const Nota *previa = nullptr;
  for (const char *c = e.forma; *c; ++c) {
    const Frase &f = p.de(*c);
    for (int i = 0; i < f.cantidad; ++i) {
      const Nota &n = f.notas[i];
      propias += n.grado % 7 == 3 || n.grado % 7 == 6;  // fa y si: lo que no es pentatónico
      if (previa) {
        const int d = int(n.grado) - int(previa->grado), largo = d < 0 ? -d : d;
        ++pasos;
        vecinas += largo == 1;
        if (!largo) puntos -= 3;
        if (largo >= 4) puntos -= 8;
        if (largo >= 6) puntos -= 10;
        if ((salto >= 3 && d >= 0) || (salto <= -3 && d <= 0)) puntos -= 6;
        salto = d;
      }
      previa = &n;
    }
    const int cierre = int(f.notas[f.cantidad - 1].grado) - int(f.notas[f.cantidad - 2].grado);
    if (cierre > 2 || cierre < -2) puntos -= 8;
    if (*c == 'a' && cierre != 1 && cierre != -1) puntos -= 10;  // la tónica llega por grado
  }
  // Pura escala aburre y puro salto no se canta.
  int lejos = 100 * vecinas / (pasos ? pasos : 1) - 66;
  if (lejos < 0) lejos = -lejos;
  if (lejos > 8) puntos -= lejos - 8;
  const int s = sostenidos(p);
  puntos += s == 0 ? -25 : s <= 3 ? 8 : -5 * (s - 3);
  if (propias < 4) puntos -= 15;
  int altas = 0;
  for (int i = 0; i < p.contraste.cantidad; ++i) altas += altura(p.contraste.notas[i]) == cumbre(p.contraste);
  return puntos - 5 * (altas - 1);
}

inline uint32_t huella(const Pieza &p) {
  uint32_t h = 2166136261u;
  for (int i = 0; i < p.pregunta.cantidad; ++i)
    h = (h ^ uint32_t(altura(p.pregunta.notas[i]) * 16 + p.pregunta.notas[i].corcheas)) * 16777619u;
  return h;
}

inline int notasDe(const Estilo &e, const Pieza &p) {
  int n = 0;
  for (const char *c = e.forma; *c; ++c) n += p.de(*c).cantidad;
  return n;
}

inline void interpretar(const Estilo &e, const Pieza &p, Melodia &m) {
  m.cantidad = 0;
  // Con balanceo, la primera corchea de cada par dura más que la segunda.
  auto momento = [&](int pos) {
    return pos * int(e.corcheaMs) + (e.balanceo && (pos & 1) ? int(e.corcheaMs) * 18 / 100 : 0);
  };
  for (const char *c = e.forma; *c; ++c) {
    const Frase &f = p.de(*c);
    int pos = 0;
    for (int i = 0; i < f.cantidad && m.cantidad < NOTAS_MAX; ++i) {
      const Nota &n = f.notas[i];
      const bool cierra = i == f.cantidad - 1, ultima = cierra && !c[1];
      int total = momento(pos + n.corcheas) - momento(pos);
      if (ultima) total = total * 115 / 100;
      // Las de paso van ligadas. Al final de cada frase, respira.
      int aire = cierra ? total * 30 / 100 : n.alza ? 16 : total * 13 / 100;
      const int tope = cierra ? 230 : 70;
      if (aire > tope) aire = tope;
      if (aire < 16) aire = 16;
      const bool fuerte = pos % (e.compas * 2) == 0;
      const int hz = FRECUENCIAS[altura(n) + e.tono - TONO_MIN];
      const int fuerza = fuerte ? 8100 : *c == 'B' ? 7300 : 6900;
      m.notas[m.cantidad++] = {hz - hz / 80, hz + hz / 100, total - aire, aire, fuerza};
      pos += n.corcheas;
    }
  }
}

// Reparte el trabajo: un intento por llamada, para no frenar la animación.
struct Taller {
  Azar az{1};
  Estilo estilo{false, 4, "AaBa", 220, 0, false};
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
  // Con unas pocas ya hay algo cantable, si hace falta antes.
  bool sirve() const { return candidatas >= 12; }

  void avanzar() {
    if (lista() || !componer(az, estilo, prueba) || notasDe(estilo, prueba) > NOTAS_MAX) return;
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

// Corta en la niñez, más larga después. Al atardecer, lenta y en menor.
inline Estilo elegirEstilo(Azar &az, bool ninez, bool vejez, bool calma) {
  Estilo e;
  e.menor = calma || az.entre(5) == 0;
  e.compas = az.entre(3) == 0 ? 3 : 4;
  e.forma = ninez || calma || e.compas == 3 ? "AaBa" : "AaBaBa";
  int ms = e.compas == 3 ? 165 + int(az.entre(35)) : 195 + int(az.entre(45));
  if (calma) ms = ms * 135 / 100;
  if (vejez) ms = ms * 112 / 100;
  e.corcheaMs = uint16_t(ms);
  e.tono = int8_t(TONO_MIN + int(az.entre(TONO_MAX - TONO_MIN + 1)));
  e.balanceo = !calma && e.compas == 4 && az.entre(3) == 0;
  return e;
}
}  // namespace Inventiva
