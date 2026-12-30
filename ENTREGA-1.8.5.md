# BITO 1.8.5 · Música más rica y emociones de la niñez

Fer pidió que invente una canción 45 segundos después de cada caricia y que la música sea menos pentatónica, con sostenidos. También se corrigieron frases que salían a destiempo y se sumaron emociones en la niñez. **No está compilada para la placa ni cargada.**

## Canción después de una caricia

- 45 s después de una caricia en la cabeza canta una melodía inventada (`BITO_CANCION_CARICIA_MS`). Las caricias que lleguen en el medio no estiran la espera.
- Mientras espera no empieza solo un juego, una planta, el baño ni otro canto. Si justo está ocupado, canta al terminar.
- No canta con el sonido en silencio ni con poca batería. El canto espontáneo sigue con su ritmo propio.

## Melodías inventadas

- Escala completa de siete notas, mayor o menor, sobre progresiones de cuatro acordes por frase.
- Sostenidos por dominantes secundarias, menor armónica y notas de paso. Siempre resuelven medio tono arriba. Cada melodía tiene de uno a cuatro.
- Respuesta con cadencia dominante-tónica, sin saltos de tritono. Ritmos sincopados, corcheas con balanceo, vals de 16 compases y transporte de hasta tres semitonos.
- Ahora son una de cada dos canciones espontáneas. Las tres melodías propias y los trinos siguen siendo pentatónicos.

## Frases

- «¡Qué rica fruta!» sale siempre al terminar de comer y nunca por sorteo.
- «Canté una canción» solo en los 2 minutos posteriores a una canción completa.
- «Fuimos de paseo» se quitó: el sensor no distingue un paseo de una mano. El recuerdo se sigue guardando.

## Emociones de la niñez

`bito_momentos.h`: curioso, sorprendido, con vergüenza y entusiasmado, de 5 a 9 s, cada 8 a 16 min y sin repetir la anterior. No cambian la felicidad. Solo en la niñez, de 8 a 20, y sin cortar nada. Un contacto las termina.

## Serie

- `x` canta una inventada, `y` muestra la próxima emoción y `z` lo manda al baño.
- `!` agrega `momento` y `cancion_pendiente`.

## Pruebas

- Pasaron los veintitrés ejecutables locales, en uso normal y en ensayo. `tests/inventiva.cpp` revisa las reglas en 1.200 melodías.
- Con el `loop()` real, 60 caricias en momentos al azar: cantó entre 45,0 y 45,1 s después.
- 20 días simulados: 36 canciones por día sin caricias, 48 con una por hora y 63 con una cada 25 min.
- El sketch completo compila en la PC con prototipos ubicados como los de Arduino, sin errores de memoria.

Pendiente en la placa: compilar, cargar, escuchar y medir cuadros por segundo. No cambian ficha de vida, claves NVS ni particiones.
