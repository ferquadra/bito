// c++ -std=c++11 tests/canto.cpp -o build/test_canto && build/test_canto
#include <cassert>
#include <cstdlib>
#include "../bito_canto.h"

int main() {
  Sintetizador voz;
  voz.iniciar();
  for (int tipo = 0; tipo < SIN_CANTO; ++tipo) {
    for (uint32_t semilla = 0; semilla < 200; ++semilla) {
      Melodia m;
      m.componer(Canto(tipo), semilla);
      if (esTema(Canto(tipo)) || tipo == INVENTADA) {
        assert(m.cantidad == 0);
        continue;
      }
      if (tipo == TRUENO) {
        // Rueda hacia abajo y se apaga. Suave frente a los trinos.
        assert(m.cantidad == 4);
        for (int j = 0; j < m.cantidad; ++j) {
          assert(m.notas[j].finHz < m.notas[j].inicioHz && m.notas[j].finHz > 120);
          assert(m.notas[j].amplitud <= 6600 && (!j || m.notas[j].amplitud < m.notas[j - 1].amplitud));
        }
        continue;
      }
      if (tipo == AVISO_MACETA) {
        assert(m.cantidad == 5);
        int anterior = 0;
        for (int j = 0; j < m.cantidad; ++j) {
          const int tono = (m.notas[j].inicioHz + m.notas[j].finHz) / 2;
          assert(!j || tono > anterior);
          anterior = tono;
        }
        continue;
      }
      if (tipo >= ESTRELLA_1 && tipo <= ESTRELLA_3) {
        // Cada estrella suena más aguda que la anterior.
        static int previa = 0;
        const int hz = m.notas[0].inicioHz;
        assert(m.cantidad == (tipo == ESTRELLA_3 ? 2 : 1) && hz > 600 && m.notas[m.cantidad - 1].finHz < 1700);
        if (!semilla) {
          assert(tipo == ESTRELLA_1 || hz > previa + 150);
          previa = hz;
        }
        continue;
      }
      if (tipo >= GOLPECITO) {
        const bool motivo = tipo == PRIMER_MOTIVO;
        assert(m.cantidad == (motivo ? 4 : tipo == GOLPECITO ? 1 : 3));
        Melodia cancion;
        cancion.componer(CANCION, semilla);
        for (int j = 0; j < m.cantidad; ++j) {
          const auto &n = m.notas[j];
          const auto &base = cancion.notas[j];
          assert(n.amplitud == (motivo ? 6100 : 3200));
          assert(n.duracionMs > 60 && n.pausaMs >= 60);
          assert(voz.muestra(n, 0) == 0);
          assert(voz.muestra(n, n.duracionMs * Sintetizador::POR_MS - 1) == 0);
          if (motivo) assert(abs(n.inicioHz + n.finHz - base.inicioHz - base.finHz) <= 12);
        }
        continue;
      }
      const bool larga = tipo == CANCION;
      assert(larga ? m.cantidad == 48 : (m.cantidad >= 2 && m.cantidad <= 6));
      int totalMs = 0;
      if (tipo == CHIRP_HAPPY) assert(m.cantidad >= 3);
      if (tipo == CHIRP_CURIOUS) assert(m.cantidad == 2);
      if (tipo == CHIRP_AFFECTION) assert(m.cantidad <= 3);
      int anterior = 0;
      for (int j = 0; j < m.cantidad; ++j) {
        const NotaBito &n = m.notas[j];
        totalMs += n.duracionMs + n.pausaMs;
        assert(n.duracionMs >= 60 && n.duracionMs <= (larga ? 670 : 220));
        assert(n.pausaMs >= 20 && n.pausaMs <= (larga ? 420 : 100));
        const int tono = (n.inicioHz + n.finHz) / 2;
        assert(tono >= 515 && tono <= 1326);
        if (j && (tipo == CHIRP_HAPPY || tipo == CHIRP_CURIOUS)) assert(tono > anterior);
        if (j && tipo == CHIRP_SAD) assert(tono < anterior);
        anterior = tono;

        const int muestras = n.duracionMs * Sintetizador::POR_MS;
        int pico = 0;
        for (int i = 0; i < muestras + n.pausaMs * Sintetizador::POR_MS; ++i) {
          const int amplitud = abs(voz.muestra(n, i));
          if (i == 0 || i >= muestras - 1) assert(amplitud == 0);
          if (amplitud > pico) pico = amplitud;
        }
        assert(pico > 4800 && pico <= 11000);
      }
      if (larga) assert(totalMs == 15000);
    }
  }
}
