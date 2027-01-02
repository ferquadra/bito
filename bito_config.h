#pragma once

#include <stdint.h>

// BITO 1.11.0 · configuración para uso normal.
// Ajustar acá después de mirar la pantalla real.

constexpr int BITO_CENTER_X = 120;
constexpr int BITO_GROUND_Y = 232;
constexpr int BITO_SOMBRA_Y = 228;
constexpr int BITO_MARGEN_SUELO = 6;

// El dibujo 1.0 tenía la sombra en Y=211. Este desplazamiento
// baja el personaje y deja libre la franja superior de mensajes.
constexpr int BITO_SOMBRA_Y_1_0 = 211;
constexpr int BITO_SHIFT_Y = BITO_SOMBRA_Y - BITO_SOMBRA_Y_1_0;

constexpr int BITO_LAGRIMA_ANCHO = 12;
constexpr int BITO_LAGRIMA_ALTO = 22;
constexpr uint32_t BITO_LAGRIMA_CICLO_MS = 1180;
constexpr uint32_t BITO_LAGRIMA_DESFASE_MS = 460;
constexpr uint32_t BITO_LAGRIMA_FORMA_MS = 260;

// Cruz de posición, gesto reconocido e historial por serie con '?'.
constexpr bool BITO_DEBUG = false;
// false: el toque acaricia, hace cosquillas o pide atención.
// true: un toque recorre las cinco expresiones, solo para diagnóstico.
constexpr bool BITO_DEBUG_EXPRESSIONS = false;
// Activar solo en el banco de pruebas para acortar las esperas.
#ifdef BITO_PRUEBA_INCUBACION
constexpr bool BITO_FAST_TEST = true;
#else
constexpr bool BITO_FAST_TEST = false;
#endif

constexpr uint32_t BITO_ANIMO_MIN_MS = 45UL * 60000;
constexpr uint32_t BITO_ANIMO_MAX_MS = 90UL * 60000;
constexpr uint32_t BITO_PENSATIVO_MS = 20000;
constexpr uint32_t BITO_EXPLORAR_MS = 12000;
constexpr uint32_t BITO_TRISTE_MIN_MS = 60000;
constexpr uint32_t BITO_TRISTE_MAX_MS = 180000;
constexpr uint32_t BITO_RECUPERAR_MS = 8000;

// Umbrales de ensayo en mV, no porcentajes. Sin señal directa de cargador
// validada, el bloqueo persistente solo se ensaya en banco.
constexpr bool BITO_ENSAYO_BLOQUEO = false;
constexpr int BITO_BAT_BAJA = 3550;
constexpr int BITO_BAT_NORMAL = 3700;
constexpr int BITO_BAT_CRITICA = 3350;
constexpr int BITO_BAT_RECUPERADA = 3800;

// Cinta de carga. El hardware no entrega CHG_STAT ni VBUS al MCU.
constexpr bool BITO_CARGA_INDICADOR = true;
constexpr bool BITO_CARGA_SIMULAR = BITO_DEBUG;
constexpr int BITO_CINTA_X = 9;
constexpr int BITO_CINTA_Y = 0;
constexpr int BITO_CINTA_ANCHO = 34;
constexpr int BITO_CINTA_ALTO = 52;
constexpr int BITO_CINTA_OCULTA_Y = -55;
constexpr int BITO_CARTEL_CINTA_X = 51;
constexpr int BITO_CARTEL_CINTA_ANCHO = 181;
constexpr uint32_t BITO_CINTA_ENTRA_MS = 380;
constexpr uint32_t BITO_CINTA_SALE_MS = 300;
constexpr uint32_t BITO_CINTA_COLOR_MS = 500;
constexpr uint32_t BITO_CINTA_PULSO_MS = 2000;
constexpr int BITO_CINTA_PULSO_MIN = 55;
constexpr uint32_t BITO_CARGA_CELEBRA_MS = 4000;
constexpr uint32_t BITO_CARGA_MUESTRA_MS = 5000;
constexpr uint32_t BITO_CARGA_SUBIDA_MS = 20000;
constexpr uint32_t BITO_CARGA_LLENA_MS = 180000;
constexpr uint32_t BITO_CARGA_CORTE_MS = 20000;
// Al cambiar el brillo la tensión tarda en acomodarse. No es un cargador.
constexpr uint32_t BITO_CARGA_ASIENTA_MS = 20000;
constexpr int BITO_CARGA_SUBIDA_MV = 22;
constexpr int BITO_CARGA_BAJADA_MV = 28;
constexpr int BITO_CARGA_ALTA_MV = 4120;
constexpr int BITO_CARGA_PLENA_MV = 4160;

