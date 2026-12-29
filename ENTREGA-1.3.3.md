# BITO 1.3.3 · Tres composiciones desde el nacimiento

Ensayo cargado en la placa. El individuo `23c1a051c26422be` conservó vejez, hojas doradas y diez cuidados. Fer confirmó que `h`, `i` y `j` se distinguen entre sí y de la canción de siempre. Respaldo `~/ESP32/BITO-1.3.2.zip`, 64 archivos comprobados, sin NVS.

## Qué cambia

`bito_partitura.h/.cpp` compone y guarda tres partituras por individuo. Cada nota lleva grado relativo, duración, silencio y número de frase. El generador v1 y las semillas `temas[0..2]` no cambian. El libro ocupa 896 bytes, con formato, CRC e identidad. Se guarda en la clave `p` del mismo espacio NVS que la ficha (`bito_ensayo` o `bito_vida`). Si el libro falta, está dañado o pertenece a otra vida, se recompone y se vuelve a guardar.

Los tres temas no son transposiciones de la canción de 1.1:

- Tema 1 · tres notas cortas que suben y una larga, con respuesta y cierre.
- Tema 2 · salto amplio, silencio y dos notas cortas.
- Tema 3 · nota sostenida y descenso por pasos.

`g` y el primer motivo del nacimiento siguen usando la canción de 15 s de 1.1. Los trinos cortos no cambian. En juventud y vejez, cada 3 a 5 cantos elegibles suena uno de los tres temas, empezando por el favorito y rotando. En la niñez esos mismos temas se oyen solo como primera frase. Por USB, `h`, `i` y `j` piden los temas 1, 2 y 3. El silencio nocturno, el editor y el bloqueo de `g` con emoción seria siguen iguales.

Quedan para 1.4 las ocho variantes, el sorteo sin reposición, el tempo de vejez y la prueba de oído.

## Compilaciones

Pasaron los doce ejecutables locales y cinco repeticiones de partitura, ánimo, incubación, identidad, crecimiento y mensajes. Arduino ESP32-C6, 16M, CDC. Globales: 23.028 bytes.

- Normal `build`: 464.762 bytes de sketch, archivo 465.008. SHA-256 `e8c6c63473f981f3d0d5df9af6bfd607920f98396ccf264238f09b924233c08c`.
- Ensayo `build/ensayo`: 464.908 bytes de sketch, archivo 465.168. SHA-256 `aa466c0ee45467b9562b2d279f9643012cbd64a112c782b2f1a0de3cdf3c4212`.

Compilar primero el normal y después el ensayo con `--build-property compiler.cpp.extra_flags=-DBITO_PRUEBA_INCUBACION`.

## Verificación y prueba física

1. Antes de cargar, `vida=23c1a051c26422be`, `etapa=3`, `oro=100`, `cuidados=10`, `BITO 1.3.2`. Tras cargar el ensayo sin PWR: misma identidad, `origen=rtc`, `BITO 1.3.3`, `temas=3`, `temas_nvs=1`, `dur_ms=12102,11664,15315`, `notas=34,32,23`, `frases=8,8,6`.
2. `h`, `i` y `j` terminaron en 12,7 s, 11,8 s y 15,4 s. Fer confirmó que se distinguen entre sí y de la canción de siempre.
3. `~R~` recuperó la misma vida, `rev=16`, `cuidados=10` y el mismo libro (`dur_ms=12102,11664,15315`, `temas_nvs=1`).
4. En vigilia, tras varios `Canto: reposo` y `Canto: mensaje`, apareció `Canto: tema 2` y terminó en `Fin cancion`. Fer lo reconoció y pidió avanzar. El corte por toque o caricia no se ensayó aparte.
