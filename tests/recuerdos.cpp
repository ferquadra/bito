// c++ -std=c++11 tests/recuerdos.cpp -o build/test_recuerdos && build/test_recuerdos
#include <cassert>
#include "../bito_recuerdos.h"

int main() {
  Recuerdos::Libro a = {9, Recuerdos::CANCION | Recuerdos::PASEO, 1, 0, 0};
  a.crc = a.comprobar();
  assert(a.valida());
  assert(a.tiene(Recuerdos::CANCION) && a.tiene(Recuerdos::PASEO));
  assert(!a.tiene(Recuerdos::MERIENDA));
  a.marcas |= Recuerdos::MERIENDA;
  assert(!a.valida());
  Recuerdos::Libro otro = {10, 0, 0, 0, 0};
  otro.crc = otro.comprobar();
  assert(otro.valida() && otro.id != a.id);
}
