// c++ -std=c++11 tests/inventiva.cpp -o build/test_inventiva && build/test_inventiva
#include <cassert>
#include <cstdio>
#include <set>
#include "../bito_inventiva.h"

int main() {
  using namespace Inventiva;
  std::set<uint32_t> huellas;
  int suma = 0, total = 0, msMin = 1 << 30, msMax = 0, intentosMax = 0, intentosUtil = 0, con = 0, propias = 0;
  int cuenta[6] = {};
  Taller taller;
  Azar az{77};
  for (int i = 0; i < 1200; ++i) {
    const Estilo e = elegirEstilo(az, i % 3 == 0, i % 3 == 2, (i / 3) % 4 == 0);
    taller.empezar(uint32_t(i) * 2654435761u + 1, e);
    int intentos = 0;
    while (!taller.lista()) {
      taller.avanzar();
      ++intentos;
      if (!taller.sirve() && intentos > intentosUtil) intentosUtil = intentos;
      assert(intentos < 20000);
    }
    if (intentos > intentosMax) intentosMax = intentos;
    const Pieza p = taller.mejor;
    const int tramo = e.compas == 3 ? 6 : 4, tonica = e.menor ? 5 : 0;

    int pasos = 0, vecinas = 0;
    const Nota *previa = nullptr;
    bool ajena = false;
    for (const char *c = e.forma; *c; ++c) {
      const Frase &f = p.de(*c);
      int pos = 0;
      for (int n = 0; n < f.cantidad; ++n) {
        const Nota &x = f.notas[n];
        const Acorde &a = ACORDES[p.acordes(*c).f[pos / tramo]];
        assert(x.grado < GRADOS);
        if (pos % tramo == 0) assert(esDelAcorde(a, x.grado));  // tiempo fuerte
        // Todo sostenido resuelve medio tono arriba, dentro de la frase.
        if (x.alza) assert(n + 1 < f.cantidad && altura(f.notas[n + 1]) - altura(x) == 1);
        if (n) assert(abs(altura(x) - altura(f.notas[n - 1])) != 6);  // sin tritonos
        ajena |= x.grado % 7 == 3 || x.grado % 7 == 6;
        pos += x.corcheas;
        if (previa) {
          ++pasos;
          vecinas += abs(int(x.grado) - int(previa->grado)) <= 1;
        }
        previa = &x;
      }
      assert(pos == tramo * 4);
      if (*c == 'a') assert(previa->grado % 7 == tonica && !previa->alza);
      else assert(esDelAcorde(ACORDES[p.acordes(*c).f[3]], previa->grado) && !previa->alza);
    }
    assert(previa->grado % 7 == tonica);
    for (int n = 0; n < 2; ++n) assert(altura(p.respuesta.notas[n]) == altura(p.pregunta.notas[n]));
    assert(cumbre(p.contraste) > cumbre(p.pregunta));
    const int pct = 100 * vecinas / pasos, s = sostenidos(p);
    assert(pct >= 40);
    suma += pct;
    con += s > 0;
    propias += ajena;
    ++cuenta[s > 5 ? 5 : s];

    const int esperadas = notasDe(e, p);
    Melodia m;
    taller.entregar(m);
    assert(m.cantidad == esperadas && m.cantidad >= 16 && m.cantidad <= NOTAS_MAX);
    int ms = 0;
    for (int n = 0; n < m.cantidad; ++n) {
      assert(m.notas[n].duracionMs >= 60 && m.notas[n].pausaMs >= 16);
      assert(m.notas[n].inicioHz > 400 && m.notas[n].finHz < 1700);
      ms += m.notas[n].duracionMs + m.notas[n].pausaMs;
    }
    if (ms < msMin) msMin = ms;
    if (ms > msMax) msMax = ms;
    assert(ms < 40000);
    huellas.insert(huella(p));
    ++total;
  }
  std::printf("INVENTIVA_OK piezas=%d distintas=%d vecinas=%d con_sostenidos=%d con_fa_o_si=%d ms=%d..%d "
              "intentos=%d utiles=%d sostenidos:%d,%d,%d,%d,%d,%d\n",
              total, int(huellas.size()), suma / total, con, propias, msMin, msMax, intentosMax, intentosUtil,
              cuenta[0], cuenta[1], cuenta[2], cuenta[3], cuenta[4], cuenta[5]);
  assert(con * 100 >= total * 85 && propias * 100 >= total * 95);
  assert(suma / total >= 60 && suma / total <= 80);
}
