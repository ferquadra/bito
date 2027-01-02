#include <cassert>
#include <cstring>
#include "../bito_menu.h"

using namespace Menu;

int main() {
  Estado m;
  uint32_t t = UINT32_MAX - 5000;
  assert(!m.abierto && m.elegir() == NADA);
  // Recorre todas en orden, vuelve al principio y siempre muestra la elegida.
  m.abrir(t);
  assert(m.abierto && m.indice == 0);
  for (int i = 1; i <= CUANTAS * 3; ++i) {
    m.siguiente(t += 500);
    assert(m.indice == i % CUANTAS && m.indice >= m.primera && m.indice < m.primera + VISIBLES);
  }
  for (int i = 0; i < CUANTAS; ++i) {
    m.abrir(t);
    for (int k = 0; k < i; ++k) m.siguiente(t);
    assert(m.elegir() == OPCIONES[i].evento && !m.abierto && m.elegir() == NADA);
  }
  // Se cierra solo a los veinte segundos sin uso, cruzando millis().
  m.abrir(t);
  m.actualizar(t + ESPERA_MS - 1);
  assert(m.abierto);
  m.siguiente(t + ESPERA_MS - 1);
  m.actualizar(t + ESPERA_MS + 100);
  assert(m.abierto);
  m.actualizar(t + 2 * ESPERA_MS);
  assert(!m.abierto);
  // Todos los textos existen en la letra grande y entran en la pantalla.
  for (const Opcion &o : OPCIONES) {
    const int ancho = texto(nullptr, o.texto, 0, 0, 0);
    assert(ancho > 0 && TEXTO_X + ancho <= 232);
  }
  assert(texto(nullptr, "ÁÉÍÓÚáéíóúñÑüÜ¡!¿?0123456789", 0, 0, 0) > 0);
  // Dibujo: por franjas igual que entero, con línea entre opción y opción.
  static uint16_t todo[240 * 241], tiras[240 * 241];
  m.abrir(t);
  for (int i = 0; i < CUANTAS; ++i) {
    memset(todo, 0, sizeof todo);
    memset(tiras, 0, sizeof tiras);
    Tela g{todo, 240, 240, 0};
    dibujar(g, m);
    for (int y = 0; y < 240; y += 40) {
      Tela f{tiras + y * 240, 240, 40, y};
      dibujar(f, m);
    }
    assert(!memcmp(todo, tiras, sizeof todo) && !todo[240 * 240]);
    const uint16_t raya = Objetos::color(0x8FA9AC);
    for (int k = 1; k < VISIBLES && k <= CUANTAS - m.primera; ++k)
      for (int x = 60; x < 230; ++x) assert(todo[(k * ALTO - 1) * 240 + x] == raya);
    m.siguiente(t);
  }
}
