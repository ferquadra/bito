#pragma once

#include <math.h>
#include "bito_config.h"

enum Canto : uint8_t {
  CHIRP_HAPPY, CHIRP_AFFECTION, CHIRP_CURIOUS, CHIRP_MESSAGE, CHIRP_IDLE, CHIRP_SAD,
  CANCION, GOLPECITO, DESDE_HUEVO, PRIMER_MOTIVO, TEMA_1, TEMA_2, TEMA_3, AVISO_MACETA, INVENTADA, TRUENO,
  ESTRELLA_1, ESTRELLA_2, ESTRELLA_3, SIN_CANTO
};

inline bool esTema(Canto tipo) { return tipo >= TEMA_1 && tipo <= TEMA_3; }
inline bool esCancion(Canto tipo) { return tipo == CANCION || tipo == INVENTADA || esTema(tipo); }

struct NotaBito {
  int inicioHz, finHz, duracionMs, pausaMs, amplitud;
};

struct Melodia {
  NotaBito notas[48];
  int cantidad;

  void aplicarVoz(int registro, int aire) {
    for (int i = 0; i < cantidad; ++i) {
      NotaBito &n = notas[i];
      n.inicioHz = (n.inicioHz * registro + 50) / 100;
      n.finHz = (n.finHz * registro + 50) / 100;
      n.duracionMs -= aire;
      n.pausaMs += aire;
    }
  }

