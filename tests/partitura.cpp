// c++ -std=c++11 tests/partitura.cpp -o build/test_partitura && build/test_partitura
#include <cassert>
#include <cmath>
#include <cstring>
#include "../bito_partitura.h"

static void intervalos(const Melodia &m, int *out, int n) {
  for (int i = 1; i < n; ++i)
    out[i - 1] = (m.notas[i].inicioHz + m.notas[i].finHz) / 2 -
                 (m.notas[i - 1].inicioHz + m.notas[i - 1].finHz) / 2;
}

static bool mismaFigura(const Melodia &a, const Melodia &b) {
  if (a.cantidad != b.cantidad) return false;
  int ia[48], ib[48];
  intervalos(a, ia, a.cantidad);
  intervalos(b, ib, b.cantidad);
  for (int i = 0; i < a.cantidad - 1; ++i)
    if (std::abs(ia[i] - ib[i]) > 18) return false;
  return true;
}

int main() {
  using namespace Partituras;
  Libro uno, otra;
  componerLibro(uno, 0x23c1a051c26422beULL);
  componerLibro(otra, 0x23c1a051c26422beULL);
  assert(uno.valida() && !memcmp(&uno, &otra, sizeof(uno)));

  Melodia cancion;
  cancion.componer(CANCION, uint32_t(Vida::generarV1(uno.id).temas[0]));
  Melodia temas[TEMAS], fragmento;
  for (int i = 0; i < TEMAS; ++i) {
    const Tema &t = uno.temas[i];
    const int ms = duracionMs(t);
    assert(t.cantidad >= 16 && t.cantidad <= 48 && t.frases >= 6);
    if (i == 0) assert(ms >= 12000 && ms <= 18000);
    else if (i == 1) assert(ms >= 10000 && ms <= 15000);
    else assert(ms >= 15000 && ms <= 22000);
    interpretar(t, temas[i], 0, false);
    interpretar(t, fragmento, 0, true);
    Melodia ninez;
    interpretar(t, ninez, 0, false, 100, 0, 100, 100, 2);
    int msUno = 0, msDos = 0;
    for (int j = 0; j < fragmento.cantidad; ++j)
      msUno += fragmento.notas[j].duracionMs + fragmento.notas[j].pausaMs;
    for (int j = 0; j < ninez.cantidad; ++j)
      msDos += ninez.notas[j].duracionMs + ninez.notas[j].pausaMs;
    assert(temas[i].cantidad == t.cantidad);
    assert(fragmento.cantidad >= 3 && fragmento.cantidad < t.cantidad);
    assert(ninez.cantidad > fragmento.cantidad && ninez.cantidad < t.cantidad);
    assert(msDos >= msUno * 2);
    assert(!mismaFigura(temas[i], cancion));
    for (int j = 0; j < temas[i].cantidad; ++j) {
      const NotaBito &n = temas[i].notas[j];
      const int tono = (n.inicioHz + n.finHz) / 2;
      assert(n.duracionMs >= 60 && n.pausaMs >= 16 && tono >= 500 && tono <= 1340);
    }
  }
  assert(!mismaFigura(temas[0], temas[1]));
  assert(!mismaFigura(temas[1], temas[2]));
  assert(!mismaFigura(temas[0], temas[2]));
  assert(uno.temas[0].notas[0].grado < uno.temas[0].notas[1].grado);
  assert(uno.temas[0].notas[1].grado < uno.temas[0].notas[2].grado);
  assert(uno.temas[0].notas[3].duracionMs >= 400);
  assert(uno.temas[1].notas[1].grado - uno.temas[1].notas[0].grado >= 4);
  assert(uno.temas[1].notas[1].pausaMs >= 220);
  assert(uno.temas[2].notas[0].duracionMs >= 600);
  assert(uno.temas[2].notas[1].grado == uno.temas[2].notas[0].grado - 1);
  assert(uno.generador == GENERADOR && libroDistinto(uno));
  assert(uno.temas[0].notas[0].frase == 1 && uno.temas[0].notas[uno.temas[0].cantidad - 1].frase == uno.temas[0].frases);
  Libro viejo = uno;
  viejo.generador = 1;
  viejo.crc = viejo.comprobar();
  assert(!viejo.valida());
  Tema altA, altB, altC;
  componerAlegria(altA, 9, true);
  componerCuriosidad(altB, 9, true);
  componerSerenidad(altC, 9, true);
  assert(altA.cantidad && altB.cantidad && altC.cantidad);
  assert(!mismaApertura(altA, altB) && !mismaApertura(altB, altC) && !mismaApertura(altA, altC));
  Tema copia = uno.temas[0];
  assert(mismaApertura(copia, uno.temas[0]));

  int distintos = 0;
  for (uint64_t id = 1; id <= 256; ++id) {
    Libro libro;
    componerLibro(libro, id);
    assert(libro.valida() && libro.id == id && libroDistinto(libro));
    const int da = duracionMs(libro.temas[0]), db = duracionMs(libro.temas[1]), dc = duracionMs(libro.temas[2]);
    assert(da >= 12000 && da <= 18000 && db >= 10000 && db <= 15000 && dc >= 15000 && dc <= 22000);
    Libro copia = libro;
    reinterpret_cast<uint8_t *>(&copia)[20] ^= 1;
    assert(!copia.valida());
    Melodia a, b;
    interpretar(libro.temas[0], a, 0, false);
    interpretar(uno.temas[0], b, 0, false);
    if (memcmp(a.notas, b.notas, sizeof(a.notas))) ++distintos;
    for (int t = 0; t < TEMAS; ++t) {
      Melodia m;
      interpretar(libro.temas[t], m, 1, false);
      m.aplicarVoz(94, -6);
      m.aplicarVoz(106, 6);
      for (int j = 0; j < m.cantidad; ++j)
        assert(m.notas[j].duracionMs >= 40 && m.notas[j].inicioHz > 0 && m.notas[j].finHz < 1600);
    }
  }
  assert(distintos > 200);

  Turno turno;
  turno.iniciar(1);
  int vistos[TEMAS] = {}, prev = -1, cuenta = 0;
  int rotacion[TEMAS] = {};
  for (int i = 0; i < 1200; ++i) {
    const int tema = turno.siguienteTema();
    const int variante = turno.siguienteVariante(tema);
    assert(tema >= 0 && tema < TEMAS && tema != prev);
    assert(variante == rotacion[tema] % VARIANTES + 1);
    ++rotacion[tema];
    ++vistos[tema];
    if (i % TEMAS == 0) assert(i == 0 ? tema == 1 : tema != prev);
    prev = tema;
    ++cuenta;
  }
  assert(cuenta == 1200 && vistos[0] == 400 && vistos[1] == 400 && vistos[2] == 400);

  Melodia joven, mayor;
  interpretarVariante(uno.temas[0], joven, 0, false, 1, uno.id, 100);
  interpretarVariante(uno.temas[0], mayor, 0, false, 1, uno.id, 112);
  assert(joven.cantidad == mayor.cantidad);
  int tj = 0, tm = 0;
  for (int i = 0; i < joven.cantidad; ++i) {
    tj += joven.notas[i].duracionMs + joven.notas[i].pausaMs;
    tm += mayor.notas[i].duracionMs + mayor.notas[i].pausaMs;
    assert(joven.notas[i].inicioHz == mayor.notas[i].inicioHz);
  }
  assert(tm > tj);

  int temasOido[9] = {}, varsOido[9] = {};
  for (int paso = 0; paso < 3; ++paso) {
    int tema = -1, variante = 0;
    bool fragmento = true;
    assert(piezaOido(paso, 99, tema, variante, fragmento));
    assert(tema == paso && variante == 1 && !fragmento);
  }
  for (int paso = 3; paso < 12; ++paso) {
    int tema = -1, variante = 0;
    bool fragmento = false;
    assert(piezaOido(paso, 99, tema, variante, fragmento) && fragmento);
    ++temasOido[tema];
    varsOido[paso - 3] = variante;
    assert(variante == 2 || variante == 5 || variante == 8);
  }
  assert(temasOido[0] == 3 && temasOido[1] == 3 && temasOido[2] == 3);
  int temasOtra[9] = {};
  bool distinto = false;
  for (int paso = 3; paso < 12; ++paso) {
    int tema = -1, variante = 0;
    bool fragmento = false;
    piezaOido(paso, 12345, tema, variante, fragmento);
    if (variante != varsOido[paso - 3]) distinto = true;
    ++temasOtra[tema];
  }
  assert(temasOtra[0] == 3 && temasOtra[1] == 3 && temasOtra[2] == 3 && distinto);

  for (uint64_t id = 1; id <= 64; ++id) {
    Libro libro;
    componerLibro(libro, id);
    for (int tema = 0; tema < TEMAS; ++tema) {
      Tema vars[VARIANTES];
      for (int v = 1; v <= VARIANTES; ++v) {
        assert(varianteLista(libro.temas[tema], vars[v - 1], v, libro.id + uint64_t(v)));
        assert(mismoInicio(libro.temas[tema], vars[v - 1]));
        assert(vars[v - 1].cantidad >= libro.temas[tema].cantidad - 8);
        assert(vars[v - 1].cantidad <= MAX_NOTAS);
        Melodia m;
        interpretarVariante(libro.temas[tema], m, 0, false, v, libro.id);
        assert(m.cantidad == vars[v - 1].cantidad);
        for (int n = 0; n < m.cantidad; ++n)
          assert(m.notas[n].duracionMs >= 60 && m.notas[n].inicioHz > 0 && m.notas[n].finHz < 1600);
      }
      assert(mismaFiguraTono(vars[0], libro.temas[tema]));
      for (int a = 0; a < VARIANTES; ++a)
        for (int b = a + 1; b < VARIANTES; ++b)
          assert(!mismaFiguraTono(vars[a], vars[b]));
    }
  }

  Melodia vieja, nueva;
  vieja.componer(CANCION, 7);
  nueva.componer(CANCION, 7);
  assert(vieja.cantidad == 48 && !memcmp(vieja.notas, nueva.notas, sizeof(vieja.notas)));
  int total = 0;
  for (int i = 0; i < vieja.cantidad; ++i) total += vieja.notas[i].duracionMs + vieja.notas[i].pausaMs;
  assert(total == 15000);

  // En la niñez las ocho variantes de cada tema se distinguen entre sí, terminan
  // en la última frase que se canta y conservan el comienzo del tema.
  for (uint64_t id = 1; id <= 400; ++id) {
    Libro libro;
    componerLibro(libro, id * 7919);
    const Vida::Rasgos rasgos = Vida::generarV1(libro.id);
    const uint64_t *semillas = rasgos.temas;
    for (int tema = 0; tema < TEMAS; ++tema) {
      Melodia v[VARIANTES + 1];
      for (int i = 1; i <= VARIANTES; ++i) {
        interpretarVariante(libro.temas[tema], v[i], 0, false, i, semillas[tema], 100,
                            BITO_CANCION_FRASES_NINEZ);
        assert(v[i].cantidad >= 8 && v[i].notas[0].inicioHz == v[1].notas[0].inicioHz - (i == 4 ? 10 : 0));
        for (int j = 1; j < i; ++j) {
          bool igual = v[i].cantidad == v[j].cantidad;
          for (int k = 0; igual && k < v[i].cantidad; ++k)
            igual = v[i].notas[k].inicioHz == v[j].notas[k].inicioHz &&
                    v[i].notas[k].duracionMs == v[j].notas[k].duracionMs &&
                    v[i].notas[k].pausaMs == v[j].notas[k].pausaMs;
          assert(!igual);
        }
      }
    }
  }
}