// Todos los plazos de BITO son menores que medio ciclo de millis().
inline bool plazoCumplido(uint32_t ahora, uint32_t plazo) {
  return uint32_t(ahora - plazo) < 0x80000000u;
}

// Parlante ES8311. Sin entrada I2S ni captura de los micrófonos.
constexpr bool BITO_AUDIO_ENABLED = true;
constexpr int BITO_AUDIO_VOLUMEN = 64;  // Escala del codec: 0 a 100.
constexpr int BITO_AUDIO_HZ = 16000;
constexpr int BITO_PA_CTRL = 15;
constexpr uint32_t BITO_SILENCIO_MS = BITO_FAST_TEST ? 2500 : 20000;

// 1.8 · plazos por modo. Social conserva la compañía cercana; independiente y
// tranquilo alargan los carteles. Los valores de ensayo quedan cortos.
constexpr uint32_t BITO_MODO_SOCIAL_MS = BITO_FAST_TEST ? 10000 : 10UL * 60000;
constexpr uint32_t BITO_MODO_TRANQUILO_MS = BITO_FAST_TEST ? 30000 : 30UL * 60000;
constexpr uint32_t BITO_AFECTO_MS = BITO_FAST_TEST ? 20000 : 120UL * 60000;
constexpr uint32_t BITO_CANAL_MINIMO_MS = BITO_FAST_TEST ? 2000 : 60000;

// El canto tiene ritmo propio: no depende de los mimos ni del modo.
constexpr uint32_t BITO_CANTO_MIN_MS = BITO_FAST_TEST ? 15000 : 6UL * 60000;
constexpr uint32_t BITO_CANTO_MAX_MS = BITO_FAST_TEST ? 30000 : 12UL * 60000;
// Una canción cada tantos cantos.
constexpr int BITO_CANCION_CADA_MIN = 2;
constexpr int BITO_CANCION_CADA_MAX = 3;
// Una de cada tantas canciones espontáneas es inventada. Las otras son las suyas.
constexpr int BITO_INVENTADA_CADA = 2;
// Después de una caricia espera esto e inventa una canción.
constexpr uint32_t BITO_CANCION_CARICIA_MS = BITO_FAST_TEST ? 8000 : 45000;
// «Canté una canción» solo se dice poco después de cantarla.
constexpr uint32_t BITO_RECIEN_CANTO_MS = BITO_FAST_TEST ? 10000 : 120000;
// Sin que nadie lo toque ni lo mueva: a las dos horas baja el brillo y a las
// cuatro duerme una siesta.
// Con más hambre que esto se enoja. Sin que nadie lo toque este rato, despierto,
// se pone triste. Solo cambia la cara: sigue haciendo lo mismo de siempre.
constexpr int BITO_HAMBRE_ENOJO = 60;
// Con este hambre llora y no hace nada más hasta comer. Un mimo lo calma un rato.
constexpr int BITO_HAMBRE_LLANTO = 100;
constexpr uint32_t BITO_CONSUELO_MS = 20000, BITO_QUEJA_MS = 90000;
constexpr uint32_t BITO_SOLO_MS = BITO_FAST_TEST ? 45000 : 90UL * 60000;
constexpr uint32_t BITO_TENUE_MS = BITO_FAST_TEST ? 30000 : 10UL * 60000;
// La tormenta solo viene si hubo alguien cerca en este rato. No depende de la luz.
constexpr uint32_t BITO_PRESENCIA_MS = BITO_FAST_TEST ? 60000 : 2UL * 3600000;
constexpr int BITO_BRILLO_TENUE = 90;  // de 255: cerca de un tercio
constexpr uint32_t BITO_SIESTA_MS = BITO_FAST_TEST ? 120000 : 4UL * 3600000;
// Lectura: cuánto dura si nadie lo toca y cada cuánto saca un libro.
constexpr uint32_t BITO_LIBRO_MS = BITO_FAST_TEST ? 30000 : 15UL * 60000;
constexpr uint32_t BITO_LIBRO_PRIMERO_MIN_MS = BITO_FAST_TEST ? 15000 : 12UL * 60000;
constexpr uint32_t BITO_LIBRO_PRIMERO_MAX_MS = BITO_FAST_TEST ? 30000 : 30UL * 60000;
constexpr uint32_t BITO_LIBRO_MIN_MS = BITO_FAST_TEST ? 40000 : 50UL * 60000;
constexpr uint32_t BITO_LIBRO_MAX_MS = BITO_FAST_TEST ? 60000 : 80UL * 60000;
// Versitos en voz alta mientras lee.
constexpr bool BITO_VERSOS = true;
constexpr uint32_t BITO_VERSO_PRIMERO_MS = BITO_FAST_TEST ? 2000 : 6000;
constexpr uint32_t BITO_VERSO_DURA_MS = BITO_FAST_TEST ? 4000 : 18000;
constexpr uint32_t BITO_VERSO_PAUSA_MS = BITO_FAST_TEST ? 2000 : 4000;
// Tormenta: cuánto llueve si nadie la corta y cada cuánto puede venir.
constexpr uint32_t BITO_TORMENTA_MS = 10UL * 60000;
constexpr uint32_t BITO_TORMENTA_PRIMERA_MIN_MS = BITO_FAST_TEST ? 40000 : 60UL * 60000;
constexpr uint32_t BITO_TORMENTA_PRIMERA_MAX_MS = BITO_FAST_TEST ? 80000 : 210UL * 60000;
constexpr uint32_t BITO_TORMENTA_MIN_MS = BITO_FAST_TEST ? 90000 : 240UL * 60000;
constexpr uint32_t BITO_TORMENTA_MAX_MS = BITO_FAST_TEST ? 150000 : 360UL * 60000;
constexpr uint32_t BITO_TORMENTA_CARTEL_MS = BITO_FAST_TEST ? 3000 : 15000;
// Despertado de noche con el menú: sin nada en curso, vuelve a dormirse.
constexpr uint32_t BITO_VELADA_MS = BITO_FAST_TEST ? 10000 : 60000;
// Emociones cortas de la niñez.
constexpr uint32_t BITO_MOMENTO_MIN_MS = BITO_FAST_TEST ? 6000 : 8UL * 60000;
constexpr uint32_t BITO_MOMENTO_MAX_MS = BITO_FAST_TEST ? 12000 : 16UL * 60000;
// Frases de cada canción durante la niñez. Después suena entera.
constexpr int BITO_CANCION_FRASES_NINEZ = 4;

