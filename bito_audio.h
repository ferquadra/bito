#pragma once

#include "bito_canto.h"

namespace AudioBito {
  void iniciar();
  void habilitar(bool permitido);
  bool pausar();
  void reanudar();
  void actualizar(uint32_t ahora);
  bool disponible();
  bool permiteAutomatico(uint32_t ahora);
  void cantar(Canto tipo, bool interactivo = false);
  // Canta una melodía ya compuesta. Solo si no suena nada.
  bool cantarInventada(const Melodia &melodia);
  float apertura();
  bool consumirCancionCompleta();
}
