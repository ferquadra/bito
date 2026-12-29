# BITO 1.8.4 · Melodías inventadas y salida al baño

Fer pidió que BITO invente música respetando normas musicales y que vaya al baño una vez por día. **No está compilada para la placa ni cargada.** Las ideas para más adelante están en `ideas.md`.

## Melodías inventadas

- Una de cada tres canciones es nueva (`BITO_INVENTADA_CADA`). Las otras dos siguen siendo las suyas.
- `bito_inventiva.h` arma 60 candidatas y canta la más cantable. Trabaja de a un intento por cuadro. Si no terminó, canta una de las propias.
- Reglas: pentatónica, 4/4 o 3/4 exactos, nota del acorde en cada primer tiempo, pregunta abierta, respuesta que empieza igual y cierra en la tónica, contraste más agudo y regreso.
- En la niñez y al atardecer tiene cuatro frases. En la juventud y la vejez, seis u ocho. Desde las 20 es más lenta y en menor.
- Usa la voz del individuo. No se guarda en NVS y evita repetir los últimos seis comienzos.

## Baño

- Una vez por día, en un momento al azar entre las 11:30 y las 13:30.
- 5 s de apuro, sale caminando, deja el cartelito «Fui al baño» durante 7 min, vuelve y se lava las manos.
- No corta juegos, comida, canciones, carteles ni mimos. Si no encuentra un momento libre antes de las 13:30, ese día no va.
- Afuera contesta los toques con «¡Ocupado!» o «¡Ya voy!». No cuentan como mimo.
- Mientras no está no hay juegos, plantas, cantos ni carteles. El apetito sigue corriendo y la celebración de carga espera.
- Si se reinicia después de haber ido y se vuelve a confirmar la hora antes de las 13:30, puede ir otra vez.

## Serie

- `x`: canta una melodía inventada, si ya hay una lista y no suena nada.
- `z`: va al baño ahora, si está libre. Cuenta como la salida del día.
- `!` agrega `inventadas`, `candidatas`, `bano`, `bano_hecho` y `bano_segundo`.

## Pruebas

- Pasaron los veintidós ejecutables locales, en uso normal y en ensayo. `tests/inventiva.cpp` revisa las reglas en 1.200 melodías.
- 20 días de 14 h simulados con el `loop()` real: unas 37 canciones por día, 12 inventadas. Fue al baño 19 o 20 de los 20 días. El silencio más largo fue de 19 min, por la salida al baño.
- Salida completa simulada con el táctil en los dos tamaños, sin errores de memoria.

Pendiente en la placa: compilar, cargar, escuchar una melodía con `x`, ver la salida con `z` y medir cuadros por segundo. No cambian ficha de vida, claves NVS ni particiones.