constexpr uint32_t BITO_MENSAJE_SOCIAL_MIN_MS = BITO_FAST_TEST ? 8000 : 15UL * 60000;
constexpr uint32_t BITO_MENSAJE_SOCIAL_MAX_MS = BITO_FAST_TEST ? 18000 : 30UL * 60000;
constexpr uint32_t BITO_MENSAJE_INDEP_MIN_MS = BITO_FAST_TEST ? 10000 : 20UL * 60000;
constexpr uint32_t BITO_MENSAJE_INDEP_MAX_MS = BITO_FAST_TEST ? 20000 : 35UL * 60000;
constexpr uint32_t BITO_MENSAJE_TRANQ_MIN_MS = BITO_FAST_TEST ? 14000 : 45UL * 60000;
constexpr uint32_t BITO_MENSAJE_TRANQ_MAX_MS = BITO_FAST_TEST ? 24000 : 75UL * 60000;
constexpr uint32_t BITO_MENSAJE_MS = BITO_FAST_TEST ? 5000 : 45000;

// Compatibilidad con pruebas que aún nombran el intervalo social.
constexpr uint32_t BITO_MENSAJE_MIN_MS = BITO_MENSAJE_SOCIAL_MIN_MS;
constexpr uint32_t BITO_MENSAJE_MAX_MS = BITO_MENSAJE_SOCIAL_MAX_MS;

// Pausa entre juegos, igual en todos los modos.
constexpr uint32_t BITO_JUEGO_MIN_MS = BITO_FAST_TEST ? 8000 : 5UL * 60000;
constexpr uint32_t BITO_JUEGO_MAX_MS = BITO_FAST_TEST ? 14000 : 9UL * 60000;
// Rondas extra de cada juego. Alargan la escena sin tocar su coreografía.
constexpr int BITO_JUEGO_MARIPOSA_RONDAS = 2;  // 70 s
constexpr int BITO_JUEGO_PELOTA_RONDAS = 3;    // 64 s
constexpr int BITO_JUEGO_BURBUJAS_RONDAS = 1;  // 55 s
constexpr int BITO_JUEGO_AVION_RONDAS = 4;     // 70 s
constexpr uint32_t BITO_JUEGO_SALIDA_MS = 250;
constexpr uint32_t BITO_JUEGO_TOQUE_UNO_DE = 5;

#ifndef BITO_JUEGOS
#define BITO_JUEGOS 1
#endif
constexpr bool BITO_JUEGO_MARIPOSA = true;
constexpr bool BITO_JUEGO_PELOTA = true;
constexpr bool BITO_JUEGO_BURBUJAS = true;
constexpr bool BITO_JUEGO_AVION = true;
constexpr bool BITO_JUEGO_TORMENTA = true;
constexpr bool BITO_LIBRO = true;
constexpr bool BITO_REGALOS = true;
constexpr uint32_t BITO_MENSAJE_ANIM_MS = 300;
constexpr int BITO_CARTEL_ANCHO = 224;
constexpr int BITO_CARTEL_ALTO = 32;
constexpr int BITO_CARTEL_Y = 3;
constexpr int BITO_CARTEL_COLA = 5;
constexpr int BITO_CARTEL_RADIO = 10;
constexpr int BITO_CARTEL_MARGEN = 10;

