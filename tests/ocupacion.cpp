#include <cassert>
#include <cstring>
#include "../bito_ocupacion.h"

using namespace Ocupacion;

static uint32_t semilla = 77;
static uint32_t azar(uint32_t a, uint32_t b) {
  semilla = semilla * 1664525u + 1013904223u;
  return a + (semilla >> 8) % (b - a + 1);
}

int main() {
  // Dos horas libres, cruzando millis(): se mueve, no sale del tope y no salta.
  Estado e;
  uint32_t t = UINT32_MAX - 600000, haciendo = 0, total = 0, ultimoLugar = t, mayorQuieto = 0;
  int izquierda = 0, derecha = 0, acciones[ACCIONES] = {};
  float previo = 0;
  Accion antes = NADA;
  for (int i = 0; i < 180000; ++i) {
    t += 40;
    e.actualizar(t, true, false, 52.f, azar);
    assert(fabsf(e.x) <= 52.01f && fabsf(e.x - previo) < 1.6f);
    if (fabsf(e.x - previo) > 0.01f) {
      if (t - ultimoLugar > mayorQuieto) mayorQuieto = t - ultimoLugar;
      ultimoLugar = t;
    }
    previo = e.x;
    izquierda += e.x < -20;
    derecha += e.x > 20;
    if (e.accion != antes && e.accion != NADA) ++acciones[e.accion];
    antes = e.accion;
    haciendo += e.ocupado();
    ++total;
  }
  assert(izquierda > total / 10 && derecha > total / 10);
  for (int a = CAMINA; a < ACCIONES; ++a) assert(acciones[a] > 2);
  assert(haciendo * 100 / total > 50 && haciendo * 100 / total < 88);
  assert(mayorQuieto < 240000);

  // Cuando lo llama una escena vuelve al centro en pocos segundos.
  e.x = 52.f;
  e.irAlCentro();
  for (int i = 0; i < 75; ++i) e.actualizar(t += 40, false, false, 52.f, azar);
  assert(e.centrado());
  // Con la planta no camina, pero se entretiene.
  int cositas = 0;
  for (int i = 0; i < 9000; ++i) {
    e.actualizar(t += 40, true, true, 52.f, azar);
    assert(fabsf(e.x) < 1.f);
    cositas += e.accion != NADA;
  }
  assert(cositas > 1000);
  // Un contacto lo deja donde está.
  e.pasear(t, 52.f, azar);
  for (int i = 0; i < 20; ++i) e.actualizar(t += 40, true, false, 52.f, azar);
  const float lugar = e.x;
  e.frenar(t, azar);
  for (int i = 0; i < 50; ++i) e.actualizar(t += 40, false, false, 52.f, azar);
  assert(e.x == lugar && !e.ocupado());

  // Lee quince minutos, pasa páginas y hace pausas. Después lo guarda solo.
  uint8_t tapa = 255;
  for (int libro = 0; libro < 4; ++libro) {
    e.abrirLibro(t, azar);
    assert(e.tapa != tapa && e.tapa < TAPAS);
    tapa = e.tapa;
    const uint32_t desde = t;
    int pausas = 0;
    bool enPausa = false;
    while (!e.leer(t += 40, azar)) {
      e.actualizar(t, true, false, 52.f, azar);
      assert(e.abierto(t) >= 0.f && e.abierto(t) <= 1.f && e.leyendo());
      if ((e.pausa != LEYENDO) != enPausa) pausas += enPausa = !enPausa;
    }
    assert(e.terminado && !e.leyendo());
    assert(t - desde >= BITO_LIBRO_MS && t - desde < BITO_LIBRO_MS + 3000);
    assert(BITO_FAST_TEST || (BITO_LIBRO_MS == 900000 && e.paginas > 18 && pausas > 7));
  }
  // Si lo tocan lo guarda enseguida y no cuenta como terminado.
  e.abrirLibro(t, azar);
  for (int i = 0; i < 100; ++i) e.leer(t += 40, azar);
  e.cerrarLibro(t);
  uint32_t cierra = t;
  while (!e.leer(t += 40, azar)) {}
  assert(!e.terminado && t - cierra < 1000);
  e.programarLibro(t, 1000, 1000, azar);
  assert(!e.venceLibro(t + 999) && e.venceLibro(t + 1000));
  e.olvidar();
  assert(!e.venceLibro(t + 5000));

  // Caminata prometida: cruza todos los tramos, no tarda y termina en el centro.
  {
    Estado c;
    uint32_t t0 = t += 40;
    c.actualizar(t, true, false, 52.f, azar);
    c.caminar(t, 52.f, azar);
    int cruces = 0;
    float antes = 0.f;
    while (c.vueltas || c.caminando()) {
      c.actualizar(t += 40, true, false, 52.f, azar);
      assert(fabsf(c.x) <= 52.f && t - t0 < 120000);
      if (fabsf(c.x) > 51.f && antes * c.x <= 0.f) ++cruces, antes = c.x;
    }
    assert(cruces == TRAMOS - 1 && c.centrado() && t - t0 > 50000);
    // Trabada, se olvida sola. Un dedo encima también la corta.
    c.caminar(t, 52.f, azar);
    for (uint32_t k = 0; k < CAMINATA_MAX_MS + 200; k += 40) c.actualizar(t += 40, false, false, 52.f, azar);
    assert(!c.vueltas);
    c.caminar(t, 52.f, azar);
    c.frenar(t, azar);
    assert(!c.vueltas && !c.caminando());
  }

  // Dibujo: igual entero que por franjas y sin salirse del lienzo.
  static uint16_t todo[240 * 240 + 240], tiras[240 * 240 + 240];
  e.abrirLibro(t, azar);
  for (int i = 0; i < 60; ++i) {
    e.leer(t += 40, azar);
    if (i == 30) e.paginaDesde = t;
    memset(todo, 0, sizeof todo);
    memset(tiras, 0, sizeof tiras);
    Objetos::Tela g{todo, 240, 240, 0};
    dibujarLibro(g, e, t, 172, 226, 0.75f, 0, 1, 2);
    for (int y = 0; y < 240; y += 40) {
      Objetos::Tela f{tiras + y * 240, 240, 40, y};
      dibujarLibro(f, e, t, 172, 226, 0.75f, 0, 1, 2);
    }
    assert(!memcmp(todo, tiras, sizeof todo) && !todo[240 * 240]);
  }
}
