# BITO 1.9.1 · El menú a cualquier hora y versitos más seguidos

Fer pidió que el menú funcione siempre, también de noche. En la 1.9.0 no se abría de 22 a 8. **No está compilada para la placa ni cargada.**

- De noche, «-» lo despierta y abre el menú, aunque la pantalla esté apagada y el chip suspendido. Todas las opciones funcionan igual, con sonido.
- Se queda despierto mientras dure lo que se eligió. Un minuto después de lo último, bosteza y se vuelve a dormir. Si nadie elige nada, también.
- En ese rato no hace nada por su cuenta: ni juegos, ni canciones, ni carteles al azar, ni pide comida. Responde a las caricias y al «+» como de día.
- Si se eligió algo antes de las 22, no se corta al llegar la hora de dormir. Se duerme al terminar.
- Sin tocar el «-», la noche sigue igual: en silencio, y sacudirlo lo despierta 30 s.
- No se abre mientras es un huevo ni cuando la pantalla está pidiendo la hora.
- `!` agrega `velada`. `-` por serie también lo despierta de noche.

## Versitos

- Entre que se va una frase y aparece la otra pasan 4 s (`BITO_VERSO_PAUSA_MS`), antes entre 8 y 16. Son unas 40 por lectura completa. Si en el medio canta, la siguiente espera a que termine.

## Pruebas

- Pasaron los veintinueve ejecutables locales, en uso normal y en ensayo.
- Con el `loop()` real: cantar a las 2, abrir sin elegir a las 3, regalo y tormenta a las 23:30, libro a las 4, planta a la 1, tormenta que cruza las 22 y canción que termina antes de las 8. Siempre volvió a dormirse.

- Compila y enlaza completo con el core oficial 3.3.5 para ESP32-C6 y Adafruit GFX. La tabla `HZ` de `bito_inventiva.h` ahora se llama `FRECUENCIAS`: chocaba con una macro del sistema.

Pendiente en la placa: probar el «-» con el chip suspendido. No cambian ficha de vida, claves NVS ni particiones.