  void componer(Canto tipo, uint32_t semilla) {
    const int escala[] = {523, 587, 659, 784, 880, 1047, 1175, 1319};
    auto variar = [&semilla](int minimo, int maximo) {
      semilla = semilla * 1664525u + 1013904223u;
      return minimo + int((semilla >> 8) % (maximo - minimo + 1));
    };
    int tono = variar(1, 3);
    if (tipo == GOLPECITO || tipo == DESDE_HUEVO) {
      cantidad = tipo == GOLPECITO ? 1 : 3;
      for (int i = 0; i < cantidad; ++i) {
        const int hz = escala[tono + (i == 1)] / 2;
        notas[i] = {hz - 20, hz + 12, 115, i == 0 ? 650 : 380, 3200};
      }
      return;
    }
    if (tipo >= ESTRELLA_1 && tipo <= ESTRELLA_3) {
      // Una nota por estrella, cada una más aguda. La tercera remata.
      const int hz[] = {659, 880, 1175, 1568};
      const int n = tipo - ESTRELLA_1;
      cantidad = n == 2 ? 2 : 1;
      for (int i = 0; i < cantidad; ++i)
        notas[i] = {hz[n + i] - 14, hz[n + i] + 14, i || n < 2 ? 190 : 90, 20, 8600};
      return;
    }
    if (tipo == TRUENO) {
      // «Brum» suave. El parlante no da graves: rodar entre 290 y 150 Hz.
      const int hz[] = {290, 215, 245, 180};
      cantidad = 4;
      for (int i = 0; i < cantidad; ++i)
        notas[i] = {hz[i], hz[i] - 55 + 6 * i, i == 3 ? 380 : 120, 14, 6600 - 900 * i};
      return;
    }
    if (tipo == AVISO_MACETA) {
      // Trino corto que trepa, distinto del que anuncia un juego.
      const int hz[] = {659, 784, 880, 1047, 1319};
      cantidad = 5;
      for (int i = 0; i < cantidad; ++i)
        notas[i] = {hz[i] - 16, hz[i] + 26, i == 4 ? 150 : 65, 24, 8200};
      return;
    }
    if (tipo == PRIMER_MOTIVO) {
      // Las primeras cuatro alturas de la canción del individuo.
      const int pasos[] = {0, 2, 3, 2};
      cantidad = 4;
      for (int i = 0; i < cantidad; ++i) {
        const int hz = escala[tono - 1 + pasos[i]];
        notas[i] = {hz - 24, hz + 24, i == 3 ? 270 : 130, 65, 6100};
      }
      return;
    }
    if (tipo == CANCION) {
      // Ocho frases de 15 pulsos a 125 ms. Pregunta, respuesta, trino y cierre.
      const int motivos[][6] = {
        {0, 2, 3, 2, 3, 4}, {4, 3, 2, 3, 1, 0},
        {3, 4, 3, 4, 5, 3}, {4, 2, 3, 1, 2, 0}
      };
      const int orden[] = {0, 1, 0, 2, 2, 1, 0, 3};
      const int ritmo[][6] = {{2, 1, 2, 2, 2, 6}, {1, 1, 1, 1, 4, 7}};
      const int base = tono - 1;
      cantidad = 0;
      for (int frase = 0; frase < 8; ++frase) {
        const int motivo = orden[frase];
        for (int i = 0; i < 6; ++i) {
          const int hz = escala[base + motivos[motivo][i]] + variar(-6, 6);
          const int paso = 125 * ritmo[motivo == 2][i];
          const int aire = i == 5 ? (frase == 7 ? 80 : variar(300, 420)) : variar(24, 52);
          const int curva = (motivo % 2 ? -1 : 1) * variar(18, 45);
          const int fuerza = (frase == 4 || frase == 7 ? 6200 : 8000) + variar(-450, 450);
          notas[cantidad++] = {hz - curva, hz + curva, paso - aire, aire, fuerza};
        }
      }
      return;
    }
    int duracion = 100, pausa = 45, fuerza = 8300;
    switch (tipo) {
      case CHIRP_HAPPY:
        cantidad = variar(3, 6);
        tono = variar(0, 8 - cantidad);
        duracion = 70; pausa = 25; fuerza = 10500;
        break;
      case CHIRP_AFFECTION:
        cantidad = variar(2, 3);
        duracion = 150; pausa = 65; fuerza = 7200;
        break;
      case CHIRP_CURIOUS:
        cantidad = 2; pausa = 60;
        break;
      case CHIRP_MESSAGE:
        cantidad = 3; duracion = 80; pausa = 30;
        break;
      case CHIRP_IDLE:
        cantidad = variar(3, 5);
        break;
      case CHIRP_SAD:
        cantidad = variar(2, 3);
        tono = variar(3, 5);
        duracion = 185; pausa = 75; fuerza = 5800;
        break;
      default:
        cantidad = 0;
        return;
    }
    for (int i = 0; i < cantidad; ++i) {
      int indice = tono;
      if (tipo == CHIRP_HAPPY) indice += i;
      if (tipo == CHIRP_SAD) indice -= i;
      if (tipo == CHIRP_CURIOUS && i == 1) indice += variar(2, 4);
      if (tipo == CHIRP_MESSAGE && i == 1) indice += 2;
      if (tipo == CHIRP_AFFECTION) indice += i == 1 ? 1 : 0;
      if (tipo == CHIRP_IDLE) indice = variar(1, 6);
      const int hz = escala[indice] + variar(-7, 7);
      const int curva = tipo == CHIRP_SAD ? -35 : variar(15, 48);
      notas[i] = {hz - curva, hz + curva, duracion + variar(-10, 30),
                  variar(pausa - 5, pausa + 25), fuerza + variar(-500, 500)};
    }
  }
};

// Fase continua dentro de cada nota. La tabla evita un seno por muestra en el C6.
struct Sintetizador {
  static constexpr int POR_MS = BITO_AUDIO_HZ / 1000;
  int16_t seno[256];
  uint32_t fase = 0;

  void iniciar() {
    for (int i = 0; i < 256; ++i) seno[i] = int16_t(32767 * sinf(i * 6.2831853f / 256));
  }

  int16_t muestra(const NotaBito &nota, int i) {
    const int total = nota.duracionMs * POR_MS;
    if (i >= total) return 0;
    if (i == 0) fase = 0;
    const int hz = nota.inicioHz + (nota.finHz - nota.inicioHz) * i / total;
    fase += hz * (UINT32_MAX / BITO_AUDIO_HZ);
    int ganancia = nota.amplitud;
    if (i < 12 * POR_MS) ganancia = ganancia * i / (12 * POR_MS);
    const int restantes = total - i - 1;
    if (restantes < 32 * POR_MS) ganancia = ganancia * restantes / (32 * POR_MS);
    return int16_t(seno[fase >> 24] * ganancia / 32768);
  }
};
