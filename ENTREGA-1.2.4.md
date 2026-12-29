# BITO 1.2.4 · una tarde pensativa

Cargada y probada en la placa. Fer confirmó la recuperación espontánea. El registro USB mostró pensamiento, tristeza, recuperación y vuelta a la base, con felicidad 70 y heap de 179.748 bytes. Respaldo verificado previo al diagnóstico de arranque: `~/ESP32/BITO-1.2.4.zip`. Se mantiene la medición de 1.2.3 con `BITO_ENSAYO_BLOQUEO=false`. Fer pospuso la descarga prolongada. No se ha validado la recarga.

## Funcionamiento

`bito_animo.h` acumula diferencias de `millis()` en vigilia tranquila. Cada 45–90 minutos elige entre seguir igual, explorar durante 12 s o pensar durante 20 s. Un tercio de las secuencias pensativas continúa con tristeza leve durante 1–3 min. La recuperación natural dura 8 s. Ajustes en `bito_config.h`.

`BITO.ino` mezcla la expresión con la pose base sin restar felicidad. Al pensar, BITO baja la mirada y mueve la hoja izquierda. Los contactos pausan el episodio y una caricia lo termina con la respuesta habitual. El sueño, la somnolencia y la batería baja lo cancelan. La selección de carteles y cantos usa la emoción visible. No se añade un turno de mensaje ni se altera el historial.

## Protocolo físico (pendientes `g`, gestos y transición nocturna)

1. Configurar una hora diurna. Por USB a 115200 enviar `p`. Espera a que termine cualquier cartel, canto o gesto. En `!`, `ensayo_p=1` indica espera; `animo` vale 0 base, 1 exploración, 2 pensamiento, 3 tristeza y 4 recuperación.
2. Sin tocar, comprobar 20 s de pensamiento, 60 s de tristeza leve sin lágrimas y 8 s de recuperación. Observar si el ánimo se entiende sin texto. Durante la tristeza, `g` no debe iniciar una canción alegre.
3. Repetir con `p` y acariciar la cabeza durante la tristeza. Verificar sonrisa, relajación de las cejas y que la tristeza no vuelva. Probar cosquillas y un toque breve para comprobar la pausa.
4. Durante otro episodio, ajustar a 23:30. Debe pasar al sueño en silencio. Al volver de día no debe reanudar el episodio anterior. Comprobar memoria y fluidez con `!`.

## Verificación

Pasaron `tests/animo.cpp` y las regresiones de reloj, descanso, movimiento, energía simulada, mensajes, toque y canto. Arduino CLI 1.6.1 / Arduino-ESP32 4.0.0: programa 439.906 bytes (33 %), globales 21.892 bytes (6 %). SHA-256 de `build/BITO.ino.bin`: `1fb0d3f8388cf3a9b60c793d50733c98a6b383ff0f2a95bb41bec82d82ca0592`.

Para recuperar la versión probada usar `~/ESP32/BITO-1.2.2.zip` y las instrucciones de `ENTREGA-1.2.3.md`. La compilación de calibración se conservó aparte en `~/ESP32/BITO-1.2.3-calibracion.zip` con 42 archivos verificados.
