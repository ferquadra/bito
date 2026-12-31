#pragma once

#include <stdint.h>

enum Emocion : uint8_t {
  CONTENTO = 0,
  MUY_CONTENTO,
  SERIO,
  TRISTE,
  MUY_TRISTE,
  EMOCION_CANTIDAD
};

enum EstiloOjo : uint8_t { OJO_OVAL = 0, OJO_FELIZ, OJO_LLANTO };

struct Pose {
  float bodyDX;
  float bodyDY;
  float squashX;
  float squashY;
  float brazo;
  float hojaCaida;
  float hojaVaiven;
  float hojaAgite;
  float sombra;
  float ojoAbierto;
  float ojoFeliz;
  float ojoLlanto;
  float miradaX;
  float miradaY;
  float cejaPlana;
  float cejaTriste;
  float bocaCurva;
  float bocaAbierta;
  float bocaAncho;
  float canto = 0.f;
  float lengua;
  float brilloHumedo;
  float llanto;
  float asombro = 0.f;   // agranda los ojos
  float enojo = 0.f;     // cejas fruncidas
  float pisoton = 0.f;   // levanta un pie
  float pisotonIzq = 0.f;
  float rubor = 0.f;     // agranda y enciende las mejillas
  float brazoDer = 0.f;  // alza extra del brazo derecho de la pantalla
};

enum Curiosidad : uint8_t {
  CUR_NADA = 0,
  CUR_IZQUIERDA,
  CUR_DERECHA,
  CUR_ARRIBA,
  CUR_ABAJO,
  CUR_TILT,
  CUR_FRENTE
};

enum GestoEspontaneo : uint8_t {
  GESTO_NADA = 0,
  GESTO_BRAZOS,
  GESTO_HOJAS,
  GESTO_SALTO,
  GESTO_BALANCEO,
  GESTO_ESTIRAR,
  GESTO_BOSTEZO,
  GESTO_SONRISA
};

enum Reaccion : uint8_t {
  REACCION_NADA = 0,
  REACCION_ATENCION,
  REACCION_CARICIA,
  REACCION_COSQUILLAS
};

struct Gota {
  bool activa;
  float x;
  float y;
  float vy;
  float escala;
  float vida;
};
