# BITO 1.8.6 · Brillo bajo y siesta para ahorrar batería

Fer pidió que BITO tenga siempre 4 horas de actividad, que se suspenda si nadie lo toca ni lo mueve y que despierte al moverlo o tocar la pantalla. **No está compilada para la placa ni cargada.**

## Regla

- 2 h sin contacto ni movimiento (`BITO_TENUE_MS`): la pantalla baja a cerca de un tercio (`BITO_BRILLO_TENUE`, 90 de 255) en 4 s. BITO sigue cantando y jugando.
- Un toque, un botón o un movimiento devuelven el brillo pleno en 0,3 s. Con la carga detectada no baja.
- 4 h sin contacto ni movimiento (`BITO_SIESTA_MS`): avisa «Me hago una siestita», bosteza y se duerme. A los 45 s se apaga la pantalla y se suspende el chip.
- Un toque en la pantalla, un botón o cualquier movimiento lo despiertan y dan otras 4 h. Se estira, dice «¡Volviste!» y trina.
- Despierto, cada toque, botón o movimiento vuelve a empezar las 4 h. También empiezan a las 8, al despertar de la noche.
- No corta juegos, canciones, carteles ni el baño: espera a que terminen.
- Con la carga detectada no duerme siesta. Las 4 h cuentan desde que se desenchufa.
- El huevo no duerme siesta. La noche, de 22 a 8, sigue igual: solo despierta por 30 s si lo sacuden.
- Durante la siesta no canta, no juega ni aumenta el hambre. La edad sigue corriendo.
- El dedo que lo despierta no cuenta como caricia.

## Detalles técnicos

- `Suspension::dormir` recibe el pin del táctil (GPIO5) solo en la siesta. El CST816 avisa con pulsos bajos.
- En la siesta el QMI8658 despierta con su umbral de 140 mg, sin exigir la sacudida doble de la noche.
- Despierto, `Quietud` compara con la última posición quieta y no mide mientras suena el parlante.

- La luz tenue usa PWM de 5 kHz en GPIO6. Plena o apagada, el pin común, como antes.
- El detector de carga espera 20 s después de un cambio de brillo, para no confundir la recuperación de la batería con un cargador.

## Serie

- `#` empieza una siesta de prueba, aunque esté enchufado. Al suspender el chip se corta el USB hasta que despierta.
- `luz` en `!` pasa a ser el nivel, de 0 a 255.
- `!` agrega `siesta`, `cabeceo`, `sin_contacto_s`, `limite_s` y `desperto` (pantalla, movimiento o boton).

## Pruebas

- Pasaron los veinticuatro ejecutables locales, en uso normal y en ensayo.
- Días simulados con el `loop()` real: sin contacto baja el brillo a las 10:00 y se duerme a las 12:00. Despertado a las 15:00, vuelve a dormirse a las 19:00. Un movimiento a las 10:00 corre la siesta a las 14:00.
- Movimiento durante el bostezo y recién dormido, y siesta que llega a la noche: sin errores de memoria.

Pendiente en la placa: compilar, cargar, confirmar que la pantalla lo despierta con el chip suspendido comprobar que la luz tenue no parpadea y medir la batería. No cambian ficha de vida, claves NVS ni particiones.
