#pragma once

#include <stdlib.h>
#include "bito_config.h"
#include "bito_tipos.h"

// Fuera del tramo medido, unir con el borde para no perder superficie táctil.
inline int calibrarEje(int valor, const CalibracionEje &eje) {
  if (valor <= 0) return 0;
  if (valor >= BITO_LCD_MAX) return BITO_LCD_MAX;
  CalibracionEje tramo = eje;
  if (valor < eje.sensorMin)
    tramo = {0, eje.sensorMin, 0, eje.lcdMin};
  else if (valor > eje.sensorMax)
    tramo = {eje.sensorMax, BITO_LCD_MAX, eje.lcdMax, BITO_LCD_MAX};
  const int ancho = tramo.sensorMax - tramo.sensorMin;
  const int avance = (valor - tramo.sensorMin) * (tramo.lcdMax - tramo.lcdMin);
  return tramo.lcdMin + (avance + ancho / 2) / ancho;
}

struct PuntoToque {
  int x, y;

  static PuntoToque desdeSensor(int rawX, int rawY) {
    return {calibrarEje(rawX, BITO_CAL_X), calibrarEje(rawY, BITO_CAL_Y)};
  }

  bool enCabeza() const {
    return x >= BITO_CABEZA_X0 && x <= BITO_CABEZA_X1 &&
           y >= BITO_CABEZA_Y0 && y <= BITO_CABEZA_Y1;
  }
  bool enPanza() const {
    return x >= BITO_PANZA_X0 && x <= BITO_PANZA_X1 &&
           y >= BITO_PANZA_Y0 && y <= BITO_PANZA_Y1;
  }
  bool enCuerpo() const {
    return x >= BITO_CUERPO_X0 && x <= BITO_CUERPO_X1 &&
           y >= BITO_CUERPO_Y0 && y <= BITO_CUERPO_Y1;
  }
};

struct Contacto {
  PuntoToque inicio{}, posicion{};
  uint32_t desde = 0;
  Reaccion resultado = REACCION_NADA;

  void iniciar(int x, int y, uint32_t ahora) {
    inicio = posicion = anterior = penultimo = origenZona = {x, y};
    desde = ahora;
    resultado = REACCION_NADA;
    desplazado = false;
  }

  void filtrar(int x, int y) {
    // La ventana siempre avanza. Un pico aislado no mueve el dedo;
    // dos lecturas en una posición nueva sí, por lejos que esté.
    posicion = {mediana(penultimo.x, anterior.x, x), mediana(penultimo.y, anterior.y, y)};
    penultimo = anterior;
    anterior = {x, y};
  }

  bool acariciar(int x, int y) {
    filtrar(x, y);
    if (resultado != REACCION_NADA ||
        (abs(posicion.x - inicio.x) < BITO_CARICIA_RECORRIDO_PX &&
         abs(posicion.y - inicio.y) < BITO_CARICIA_RECORRIDO_PX)) return false;
    resultado = REACCION_CARICIA;
    return true;
  }

  Reaccion mover(int x, int y) {
    const PuntoToque previa = posicion;
    filtrar(x, y);
    if (resultado != REACCION_NADA) return REACCION_NADA;

    if (abs(posicion.x - inicio.x) + abs(posicion.y - inicio.y) > BITO_TOQUE_BREVE_PX)
      desplazado = true;

    // No sumar al recorrido el viaje desde otra zona del dibujo.
    if (posicion.enCabeza() != previa.enCabeza() || posicion.enPanza() != previa.enPanza())
      origenZona = posicion;
    const int dx = abs(posicion.x - origenZona.x);
    const int dy = abs(posicion.y - origenZona.y);
    if (posicion.enCabeza() && (dx >= BITO_CARICIA_RECORRIDO_PX || dy >= BITO_CARICIA_RECORRIDO_PX))
      resultado = REACCION_CARICIA;
    else if (posicion.enPanza() && dx >= BITO_COSQUILLAS_RECORRIDO_PX && dx > dy)
      resultado = REACCION_COSQUILLAS;
    return resultado;
  }

  Reaccion soltar(uint32_t ahora) {
    if (resultado != REACCION_NADA || desplazado || !inicio.enCuerpo() ||
        ahora - desde > BITO_TOQUE_BREVE_MS) return REACCION_NADA;
    resultado = REACCION_ATENCION;
    return resultado;
  }

 private:
  PuntoToque anterior{}, penultimo{}, origenZona{};
  bool desplazado = false;

  static int mediana(int a, int b, int c) {
    if (a > b) { const int tmp = a; a = b; b = tmp; }
    return c < a ? a : (c > b ? b : c);
  }
};
