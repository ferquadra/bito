# BITO 1.8.2 · Canto con vida propia

Fer notó que cantaba muy poco. Pidió que las canciones no dependan de los mimos y que el sensor de movimiento no interrumpa nada. También pidió juegos más largos, para poder verlos sin estar mirando siempre. **No está compilada para la placa ni cargada.**

## Canto

| Ajuste | 1.8.1 | 1.8.2 |
| --- | --- | --- |
| Espera entre cantos | 8–60 min según el modo | 6–12 min siempre |
| Canción | 1 de cada 3–5 cantos, solo tras un mimo | 1 de cada 2–3, en cualquier modo |
| Canción en la niñez | 2 frases | 4 frases |

Los mimos y el modo ya no cambian la espera ni habilitan canciones. Un gesto sobre la pantalla sigue pudiendo cortar una canción para responder. Los valores están en `bito_config.h`.

## Juegos

Cada juego repite su parte central en rondas. Las duraciones salen de `BITO_JUEGO_*_RONDAS`, en `bito_config.h`: se pueden cambiar sin tocar la coreografía.

| Juego | 1.8.1 | 1.8.2 | Rondas extra |
| --- | --- | --- | --- |
| Mariposa | 24 s | 70 s | 2 |
| Pelota | 20 s | 64 s | 3 |
| Burbujas | 28 s | 55 s | 1 |
| Avioncito | 24 s | 70 s | 4 |

La espera entre juegos es de 5–9 min en todos los modos. Antes era de 12–20 min en tranquilo, y no jugaba solo en los 10 min siguientes a un mimo. En la simulación hace unos 91 juegos por día y juega cerca del 11,5 % del tiempo, con o sin mimos. No se midió el efecto en la batería.

## Movimiento

El acelerómetro no distingue un paseo de una mano que lo sostiene.

- Moverlo ya no corta juegos ni frena la planta.
- La vuelta es silenciosa. Sonríe solo si no hay un juego ni una comida en curso.
- El cambio de ánimo que provoque espera a que termine el juego.
- Sigue contando el paseo en los recuerdos, y puede mostrar «Fuimos de paseo».

## Pruebas

Promedio por día de 14 h en niñez, 20 días simulados con el `loop()` real y audio simulado:

| Situación | Canciones 1.8.1 | Canciones 1.8.2 | Cantando 1.8.2 |
| --- | --- | --- | --- |
| Sin mimos | 0 | 36,5 | 320 s |
| Un mimo cada 60 min | 3,0 | 36,9 | 322 s |
| Un mimo cada 25 min | 5,4 | 36,6 | 321 s |
| Movido 20 s de cada 45 s, sin mimos | sin medir | 37,6 | 328 s |

El silencio más largo fue de 13 min. Pasaron los veinte ejecutables locales en uso normal y en ensayo. No cambian volumen, silencio nocturno, melodías, ficha de vida ni NVS.

Pendiente: compilar con `arduino-cli`, cargar y escuchar en uso real.
