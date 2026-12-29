#pragma once

#include <stdint.h>

inline bool esNoche(int minuto) {
  return minuto >= 22 * 60 || minuto < 8 * 60;
}

// Referencia local sobre el reloj del sistema. Ajustar HH:MM no cambia la
// fuente de tiempo transcurrido ni los plazos monotónicos de la mascota.
struct HoraLocal {
  int64_t referenciaMs;
  int minutoBase;
  uint32_t marca;

  void fijar(int minuto, int64_t sistemaMs) {
    referenciaMs = sistemaMs;
    minutoBase = minuto;
    marca = 0x4249544fu;
  }

  int segundoDelDia(int64_t sistemaMs) const {
    if (marca != 0x4249544fu || minutoBase < 0 || minutoBase >= 1440 ||
        referenciaMs < 0 || sistemaMs < referenciaMs) return -1;
    return int((minutoBase * 60 + (sistemaMs - referenciaMs) / 1000) % 86400);
  }
};

struct EditorHora {
  enum Campo { CERRADO, HORAS, MINUTOS };
  Campo campo = CERRADO;
  int hora = 12, minuto = 0;
  bool luz = true, redibujar = true;

  bool abierto() const { return campo != CERRADO; }
  bool permiteAudio(int segundos) const {
    return segundos >= 0 && !abierto() && !esNoche(segundos / 60);
  }

  void abrir(int segundos, uint32_t ahora, bool dedo) {
    const int valor = segundos < 0 ? 720 : segundos / 60;
    hora = valor / 60;
    minuto = valor % 60;
    campo = HORAS;
    actividad = ahora;
    luz = redibujar = true;
    esperarSuelta = true;
    contacto = ignorarDedo = dedo;
  }

  // La entrada ya pasó por las tres muestras de suelta del CST816.
  // Solo devuelve un valor al soltar el segundo contacto.
  int tocar(bool abajo, uint32_t ahora) {
    if (!abierto() || (!abajo && !contacto)) return -1;
    contacto = abajo;
    actividad = ahora;
    if (!luz) {
      luz = redibujar = true;
      ignorarDedo = true;
    }
    if (abajo) return -1;
    if (ignorarDedo) {
      ignorarDedo = false;
      return -1;
    }
    redibujar = true;
    if (campo == HORAS) {
      campo = MINUTOS;
      esperarSuelta = true;
      return -1;
    }
    campo = CERRADO;
    return hora * 60 + minuto;
  }

  void actualizar(uint32_t ahora, bool mas, bool menos, bool dedo, int segundos) {
    if (!abierto() && segundos < 0) abrir(segundos, ahora, dedo);
    const int lectura = (mas ? 1 : 0) | (menos ? 2 : 0);
    if (lectura != muestra) {
      muestra = lectura;
      cambio = ahora;
    }
    if (ahora - cambio >= 30) {
      if (estable != lectura) {
        estable = lectura;
        desde = ahora;
        siguiente = 0;
      }
      if (!estable) esperarSuelta = false;
    }
    if (lectura != estable || esperarSuelta || !estable) {
      if (abierto() && !dedo && !lectura && ahora - actividad >= 30000) {
        if (segundos < 0) luz = false;
        else campo = CERRADO;
      }
      return;
    }
    const uint32_t tiempo = ahora - desde;
    if (!abierto()) {
      if (estable == 3 && tiempo >= 3000) abrir(segundos, ahora, dedo);
      return;
    }
    actividad = ahora;
    if (!luz || estable == 3) {
      luz = redibujar = true;
      esperarSuelta = true;
      return;
    }
    if (tiempo < siguiente) return;
    siguiente = siguiente == 0 ? 450 : tiempo + (tiempo >= 2000 ? 70 : 120);
    int &valor = campo == HORAS ? hora : minuto;
    const int limite = campo == HORAS ? 24 : 60;
    valor = (valor + limite + (estable == 1 ? 1 : -1)) % limite;
    redibujar = true;
  }

 private:
  int muestra = -1, estable = -1;
  uint32_t actividad = 0, cambio = 0, desde = 0, siguiente = 0;
  bool esperarSuelta = true, ignorarDedo = false, contacto = false;
};
