// c++ -std=c++11 tests/mensajes.cpp -o build/test_mensajes && build/test_mensajes
#include <cassert>
#include <initializer_list>
#include "../bito_mensajes.h"

static int intervalos = 0;

static uint32_t azar(uint32_t minimo, uint32_t maximo) {
  static uint32_t semilla = 19;
  if (minimo == BITO_MENSAJE_MIN_MS) ++intervalos;
  semilla = semilla * 1664525u + 1013904223u;
  return minimo + semilla % (maximo - minimo + 1);
}

int main() {
  assert(!plazoCumplido(UINT32_MAX - 100, 20));
  assert(!plazoCumplido(19, 20));
  assert(plazoCumplido(20, 20));
  assert(plazoCumplido(30, UINT32_MAX - 10));
  if (!BITO_FAST_TEST) {
    assert(BITO_MENSAJE_MIN_MS == 15u * 60000 && BITO_MENSAJE_MAX_MS == 30u * 60000);
    assert(BITO_MENSAJE_MS == 45000);
    assert(BITO_CANTO_MIN_MS == 6u * 60000 && BITO_CANTO_MAX_MS == 12u * 60000);
  }
  LineaMensaje linea;
  assert(linea.preparar("áéíóú ÁÉÍÓÚ"));
  assert(linea.preparar("ñÑ ¿? ¡! üÜ…"));
  assert(!linea.preparar("Esta frase es demasiado larga para entrar en un cartel."));
  for (const auto &frase : FRASES) {
    assert(linea.preparar(frase.texto));
    int cursor = linea.x;
    for (int i = 0; i < linea.cantidad; ++i) {
      const auto &g = *linea.letras[i];
      const int margen = BITO_CARTEL_ANCHO / 2 - BITO_CARTEL_MARGEN;
      assert(cursor + g.x >= BITO_CENTER_X - margen);
      assert(cursor + g.x + g.ancho <= BITO_CENTER_X + margen);
      assert(linea.base + g.y >= 3);
      assert(linea.base + g.y + g.alto <= BITO_CARTEL_ALTO - 3);
      assert(size_t(g.offset) + (g.ancho * g.alto + 3) / 4 <= sizeof(PIXELES_BITO));
      cursor += g.avance;
    }
  }

  Mensajes m;
  uint32_t ahora = UINT32_MAX - 100;
  m.programar(ahora, azar);
  const Frase *anteriores[3] = {};
  int pedidos = 0;
  for (int i = 0; i < 400; ++i) {
    const Emocion emocion = Emocion(i % EMOCION_CANTIDAD);
    assert(m.espera >= BITO_MENSAJE_MIN_MS && m.espera <= BITO_MENSAJE_MAX_MS);
    ahora += m.espera;
    m.actualizar(ahora - 1, emocion, false, azar);
    m.actualizar(ahora, emocion, true, azar);
    assert(!m.actual && intervalos == i + 1);
    ahora += 350;
    m.actualizar(ahora, emocion, false, azar);
    const Frase *f = m.actual;
    assert(f);
    if (esPedido(*f)) ++pedidos;
    assert(f->contexto != SOLO_CON_SUENO && f->contexto != SOLO_BATERIA &&
           f->contexto != SOLO_HAMBRE && f->contexto != SOLO_CANCION);
    for (auto previa : anteriores) assert(previa != f);
    anteriores[i % 3] = f;
    if (emocion != CONTENTO && emocion != MUY_CONTENTO) assert(f->contexto != SOLO_ALEGRE);
    ahora += BITO_MENSAJE_MS;
    m.actualizar(ahora - 1, emocion, true, azar);
    assert(m.actual == f);
    m.actualizar(ahora, emocion, true, azar);
    assert(!m.actual && m.desde == ahora && intervalos == i + 2);
  }
  assert(pedidos > 0 && pedidos < 400);

  for (int i = 0; i < 3; ++i) {
    ahora += m.espera;
    m.actualizar(ahora - 1, CONTENTO, false, azar, true);
    assert(!m.actual);
    m.actualizar(ahora, CONTENTO, false, azar, true);
    assert(m.actual && (m.actual->contexto == SOLO_CON_SUENO) == (i == 0));
    ahora += BITO_MENSAJE_MS;
    m.actualizar(ahora, CONTENTO, false, azar, true);
  }

  Mensajes sinPedido;
  ahora += 1000;
  sinPedido.programar(ahora, azar);
  ahora += sinPedido.espera;
  sinPedido.actualizar(ahora, CONTENTO, false, azar, false, false, Vida::JUVENTUD, 0,
                       false, false, false);
  assert(sinPedido.actual && !esPedido(*sinPedido.actual));

  Mensajes baja;
  baja.programar(ahora, azar);
  ahora += baja.espera;
  baja.actualizar(ahora, CONTENTO, false, azar, true, true);
  assert(baja.actual && baja.actual->contexto == SOLO_BATERIA);

  Mensajes hambre;
  hambre.programar(ahora, azar);
  ahora += hambre.espera;
  hambre.actualizar(ahora, CONTENTO, false, azar, false, false, Vida::JUVENTUD, 0, true);
  assert(hambre.actual && hambre.actual->contexto == SOLO_HAMBRE);

  // «Canté una canción» solo si cantó hace poco. La fruta se avisa al comer, nunca por sorteo.
  bool vioCancion = false;
  for (int i = 0; i < 200; ++i) {
    Mensajes recuerdo;
    recuerdo.programar(ahora, azar);
    ahora += recuerdo.espera;
    const bool recien = i & 1;
    recuerdo.actualizar(ahora, CONTENTO, false, azar, false, false, Vida::JUVENTUD, 0, false, recien);
    assert(recuerdo.actual);
    if (recuerdo.actual->contexto == SOLO_CANCION) assert(recien);
    vioCancion |= recuerdo.actual->contexto == SOLO_CANCION;
    ahora += BITO_MENSAJE_MS;
  }
  assert(vioCancion);
  for (const Frase &f : FRASES) assert(strcmp(f.texto, FRASE_FRUTA.texto) && !strstr(f.texto, "paseo"));
  assert(linea.preparar(FRASE_FRUTA.texto) && linea.preparar(FRASE_HAMBRE.texto));
  assert(linea.preparar(FRASE_UNA.texto) && linea.preparar(FRASE_DOS.texto));
  assert(linea.preparar(FRASE_TRES.texto) && linea.preparar(FRASE_LINDA.texto));

  bool vioNinez = false;
  for (int i = 0; i < 40 && !vioNinez; ++i) {
    Mensajes ninez;
    ninez.programar(ahora, azar);
    ahora += ninez.espera;
    ninez.actualizar(ahora, CONTENTO, false, azar, false, false, Vida::NINEZ, 0,
                     false, false, false);
    assert(ninez.actual);
    vioNinez = ninez.actual->vocabulario == PRIMERAS;
    ahora += BITO_MENSAJE_MS;
  }
  assert(vioNinez);

  // Los carteles del baño entran enteros y duran lo pedido.
  for (const Frase *f : {&FRASE_OCUPADO, &FRASE_YA_VOY, &FRASE_MANOS}) assert(linea.preparar(f->texto));
  assert(linea.preparar("Fui al baño", 146 + 2 * BITO_CARTEL_MARGEN - 12));
  Mensajes corto;
  corto.programar(0, azar);
  assert(corto.pedirExacta(FRASE_OCUPADO, 1000, false, 4000));
  corto.actualizar(4999, CONTENTO, true, azar);
  assert(corto.actual == &FRASE_OCUPADO);
  corto.actualizar(5000, CONTENTO, true, azar);
  assert(!corto.actual);
}