constexpr int BITO_FELICIDAD_INICIAL = 70;
constexpr int BITO_FELICIDAD_CARICIA = 10;
constexpr int BITO_FELICIDAD_COSQUILLAS = 20;
constexpr int BITO_FELICIDAD_REGALO = 10;
constexpr int BITO_FELICIDAD_REPOSO = 70;
constexpr uint32_t BITO_CALMA_REGRESO_MS = 45000;
constexpr uint32_t BITO_PASO_REGRESO_MS = 8000;
constexpr uint32_t BITO_CALMA_REGRESO_MS_RAPIDO = 12000;
constexpr uint32_t BITO_PASO_REGRESO_MS_RAPIDO = 3000;
// Por encima de contento, el pico baja enseguida.
constexpr int BITO_FELICIDAD_PICO = 79;
constexpr uint32_t BITO_PICO_CALMA_MS = 2000;
constexpr uint32_t BITO_PICO_PASO_MS = 500;

constexpr int BITO_CARICIA_RECORRIDO_PX = 20;
constexpr uint32_t BITO_CARICIA_MS = 3000;
constexpr uint32_t BITO_COSQUILLAS_MS = 3500;
constexpr uint32_t BITO_ATENCION_MS = 900;
constexpr int BITO_COSQUILLAS_RECORRIDO_PX = 26;
constexpr uint32_t BITO_TOQUE_MUESTREO_MS = 10;
constexpr uint32_t BITO_TOQUE_BREVE_MS = 1400;
constexpr int BITO_TOQUE_BREVE_PX = 18;
constexpr uint32_t BITO_EVENTO_ESPERA_MS = 700;

// CST816 de esta placa: ambos ejes ya crecen hacia la derecha y abajo.
// Extremos del ajuste lineal sobre los cinco puntos de BITO (sensor -> LCD).
constexpr int BITO_LCD_MAX = 239;
struct CalibracionEje {
  int sensorMin, sensorMax;
  int lcdMin, lcdMax;
};
constexpr CalibracionEje BITO_CAL_X = {76, 202, 86, 161};
constexpr CalibracionEje BITO_CAL_Y = {25, 230, 44, 220};

// La caricia vive solo en la coronilla. La panza ocupa toda la parte baja.
constexpr int BITO_CABEZA_X0 = 48;
constexpr int BITO_CABEZA_X1 = 192;
constexpr int BITO_CABEZA_Y0 = 36;
constexpr int BITO_CABEZA_Y1 = 118;
constexpr int BITO_PANZA_X0 = 46;
constexpr int BITO_PANZA_X1 = 194;
constexpr int BITO_PANZA_Y0 = 154;
constexpr int BITO_PANZA_Y1 = 232;
constexpr int BITO_CUERPO_X0 = 28;
constexpr int BITO_CUERPO_X1 = 212;
constexpr int BITO_CUERPO_Y0 = 36;
constexpr int BITO_CUERPO_Y1 = 234;

constexpr uint32_t BITO_RESPIRO_MIN_MS = 2500;
constexpr uint32_t BITO_RESPIRO_MAX_MS = 4000;
constexpr uint32_t BITO_PARPADEO_ESPERA_MIN_MS = 2000;
constexpr uint32_t BITO_PARPADEO_ESPERA_MAX_MS = 7000;
constexpr uint32_t BITO_PARPADEO_DUR_MIN_MS = 140;
constexpr uint32_t BITO_PARPADEO_DUR_MAX_MS = 220;
constexpr uint32_t BITO_CURIOSIDAD_MIN_MS = 8000;
constexpr uint32_t BITO_CURIOSIDAD_MAX_MS = 25000;
constexpr uint32_t BITO_GESTO_MIN_MS = 30000;
constexpr uint32_t BITO_GESTO_MAX_MS = 120000;
constexpr uint32_t BITO_CURIOSIDAD_MIN_MS_RAPIDO = 3000;
constexpr uint32_t BITO_CURIOSIDAD_MAX_MS_RAPIDO = 8000;
constexpr uint32_t BITO_GESTO_MIN_MS_RAPIDO = 8000;
constexpr uint32_t BITO_GESTO_MAX_MS_RAPIDO = 18000;
