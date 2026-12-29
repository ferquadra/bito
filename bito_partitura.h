#pragma once

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "bito_canto.h"
#include "bito_identidad.h"

// Partituras v2: tres temas distinguibles y ocho variantes por tema.
// El inicio se conserva. La canción de 1.1 permanece en Melodia::componer(CANCION).
namespace Partituras {
constexpr int TEMAS = 3, VARIANTES = 8, MAX_NOTAS = 48, INTENTOS = 4, APERTURA = 6;
constexpr uint32_t FORMATO = 0x42505401, GENERADOR = 2;

struct NotaRelativa {
  int8_t grado;
  uint8_t frase;
  uint16_t duracionMs, pausaMs;
};

struct Tema {
  uint8_t cantidad, frases;
  uint16_t reservado;
  NotaRelativa notas[MAX_NOTAS];
};

struct Libro {
  uint32_t formato, generador;
  uint64_t id;
  Tema temas[TEMAS];
  uint32_t crc;

  uint32_t comprobar() const {
    const auto *p = reinterpret_cast<const uint8_t *>(this);
    uint32_t valor = UINT32_MAX;
    for (size_t i = 0; i < offsetof(Libro, crc); ++i) {
      valor ^= p[i];
      for (int b = 0; b < 8; ++b)
        valor = (valor >> 1) ^ ((valor & 1) ? 0xedb88320u : 0u);
    }
    return ~valor;
  }

  bool temaValido(int i) const {
    if (i < 0 || i >= TEMAS) return false;
    const Tema &t = temas[i];
    if (t.cantidad < 8 || t.cantidad > MAX_NOTAS || t.frases < 6 || t.frases > 8) return false;
    uint8_t vista = 0;
    for (int n = 0; n < t.cantidad; ++n) {
      const NotaRelativa &nota = t.notas[n];
      if (nota.grado < 0 || nota.grado > 7 || !nota.frase || nota.frase > t.frases) return false;
      if (nota.frase < vista || nota.duracionMs < 60 || nota.duracionMs > 900) return false;
      if (nota.pausaMs < 16 || nota.pausaMs > 520) return false;
      vista = nota.frase;
    }
    return vista == t.frases;
  }

