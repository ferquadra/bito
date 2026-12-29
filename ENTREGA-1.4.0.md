# BITO 1.4.0 · Tres temas distinguibles

Ensayo cargado. El individuo `23c1a051c26422be` conservó vejez, hojas doradas y diez cuidados. Tras la carga hubo que confirmar la hora. `generador_musica=2`, `temas_nvs=1`, duraciones 12.102, 11.664 y 15.315 ms. `h`, `i` y `j` terminaron en 12,2 s, 11,8 s y 15,4 s. Falta la devolución de oído. Respaldo `~/ESP32/BITO-1.3.3.zip`, 68 archivos, sin NVS.

## Qué cambia

`bito_partitura.h` pasa al generador 2. Cada tema conserva su firma y ahora tiene entrada, respuesta, regreso reconocible y cierre:

- A · Alegría, 12–18 s: tres notas cortas que suben y una larga; final saltarín.
- B · Curiosidad, 10–15 s: salto amplio, silencio y dos notas cortas; pausas desiguales.
- C · Serenidad, 15–22 s: nota sostenida y descenso por pasos; cierre suave.

Antes de tempo, timbre o tonalidad se comparan los primeros seis ataques, normalizados por altura relativa y figura rítmica. Si dos aperturas coinciden, se reintenta hasta cuatro veces y después se usa un patrón alternativo propio: A sube por grados más juntos, B parte más grave y salta más lejos, C sostiene una nota más baja. Las tres piezas no usan el molde de 48 notas de 1.1.

El libro guardado con generador 1 deja de ser válido y se recompone. En este individuo las duraciones del generador 2 coinciden con las ya oídas: 12.102, 11.664 y 15.315 ms. `g`, los trinos, `h`/`i`/`j` y el silencio nocturno no cambian. Las ocho variantes, el sorteo y el tempo de vejez quedan para después.

## Compilaciones

Pasaron los doce ejecutables locales y cinco repeticiones de partitura, canto e identidad. Se comprobaron 256 individuos, aperturas distintas, rangos de duración, rechazo del generador 1 y los patrones alternativos. Globales: 23.028 bytes.

- Normal `build`: 465.492 bytes de sketch, archivo 465.744. SHA-256 `c5cbce0663268901b27d450986500a26db59657c1f31647dfaba1c44a07797fd`.
- Ensayo `build/ensayo`: 465.638 bytes de sketch, archivo 465.888. SHA-256 `493575bde9ac6203237d60165ee1ba6596580218c130b51eaaf0799de460be1e`.

## Prueba física

1. Carga sin PWR: misma vida, `BITO 1.4.0`, `generador_musica=2`. El reloj pidió confirmación; Fer la dio y `sonido=1`.
2. `h`, `i` y `j` sonaron enteros. Fer confirmó que siguen distinguiéndose y que está muy bien.
3. No avanzar a 1.4.1 sin un pedido explícito.
