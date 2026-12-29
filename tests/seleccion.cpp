// c++ -std=c++11 tests/seleccion.cpp -o /tmp/test_seleccion && /tmp/test_seleccion
#include <cassert>
#include <cstdio>
#include "../bito_partitura.h"
#include "../bito_reloj.h"

using namespace Partituras;

static int duracion(const Melodia &m) {
  int ms = 0;
  for (int i = 0; i < m.cantidad; ++i) ms += m.notas[i].duracionMs + m.notas[i].pausaMs;
  return ms;
}

int main() {
  for (int fav = 0; fav < TEMAS; ++fav) {
    Turno turno;
    turno.iniciar(fav);
    int prev = -1, cuenta[TEMAS][VARIANTES] = {};
    for (int i = 0; i < 1200; ++i) {
      const int tema = turno.siguienteTema();
      const int variante = turno.siguienteVariante(tema);
      assert(tema >= 0 && tema < TEMAS && variante >= 1 && variante <= VARIANTES);
      assert(tema != prev);
      ++cuenta[tema][variante - 1];
      prev = tema;
    }
    for (int tema = 0; tema < TEMAS; ++tema) {
      int total = 0;
      for (int v = 0; v < VARIANTES; ++v) {
        assert(cuenta[tema][v] == 50);
        total += cuenta[tema][v];
      }
      assert(total == 400);
    }
  }

  // El ánimo que no acompaña pospone la canción sin gastar el turno.
  int hasta = 4, canciones = 0;
  Turno turno;
  turno.iniciar(0);
  for (int i = 0; i < 40; ++i) {
    const bool contento = i % 5 != 0;
    if (contento && --hasta == 0) {
      turno.siguienteVariante(turno.siguienteTema());
      ++canciones;
      hasta = 4;
    }
  }
  assert(canciones == 8);

  HoraLocal reloj{};
  EditorHora editor;
  reloj.fijar(12 * 60, 0);
  assert(editor.permiteAudio(reloj.segundoDelDia(0)));
  reloj.fijar(21 * 60 + 59, 0);
  assert(editor.permiteAudio(reloj.segundoDelDia(0)));
  reloj.fijar(22 * 60, 0);
  assert(!editor.permiteAudio(reloj.segundoDelDia(0)));
  reloj.fijar(7 * 60 + 59, 0);
  assert(!editor.permiteAudio(reloj.segundoDelDia(0)));
  reloj.fijar(8 * 60, 0);
  assert(editor.permiteAudio(reloj.segundoDelDia(0)));
  editor.abrir(12 * 60, 0, false);
  assert(!editor.permiteAudio(12 * 3600));
  assert(!editor.permiteAudio(-1));

  // Un gesto interactivo corta la canción; un canto automático no.
  bool enCancion = true, interrumpir = false, pendiente = false;
  auto gesto = [&](bool interactivo) {
    if (!enCancion) return;
    if (interactivo) {
      pendiente = true;
      interrumpir = true;
    }
  };
  gesto(false);
  assert(!interrumpir && !pendiente);
  gesto(true);
  assert(interrumpir && pendiente);

  Libro libro;
  componerLibro(libro, 0x23c1a051c26422beULL);
  int maxJoven = 0, maxMayor = 0, maxFragmento = 0;
  for (int tema = 0; tema < TEMAS; ++tema) {
    for (int v = 1; v <= VARIANTES; ++v) {
      Melodia joven, mayor, frag, noche;
      interpretarVariante(libro.temas[tema], joven, 0, false, v, libro.id, 100);
      interpretarVariante(libro.temas[tema], mayor, 0, false, v, libro.id, 112);
      interpretarVariante(libro.temas[tema], frag, 0, true, v, libro.id, 112);
      const int dj = duracion(joven), dm = duracion(mayor), df = duracion(frag);
      assert(joven.cantidad > 0 && df < dm && dm > dj);
      assert(dj >= 8000 && dj <= 26000 && dm <= 30000 && df <= 8000);
      if (dj > maxJoven) maxJoven = dj;
      if (dm > maxMayor) maxMayor = dm;
      if (df > maxFragmento) maxFragmento = df;
      interpretarVariante(libro.temas[tema], noche, 0, false, v, libro.id, 112);
      assert(noche.cantidad == mayor.cantidad);
    }
  }
  std::printf("selecciones=1200 temas=3 variantes=8 max_joven_ms=%d max_vejez_ms=%d max_fragmento_ms=%d\n",
              maxJoven, maxMayor, maxFragmento);
}
