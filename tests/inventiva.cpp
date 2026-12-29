// c++ -std=c++11 tests/inventiva.cpp -o build/test_inventiva && build/test_inventiva
#include <cassert>
#include <cstdio>
#include <set>
#include "../bito_inventiva.h"

int main() {
  using namespace Inventiva;
  std::set<uint32_t> huellas;
  int vecinasMin = 100, vecinasSuma = 0, total = 0, msMin = 1 << 30, msMax = 0, intentosMax = 0;
  Taller taller;
  Azar az{77};
  for (int i = 0; i < 1200; ++i) {
    const bool ninez = i % 3 == 0, vejez = i % 3 == 2, calma = (i / 3) % 4 == 0;
    const Estilo e = elegirEstilo(az, ninez, vejez, calma);
    taller.empezar(uint32_t(i) * 2654435761u + 1, e);
    int intentos = 0;
    while (!taller.lista()) {
      taller.avanzar();
      assert(++intentos < 20000);
    }
    if (intentos > intentosMax) intentosMax = intentos;
    const Pieza p = taller.mejor;
    const Armonia &h = e.menor ? MENOR : MAYOR;
    const int compas = e.compas * 2;

    int anterior = -1, pasos = 0, vecinas = 0;
    for (const char *c = e.forma; *c; ++c) {
      const Frase &f = p.de(*c);
      int corcheas = 0;
      for (int n = 0; n < f.cantidad; ++n) {
        assert(f.notas[n].grado < GRADOS);
        if (corcheas == compas)
          assert(contiene(*c == 'a' ? h.reposo : h.tension, f.notas[n].grado));
        corcheas += f.notas[n].corcheas;
        if (anterior >= 0) {
          ++pasos;
          const int d = int(f.notas[n].grado) - anterior;
          vecinas += d >= -1 && d <= 1;
        }
        anterior = f.notas[n].grado;
      }
      assert(corcheas == compas * 2);  // dos compases exactos por frase
      assert(contiene(*c == 'B' ? h.contraste : h.reposo, f.notas[0].grado));
      assert(contiene(*c == 'a' ? h.tonica : h.tension, f.notas[f.cantidad - 1].grado));
    }
    assert(contiene(h.tonica, anterior));  // termina en reposo
    for (int n = 0; n < 2; ++n) assert(p.respuesta.notas[n].grado == p.pregunta.notas[n].grado);
    assert(cumbre(p.contraste) > cumbre(p.pregunta));
    const int pct = 100 * vecinas / pasos;
    if (pct < vecinasMin) vecinasMin = pct;
    vecinasSuma += pct;

    Melodia m;
    taller.entregar(m);
    assert(m.cantidad >= 16 && m.cantidad <= 48);
    int ms = 0, esperadas = 0;
    for (const char *c = e.forma; *c; ++c) esperadas += p.de(*c).cantidad;
    assert(m.cantidad == esperadas);  // ninguna pieza queda cortada
    for (int n = 0; n < m.cantidad; ++n) {
      assert(m.notas[n].duracionMs >= 60 && m.notas[n].pausaMs >= 16);
      ms += m.notas[n].duracionMs + m.notas[n].pausaMs;
    }
    if (ms < msMin) msMin = ms;
    if (ms > msMax) msMax = ms;
    assert(ms < 40000);
    huellas.insert(huella(p));
    ++total;
  }
  std::printf("INVENTIVA_OK piezas=%d comienzos_distintos=%d vecinas_min=%d vecinas_media=%d ms=%d..%d intentos_max=%d\n",
              total, int(huellas.size()), vecinasMin, vecinasSuma / total, msMin, msMax, intentosMax);
  assert(vecinasMin >= 55 && vecinasSuma / total >= 75);
}
