// c++ -std=c++11 tests/jornada.cpp -o build/test_jornada && build/test_jornada
#include <cassert>
#include <cstdio>
#include "../bito_compania.h"
#include "../bito_merienda.h"
#include "../bito_juegos.h"

static uint32_t secuencia(uint32_t &semilla, uint32_t minimo, uint32_t maximo) {
  semilla = semilla * 1664525u + 1013904223u;
  if (maximo <= minimo) return minimo;
  return minimo + semilla % (maximo - minimo + 1);
}

int main() {
  int cancionesTotales = 0, sinCancion = 0, pedidosMax = 0;
  for (uint32_t semilla0 = 1; semilla0 <= 100; ++semilla0) {
    uint32_t semilla = semilla0;
    Compania::Estado cia;
    Merienda::Escena comida;
    comida.azar = [](uint32_t a, uint32_t) { return a; };
    comida.reiniciar(0, 0, 0);
    cia.entrarVigilia(0, 0, [](uint32_t a, uint32_t) { return a; });
    cia.contacto(0, 0, [](uint32_t a, uint32_t) { return a; });

    uint64_t actividad = 0;
    uint32_t ahora = 0;
    int canciones = 0, trinos = 0, pedidos = 0, ofertas = 0, frases = 0;
    int hastaCancion = 3 + int(semilla0 % 3);
    uint32_t ultimoPedidoVentana = 0;
    int pedidosVentana = 0;
    const uint32_t paso = 1000;
    const uint32_t dia = 14u * 3600u * 1000u;
    uint32_t proximoCanto = secuencia(semilla, BITO_CANTO_SOCIAL_MIN_MS, BITO_CANTO_SOCIAL_MAX_MS);
    uint32_t ultimoCanto = 0;

    while (ahora < dia) {
      ahora += paso;
      actividad += paso;
      // Contactos breves cada 25 min, de 40 s, para mezclar modos.
      const bool contacto = (ahora / 1000) % 1500 < 40;
      if (contacto) cia.contacto(actividad, ahora, [](uint32_t a, uint32_t) { return a; });
      cia.actualizar(actividad, ahora, [](uint32_t a, uint32_t) { return a; });
      comida.actualizar(ahora, actividad, Vida::JUVENTUD, true);
      if (comida.fase == Merienda::CRECE && comida.desde == ahora) ++ofertas;
      if (comida.pideFrase(actividad, Vida::JUVENTUD) && frases == 0 &&
          actividad > Merienda::HAMBRE_MS) {
        comida.marcarFrase();
        ++frases;
      }
      const Compania::Plazos p = Compania::plazosDe(cia.modo);
      if (ahora - ultimoCanto >= proximoCanto) {
        ++trinos;
        if (p.cancion && --hastaCancion == 0) {
          ++canciones;
          hastaCancion = 3 + int((semilla0 + ahora) % 3);
        }
        ultimoCanto = ahora;
        proximoCanto = secuencia(semilla, p.cantoMin, p.cantoMax);
      }
      if (cia.puedePedido(ahora) && ahora - ultimoPedidoVentana >= BITO_AFECTO_MS) {
        ++pedidos;
        ++pedidosVentana;
        cia.anotarPedido(ahora);
        ultimoPedidoVentana = ahora;
      }
      if (ahora - ultimoPedidoVentana >= BITO_AFECTO_MS) pedidosVentana = 0;
      assert(pedidosVentana <= 1);
    }
    cancionesTotales += canciones;
    if (!canciones) ++sinCancion;
    if (pedidos > pedidosMax) pedidosMax = pedidos;
    assert(frases <= 1);
    assert(ofertas >= 1);
    (void)trinos;
  }
  std::printf("JORNADA_OK canciones=%d sin_cancion=%d pedidos_max=%d\n",
              cancionesTotales, sinCancion, pedidosMax);
}
