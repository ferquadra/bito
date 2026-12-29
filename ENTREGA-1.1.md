# BITO 1.1 · prueba de uso diario

Funciona sin red ni tarjeta. Tocá una vez para llamar su atención, deslizá sobre la cabeza para acariciarlo o de lado a lado sobre la panza para hacerle cosquillas. Los carteles no llevan nombre ni apodo. Duran 60 s y, al desaparecer, empieza una pausa de 3 a 10 min. Los cantos espontáneos se programan cada 2 a 6 min; las interacciones pueden demorar eventos.

## Integración

- `BITO.ino`: entrada, felicidad, pose, animación y composición. La pantalla recibe solo el tramo cambiado de cada fila. Una copia opcional de 115.200 bytes permite comparar cuadros sin reservar memoria en cada vuelta. Si falla, sigue disponible la transferencia completa.
- `bito_config.h`: tiempos, volumen y calibración. Para ensayos breves cambiar `BITO_FAST_TEST` a `true` y recompilar. Volver a `false` para uso diario. Ambos modos de depuración quedan apagados.
- `bito_toque.h`, `bito_mensajes.h` y `bito_canto.h` separan los gestos, la selección de frases y la síntesis. `bito_audio.cpp` reproduce por I2S y ES8311 sin activar los micrófonos.
- `tests/mensajes.cpp`: se agregaron controles de tiempos normales y del desbordamiento del reloj. Pasaron los ensayos locales de toque, 2.000 ciclos de carteles y 1.200 cantos. `AGENTS.md` y `BITO-1.1.md` reflejan el cierre de etapa.

Compilación y carga correctas: 395.966 bytes de programa (30 % de la partición) y 18.760 bytes de variables globales (5 %). La RAM dinámica se mide aparte. Por USB a 115200, enviar `!` dos veces: FPS = 1000 × diferencia de cuadros / diferencia de ms. `rapido=0` indica modo normal.

En la placa, 812 cuadros en 35,616 s (22,8 FPS), intervalo máximo de 60 ms. Con un canto solicitado por USB, memoria libre de 193.200 bytes al inicio y al final, mínimo de 193.044. Sin reinicios en la muestra. No llegó a aparecer un cartel ni un canto espontáneo durante ese intervalo.

## Recuperar la versión

Descomprimir `~/ESP32/BITO-1.1.zip` en una carpeta nueva. Desde la subcarpeta `BITO`, con Arduino CLI 1.6.1 y Arduino-ESP32 4.0.0, verificar la copia, cerrar el monitor y confirmar el puerto antes de cargar. La carga reemplaza el programa activo.

```bash
shasum -a 256 -c SHA256SUMS
arduino-cli board list
arduino-cli upload -p /dev/cu.usbmodem101 --fqbn esp32:esp32:esp32c6:FlashSize=16M,CDCOnBoot=cdc --input-dir "$PWD/build" .
```

Para recompilar en otra carpeta de salida con Adafruit GFX 2.0.1, ST7735/ST7789 1.12.0 y BusIO 1.17.4:

```bash
arduino-cli compile --fqbn esp32:esp32:esp32c6:FlashSize=16M,CDCOnBoot=cdc --libraries /Users/fer/ESP32/arduino-libs --build-path "$PWD/recompilado" .
```

## Prueba física pendiente

Durante varios días observar si aparecen reinicios, rastros al desaparecer lágrimas o carteles, gestos perdidos durante el canto o silencios demasiado largos. Evaluar volumen y frecuencia de las intervenciones. La prueba de estabilidad no mide autonomía de batería.
