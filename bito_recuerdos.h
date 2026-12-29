#pragma once

#include <stdint.h>
#include <stddef.h>

namespace Recuerdos {
enum Marca : uint32_t { CANCION = 1, PASEO = 2, MERIENDA = 4 };

struct Libro {
  uint64_t id;
  uint32_t marcas, paseos, comidas, crc;

  uint32_t comprobar() const {
    const auto *p = reinterpret_cast<const uint8_t *>(this);
    uint32_t valor = UINT32_MAX;
    for (size_t i = 0; i < offsetof(Libro, crc); ++i) {
      valor ^= p[i];
      for (int b = 0; b < 8; ++b)
        valor = (valor >> 1) ^ ((valor & 1) ? 0xedb88320u : 0u);
    }
    return ~valor;
  }
  bool valida() const { return id && crc == comprobar(); }
  bool tiene(Marca marca) const { return marcas & marca; }
};

void iniciar(uint64_t id, bool escritura);
const Libro &libro();
bool anotar(Marca marca);
void informar();
}  // namespace Recuerdos