  bool valida() const {
    if (formato != FORMATO || generador != GENERADOR || !id || crc != comprobar()) return false;
    return temaValido(0) && temaValido(1) && temaValido(2);
  }
};

inline int acotar(int v, int a, int b) { return v < a ? a : v > b ? b : v; }

inline void agregar(Tema &t, int grado, int dur, int pausa, int frase) {
  if (t.cantidad >= MAX_NOTAS) return;
  t.notas[t.cantidad++] = {int8_t(acotar(grado, 0, 7)), uint8_t(frase),
                           uint16_t(dur), uint16_t(pausa)};
  if (frase > t.frases) t.frases = uint8_t(frase);
}

inline uint64_t siguiente(uint64_t &s) {
  s = Vida::derivar(s, 1);
  return s;
}

inline int entre(uint64_t &s, int a, int b) {
  return a + int(siguiente(s) % uint64_t(b - a + 1));
}

inline void cerrarFrase(Tema &t, int extra) {
  if (!t.cantidad) return;
  NotaRelativa &n = t.notas[t.cantidad - 1];
  n.pausaMs = uint16_t(acotar(int(n.pausaMs) + extra, 16, 520));
}

inline void alargar(Tema &t, int num, int den) {
  for (int i = 0; i < t.cantidad; ++i) {
    NotaRelativa &n = t.notas[i];
    n.duracionMs = uint16_t(acotar(int(n.duracionMs) * num / den, 60, 900));
    n.pausaMs = uint16_t(acotar(int(n.pausaMs) * num / den, 16, 520));
  }
}

// A · tres notas cortas que suben y una larga.
inline void componerAlegria(Tema &t, uint64_t s, bool alternativa = false) {
  t = {};
  const int sube = alternativa ? 1 : entre(s, 1, 2);
  const int cima = alternativa ? 3 : sube + 2;
  auto entrada = [&](int frase, int cierre) {
    agregar(t, 0, 118, 26, frase);
    agregar(t, sube, 118, 26, frase);
    agregar(t, cima, 118, 34, frase);
    agregar(t, cima, 430, cierre, frase);
  };
  entrada(1, 280);
  agregar(t, 4, 170, 32, 2);
  agregar(t, entre(s, 2, 4), 150, 32, 2);
  agregar(t, entre(s, 3, 5), 180, 32, 2);
  agregar(t, 2, 160, 40, 2);
  agregar(t, entre(s, 3, 4), 320, 280, 2);
  entrada(3, 260);
  agregar(t, 5, 150, 28, 4);
  agregar(t, 3, 150, 28, 4);
  agregar(t, 6, 170, 28, 4);
  agregar(t, 4, 150, 28, 4);
  agregar(t, 5, 220, 44, 4);
  agregar(t, 2, 300, 300, 4);
  agregar(t, 4, 170, 32, 5);
  agregar(t, entre(s, 1, 3), 170, 32, 5);
  agregar(t, 5, 190, 32, 5);
  agregar(t, 3, 340, 280, 5);
  entrada(6, 240);
  agregar(t, 4, 180, 36, 7);
  agregar(t, 2, 180, 36, 7);
  agregar(t, 3, 200, 40, 7);
  agregar(t, 1, 200, 44, 7);
  agregar(t, 2, 180, 40, 8);
  agregar(t, 1, 180, 40, 8);
  agregar(t, 0, 620, 90, 8);
  alargar(t, 5, 4);
}

// B · salto amplio, silencio y dos notas cortas.
inline void componerCuriosidad(Tema &t, uint64_t s, bool alternativa = false) {
  t = {};
  const int salto = alternativa ? 6 : entre(s, 5, 6);
  const int partida = alternativa ? 0 : 1;
  auto pregunta = [&](int frase, int pausaLarga) {
    agregar(t, partida, 140, 30, frase);
    agregar(t, salto, 170, pausaLarga, frase);
    agregar(t, salto, 90, 22, frase);
    agregar(t, salto - 1, 90, 200, frase);
  };
  pregunta(1, entre(s, 280, 340));
  agregar(t, 2, 190, 44, 2);
  agregar(t, 4, 180, entre(s, 220, 300), 2);
  agregar(t, 3, 130, 32, 2);
  agregar(t, 1, 260, 280, 2);
  pregunta(3, entre(s, 260, 320));
  agregar(t, 0, 210, 56, 4);
  agregar(t, 5, 190, 40, 4);
  agregar(t, entre(s, 2, 4), 120, 28, 4);
  agregar(t, 3, 120, 270, 4);
  agregar(t, 6, 180, entre(s, 240, 320), 5);
  agregar(t, 4, 110, 26, 5);
  agregar(t, 2, 110, 44, 5);
  agregar(t, 3, 300, 290, 5);
  pregunta(6, 280);
  agregar(t, 4, 160, 36, 7);
  agregar(t, 2, 150, 32, 7);
  agregar(t, 5, 170, entre(s, 230, 300), 7);
  agregar(t, 3, 120, 28, 7);
  agregar(t, 1, 220, 260, 7);
  agregar(t, 2, 170, 44, 8);
  agregar(t, 1, 190, 44, 8);
  agregar(t, 0, 500, 90, 8);
  alargar(t, 5, 4);
}

// C · nota sostenida y descenso por pasos.
inline void componerSerenidad(Tema &t, uint64_t s, bool alternativa = false) {
  t = {};
  const int alto = alternativa ? 5 : 6;
  auto descenso = [&](int frase, int desde, int hasta, int sostener) {
    agregar(t, desde, sostener, 70, frase);
    for (int g = desde - 1; g >= hasta; --g)
      agregar(t, g, entre(s, 260, 340), g == hasta ? 240 : 80, frase);
  };
  descenso(1, alto, 3, 760);
  agregar(t, 4, 580, 100, 2);
  agregar(t, 3, 340, 90, 2);
  agregar(t, 2, 340, 90, 2);
  agregar(t, 3, 520, 260, 2);
  descenso(3, 5, 2, 700);
  agregar(t, 2, 380, 100, 4);
  agregar(t, 4, 420, 100, 4);
  agregar(t, 3, 380, 100, 4);
  agregar(t, 1, 560, 270, 4);
  descenso(5, alto, 4, 780);
  agregar(t, 3, 360, 90, 6);
  agregar(t, 2, 360, 90, 6);
  agregar(t, 1, 400, 100, 6);
  agregar(t, 0, 720, 110, 6);
  alargar(t, 6, 5);
}

inline int duracionMs(const Tema &t) {
  int ms = 0;
  for (int i = 0; i < t.cantidad; ++i) ms += t.notas[i].duracionMs + t.notas[i].pausaMs;
  return ms;
}

// Primeros ataques, sin tempo, timbre ni tonalidad: altura relativa y figura rítmica.
struct Apertura {
  int n;
  int8_t altura[APERTURA];
  uint8_t figura[APERTURA];
  uint8_t hueco[APERTURA];
};

inline uint8_t claseFigura(int ms, int unidad) {
  const int q = unidad ? ms * 4 / unidad : 4;
  return uint8_t(q < 3 ? 1 : q < 6 ? 2 : q < 10 ? 4 : 8);
}

inline uint8_t claseHueco(int ms) {
  return uint8_t(ms < 50 ? 0 : ms < 120 ? 1 : ms < 220 ? 2 : 3);
}

inline void abrir(const Tema &t, Apertura &a) {
  a = {};
  a.n = t.cantidad < APERTURA ? t.cantidad : APERTURA;
  if (!a.n) return;
  const int base = t.notas[0].grado;
  const int unidad = t.notas[0].duracionMs < 60 ? 60 : t.notas[0].duracionMs;
  for (int i = 0; i < a.n; ++i) {
    a.altura[i] = int8_t(t.notas[i].grado - base);
    a.figura[i] = claseFigura(t.notas[i].duracionMs, unidad);
    a.hueco[i] = claseHueco(t.notas[i].pausaMs);
  }
}

inline bool mismaApertura(const Tema &a, const Tema &b) {
  Apertura x, y;
  abrir(a, x);
  abrir(b, y);
  if (x.n != y.n || !x.n) return x.n == y.n;
  for (int i = 0; i < x.n; ++i)
    if (x.altura[i] != y.altura[i] || x.figura[i] != y.figura[i] || x.hueco[i] != y.hueco[i])
      return false;
  return true;
}

inline bool libroDistinto(const Libro &libro) {
  return !mismaApertura(libro.temas[0], libro.temas[1]) &&
         !mismaApertura(libro.temas[1], libro.temas[2]) &&
         !mismaApertura(libro.temas[0], libro.temas[2]);
}

inline void componerLibro(Libro &libro, uint64_t id) {
  const Vida::Rasgos r = Vida::generarV1(id);
  for (int intento = 0; intento <= INTENTOS; ++intento) {
    libro = {};
    libro.formato = FORMATO;
    libro.generador = GENERADOR;
    libro.id = id;
    const bool alternativa = intento == INTENTOS;
    const uint64_t mezcla = alternativa ? 0 : uint64_t(intento);
    componerAlegria(libro.temas[0], r.temas[0] + mezcla, alternativa);
    componerCuriosidad(libro.temas[1], r.temas[1] + mezcla * 3, alternativa);
    componerSerenidad(libro.temas[2], r.temas[2] + mezcla * 5, alternativa);
    if (libroDistinto(libro) || alternativa) break;
  }
  libro.crc = libro.comprobar();
}

inline int inicioFrase(const Tema &t, int frase) {
  for (int i = 0; i < t.cantidad; ++i)
    if (t.notas[i].frase == frase) return i;
  return -1;
}

inline int finFrase(const Tema &t, int frase) {
  int i = inicioFrase(t, frase);
  if (i < 0) return -1;
  while (i < t.cantidad && t.notas[i].frase == frase) ++i;
  return i;
}

inline bool insertar(Tema &t, int pos, NotaRelativa n) {
  if (t.cantidad >= MAX_NOTAS || pos < 0 || pos > t.cantidad) return false;
  for (int i = t.cantidad; i > pos; --i) t.notas[i] = t.notas[i - 1];
  t.notas[pos] = n;
  ++t.cantidad;
  return true;
}

inline bool mismoInicio(const Tema &a, const Tema &b) {
  const int fa = finFrase(a, 1), fb = finFrase(b, 1);
  if (fa <= 0 || fa != fb) return false;
  for (int i = 0; i < fa; ++i)
    if (a.notas[i].grado != b.notas[i].grado || a.notas[i].duracionMs != b.notas[i].duracionMs ||
        a.notas[i].pausaMs != b.notas[i].pausaMs)
      return false;
  return true;
}

inline bool mismaFiguraTono(const Tema &a, const Tema &b) {
  if (a.cantidad != b.cantidad) return false;
  for (int i = 0; i < a.cantidad; ++i) {
    if (acotar(a.notas[i].grado, 0, 7) != acotar(b.notas[i].grado, 0, 7)) return false;
    if (a.notas[i].duracionMs > b.notas[i].duracionMs + 12 || b.notas[i].duracionMs > a.notas[i].duracionMs + 12)
      return false;
    if (a.notas[i].pausaMs > b.notas[i].pausaMs + 12 || b.notas[i].pausaMs > a.notas[i].pausaMs + 12)
      return false;
  }
  return true;
}

inline void ornamentar(Tema &t, int variante, int giro) {
  if (variante <= 1 || variante > VARIANTES) return;
  const int respuesta = 2;
  const int cierre = t.frases;
  if (variante == 2) {
    const int a = inicioFrase(t, respuesta), b = finFrase(t, respuesta);
    if (a < 0) return;
    for (int i = b - 1; i >= a; --i) {
      NotaRelativa n = t.notas[i];
      n.duracionMs = uint16_t(acotar(n.duracionMs * 2 / 3, 60, 900));
      n.pausaMs = uint16_t(acotar(n.pausaMs, 16, 520));
      if (!insertar(t, b, n)) break;
    }
  } else if (variante == 3) {
    const int c = inicioFrase(t, cierre);
    if (c < 1) return;
    const int g = t.notas[c].grado;
    insertar(t, c, {int8_t(acotar(g + 1 + giro, 0, 7)), uint8_t(cierre), 90, 24});
    insertar(t, c, {int8_t(acotar(g - 1, 0, 7)), uint8_t(cierre), 90, 24});
  } else if (variante == 4) {
    const int a = inicioFrase(t, respuesta), b = finFrase(t, respuesta);
    int largo = a;
    for (int i = a; i >= 0 && i < b; ++i)
      if (t.notas[i].duracionMs > t.notas[largo].duracionMs) largo = i;
    if (largo < 0) return;
    const int quita = t.notas[largo].duracionMs > 120 ? 40 : 0;
    t.notas[largo].duracionMs = uint16_t(t.notas[largo].duracionMs - quita);
    t.notas[largo].pausaMs = uint16_t(acotar(t.notas[largo].pausaMs + quita, 16, 520));
  } else if (variante == 5) {
    int centro = t.cantidad / 2;
    if (t.notas[centro].frase == 1 && centro + 1 < t.cantidad) ++centro;
    t.notas[centro].duracionMs = uint16_t(acotar(t.notas[centro].duracionMs + 140, 60, 900));
    NotaRelativa &fin = t.notas[t.cantidad - 1];
    fin.duracionMs = uint16_t(acotar(fin.duracionMs - 80, 60, 900));
  } else if (variante == 6) {
    const int a = inicioFrase(t, respuesta), b = finFrase(t, respuesta);
    const int salto = giro ? -2 : 2;
    for (int i = a; i >= 0 && i < b; ++i)
      t.notas[i].grado = int8_t(acotar(t.notas[i].grado + salto, 0, 7));
  } else if (variante == 7) {
    const int c = inicioFrase(t, cierre);
    if (c < 1) return;
    const int g = t.notas[c - 1].grado;
    insertar(t, c, {int8_t(g), t.notas[c - 1].frase, 70, 18});
    insertar(t, c + 1, {int8_t(acotar(g + 1, 0, 7)), t.notas[c - 1].frase, 70, 18});
    insertar(t, c + 2, {int8_t(g), t.notas[c - 1].frase, 70, 280});
  } else if (variante == 8) {
    const int a = inicioFrase(t, cierre);
    if (a < 0) return;
    t.cantidad = uint8_t(a);
    agregar(t, 2, 180, 40, cierre);
    agregar(t, 1, 180, 40, cierre);
    agregar(t, 0, 520, 80, cierre);
  }
}

inline bool varianteLista(const Tema &base, Tema &salida, int variante, uint64_t semilla) {
  for (int giro = 0; giro < 3; ++giro) {
    salida = base;
    ornamentar(salida, variante, giro);
    if (variante == 1 || (!mismaFiguraTono(salida, base) && mismoInicio(salida, base))) return true;
    (void)semilla;
  }
  salida = base;
  return variante == 1;
}

// frasesMax 0 deja la pieza entera. 1 es el fragmento de oído. 2 alarga la niñez
// con la misma melodía, sin cambiar tempo ni notas.
inline void interpretar(const Tema &t, Melodia &m, int tonica, bool fragmento, int tempoPct = 100,
                        int curvaExtra = 0, int fuerzaPct = 100, int edadPct = 100,
                        int frasesMax = 0) {
  const int escala[] = {523, 587, 659, 784, 880, 1047, 1175, 1319};
  m.cantidad = 0;
  const int base = acotar(tonica, 0, 1);
  const int tempo = acotar(tempoPct, 85, 115);
  const int corte = frasesMax > 0 ? frasesMax : (fragmento ? 1 : 0);
  for (int i = 0; i < t.cantidad && m.cantidad < 48; ++i) {
    const NotaRelativa &n = t.notas[i];
    if (corte && n.frase > corte) break;
    const int hz = escala[acotar(base + n.grado, 0, 7)];
    const int curva = 18 + (n.grado % 3) * 8 + curvaExtra;
    const bool inicio = n.frase == 1;
    const int ritmo = acotar((inicio ? 100 : tempo) * acotar(edadPct, 100, 120) / 100, 85, 120);
    const int dur = acotar(n.duracionMs * ritmo / 100, 60, 980);
    const int pausa = acotar(n.pausaMs * ritmo / 100, 16, 620);
    const int fuerza = (dur >= 400 ? 6400 : 7800) * acotar(fuerzaPct, 70, 110) / 100;
    m.notas[m.cantidad++] = {hz - curva, hz + curva, dur, pausa, fuerza};
  }
}

inline bool piezaOido(int paso, uint32_t mezcla, int &tema, int &variante, bool &fragmento) {
  if (paso < 0 || paso > 11) return false;
  if (paso < TEMAS) {
    tema = paso;
    variante = 1;
    fragmento = false;
    return true;
  }
  int orden[9];
  for (int i = 0; i < 9; ++i) orden[i] = i;
  uint32_t s = mezcla ? mezcla : 1;
  for (int i = 8; i > 0; --i) {
    s = s * 1664525u + 1013904223u;
    const int j = int(s % uint32_t(i + 1));
    const int tmp = orden[i];
    orden[i] = orden[j];
    orden[j] = tmp;
  }
  const int pieza = orden[paso - TEMAS];
  tema = pieza / 3;
  const int cual = pieza % 3;
  variante = cual == 0 ? 2 : cual == 1 ? 5 : 8;
  fragmento = true;
  return true;
}

// Deja solo las primeras frases. Así el cierre que adorna cada variante es el
// que se escucha, y no uno que la niñez nunca llega a cantar.
inline void recortar(Tema &t, int frases) {
  if (frases <= 0 || frases >= t.frases) return;
  t.cantidad = uint8_t(finFrase(t, frases));
  t.frases = uint8_t(frases);
}

inline void interpretarVariante(const Tema &base, Melodia &m, int tonica, bool fragmento,
                                int variante, uint64_t semilla, int edadPct = 100,
                                int frasesMax = 0) {
  Tema corta = base, t;
  if (!fragmento) recortar(corta, frasesMax);
  varianteLista(corta, t, variante, semilla);
  const int tempo = variante == 8 ? 92 + int(semilla % 17) : 100;
  const int curva = variante == 4 ? 10 : 0;
  const int fuerza = variante == 2 ? 82 : 100;
  interpretar(t, m, tonica, fragmento, tempo, curva, fuerza, edadPct, frasesMax);
}

// Bloques de tres temas sin reposición. El favorito abre el bloque si no repite el anterior.
struct Turno {
  int orden[TEMAS];
  int usados = TEMAS;
  int ultimo = -1;
  int variante[TEMAS] = {1, 1, 1};
  int favorito = 0;

  void iniciar(int fav) {
    favorito = fav < 0 || fav >= TEMAS ? 0 : fav;
    usados = TEMAS;
    ultimo = -1;
    for (int i = 0; i < TEMAS; ++i) variante[i] = 1;
  }

  void armar() {
    orden[0] = favorito;
    orden[1] = (favorito + 1) % TEMAS;
    orden[2] = (favorito + 2) % TEMAS;
    if (orden[0] == ultimo) {
      const int primero = orden[1];
      orden[1] = orden[2];
      orden[2] = orden[0];
      orden[0] = primero;
    }
    usados = 0;
  }

  int siguienteTema() {
    if (usados >= TEMAS) armar();
    const int tema = orden[usados++];
    ultimo = tema;
    return tema;
  }

  int siguienteVariante(int tema) {
    if (tema < 0 || tema >= TEMAS) return 1;
    const int v = variante[tema];
    variante[tema] = v >= VARIANTES ? 1 : v + 1;
    return v;
  }
};

void pedirVariante(int variante);
int variantePedida();
void pedirFragmento(bool activo);
bool fragmentoPedido();

void iniciar(uint64_t id, bool escritura);
const Libro &libro();
bool persistido();
void informar();
}  // namespace Partituras
