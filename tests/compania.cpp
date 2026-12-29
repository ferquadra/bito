// c++ -std=c++11 tests/compania.cpp -o build/test_compania && build/test_compania
#include <cassert>
#include <cstdio>
#include "../bito_compania.h"

static uint32_t fijo(uint32_t minimo, uint32_t) { return minimo; }

int main() {
  using namespace Compania;
  assert(modoDe(0, false) == INDEPENDIENTE);
  assert(modoDe(BITO_MODO_TRANQUILO_MS - 1, false) == INDEPENDIENTE);
  assert(modoDe(BITO_MODO_TRANQUILO_MS, false) == TRANQUILO);
  assert(modoDe(0, true) == SOCIAL);
  assert(modoDe(BITO_MODO_SOCIAL_MS - 1, true) == SOCIAL);
  assert(modoDe(BITO_MODO_SOCIAL_MS, true) == INDEPENDIENTE);
  assert(modoDe(BITO_MODO_TRANQUILO_MS - 1, true) == INDEPENDIENTE);
  assert(modoDe(BITO_MODO_TRANQUILO_MS, true) == TRANQUILO);

  Estado e;
  e.entrarVigilia(0, 1000, fijo);
  assert(e.modo == INDEPENDIENTE);
  assert(!e.puedePedido(1000));
  e.contacto(1000);
  assert(e.modo == SOCIAL);
  e.actualizar(1000 + BITO_MODO_SOCIAL_MS);
  assert(e.modo == INDEPENDIENTE);
  e.actualizar(1000 + BITO_MODO_TRANQUILO_MS);
  assert(e.modo == TRANQUILO);

  e.contacto(1000 + BITO_MODO_TRANQUILO_MS);
  assert(e.modo == SOCIAL);
  e.anotarPedido(5000);
  assert(!e.puedePedido(5000 + BITO_AFECTO_MS - 1));
  assert(e.puedePedido(5000 + BITO_AFECTO_MS));

  const uint32_t ahora = UINT32_MAX - 1000;
  Estado borde;
  borde.entrarVigilia(0, ahora, fijo);
  borde.ultimoCanto = ahora;
  borde.esperaCanto = 500;
  assert(!borde.venceCanto(ahora + 499));
  assert(borde.venceCanto(ahora + 500));

  const uint32_t ajustado = ajustarPlazo(10000, 1000, 20000, 8000, 12000, true, fijo);
  assert(ajustado >= 9000 + BITO_CANAL_MINIMO_MS);

  // Un mimo antes de dormir no deja el modo social para la mañana siguiente.
  Estado noche;
  noche.entrarVigilia(0, 0, fijo);
  noche.contacto(1000);
  noche.salirVigilia();
  noche.entrarVigilia(2000, 36000000, fijo);
  assert(noche.modo == INDEPENDIENTE);

  // El canto sigue su ritmo: ni los mimos ni el modo cambian su espera.
  Estado canto;
  canto.entrarVigilia(0, 0, fijo);
  canto.anotarCanto(1000, [](uint32_t, uint32_t maximo) { return maximo; });
  canto.contacto(2000);
  assert(canto.ultimoCanto == 1000 && canto.esperaCanto == BITO_CANTO_MAX_MS);
  canto.actualizar(2000 + BITO_MODO_TRANQUILO_MS);
  assert(canto.modo == TRANQUILO);
  assert(canto.ultimoCanto == 1000 && canto.esperaCanto == BITO_CANTO_MAX_MS);

  const Plazos social = plazosDe(SOCIAL);
  const Plazos quieto = plazosDe(TRANQUILO);
  assert(social.pedido);
  assert(!plazosDe(INDEPENDIENTE).pedido);
  assert(!quieto.pedido);
  assert(quieto.cartelMin > social.cartelMin);

  std::puts("COMPANIA_OK");
}
