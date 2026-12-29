# BITO 1.4.2 · Cuándo y cómo canta

Ensayo cargado. Fer pidió avanzar sin ensayar 1.4.1 en placa y cargar después. Tras la carga: misma vida `23c1a051c26422be`, vejez, `BITO 1.4.2`, `generador_musica=2`, `variantes=8`. Fer confirmó la hora. `sonido=1`. `h` terminó en 13,6 s, frente a 12,2 s en 1.4.0, coherente con el 12 % de vejez. Fer confirmó que se reconoce, más pausado, y pidió avanzar. Respaldo `~/ESP32/BITO-1.4.1.zip`, 70 archivos, sin NVS.

## Qué cambia

Los trinos siguen cada 2–6 min y la canción cada 3–5 cantos elegibles. No aumenta la frecuencia. Si el ánimo no está contento, la canción se pospone y el contador no corre: no se acumula deuda.

`Turno` sortea los tres temas por bloques sin reposición. El favorito abre el bloque, salvo que repita el último tema del bloque anterior. Cada tema rota sus ocho variantes. En la niñez se oye solo la primera frase. En la vejez el tempo baja y las pausas se alargan un 12 %, con las mismas notas. El contacto sigue cortando la nota en curso. El silencio de 22:00 y la energía crítica no cambian.

Por USB, `h`/`i`/`j` y `k`–`q` siguen disponibles para escuchar una pieza concreta. La prueba de oído de 1.4.3 queda pendiente.

## Compilaciones

Pasaron los doce ejecutables locales, incluidas 1.200 selecciones sin repetición inmediata, cobertura pareja de temas, rotación de variantes y un tema más largo en vejez sin cambiar alturas. Globales: 23.060 bytes.

- Normal `build`: 467.928 bytes de sketch, archivo 468.176. SHA-256 `6d8c75d62526498ebc2df89dd876be68d7e641652898bcdf1032a53ce00a6d01`.
- Ensayo `build/ensayo`: 468.132 bytes de sketch, archivo 468.384. SHA-256 `6f3e3726c0ca1b612d09219cb1b6746b463bd0492f4ac972d17dcc40ca246e9d`.
