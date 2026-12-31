# BITO 1.8.9 · Regalos con el botón «+»

Un pedido especial: que, al apretar el botón «+» de la derecha, le caiga un regalo a BITO desde ese lado. Incluye los versitos de la 1.8.8, que no se cargó por separado. **No está compilada para la placa ni cargada.**

## Cómo es

- Cae un paquete por la derecha, rebota y BITO lo mira. Tiembla, le salta la tapa y sale una sorpresa que va a sus manos.
- Seis sorpresas: peón de ajedrez, caballito de mar, autito, barquito de papel, corazón y estrella. Salen todas antes de repetir y nunca dos iguales seguidas.
- Dice «¡Gracias!» con líneas de colores que salen de atrás, trina y la guarda. Dura 8,4 s.
- Suma 10 de felicidad (`BITO_FELICIDAD_REGALO`), como una caricia.
- Cada pulsación es un regalo. Si aprieta varias veces, quedan hasta tres en espera.

## Si estaba haciendo otra cosa

- Leyendo guarda el libro. Jugando corta el juego. Paseando frena.
- En la tormenta lo recibe igual, contento, y después vuelve a enojarse.
- En el baño contesta y el regalo lo espera hasta que vuelve.
- En la siesta lo despierta, dice «¡Volviste!» y recibe el regalo.
- De noche y en el huevo no hay regalos.

## El botón

- Vale una pulsación de 25 ms a 2,5 s, al soltar. Si queda apretado en una mochila, no cuenta.
- «+» y «-» juntos durante 3 s siguen abriendo el ajuste de hora, sin regalo. Con el ajuste abierto, «+» cambia la hora como siempre.

## Serie

- `+` pide un regalo. `!` agrega `regalo`, `tipo`, `recibidos` y `en_cola`.

## Pruebas

- Pasaron los veintiocho ejecutables locales, en uso normal y en ensayo. `tests/regalos.cpp` revisa el botón, el sorteo, el recorrido y el dibujo.
- Con el `loop()` real: quieto, paseando, leyendo, jugando, en la tormenta, en el baño y en la siesta. Cuatro seguidos, sin errores de memoria.

Pendiente en la placa: compilar, cargar y probar el botón. La cuenta de regalos no se guarda al apagarse. No cambian ficha de vida, claves NVS ni particiones.
