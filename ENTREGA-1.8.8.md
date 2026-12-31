# BITO 1.8.8 · Versitos mientras lee

Fer pidió que, mientras lee, invente frases al azar con reglas gramaticales, como «El sol es la vida» o «Noche siempre audaz». Las lee en voz alta, en el globo de siempre. **No está compilada para la placa ni cargada.**

## Cómo lee

- La primera frase sale a los 6 s de abrir el libro, con un solo trino. Las demás, en silencio.
- Cada frase queda 18 s. La siguiente llega entre 8 y 16 s después. Son unas 30 por lectura completa.
- El cuerpo acompaña las sílabas. Una de cada cuatro frases le da risa o te mira.
- Si le toca cantar, espera a que termine la frase, canta y sigue leyendo.
- Al tocarlo guarda el libro y la frase se va.

## Reglas (`bito_versos.h`)

- 42 nombres con género, plural y familia, 20 cualidades, 14 acciones y diez moldes.
- Artículo y cualidad concuerdan con el nombre. Las parejas mezclan familias distintas.
- No junta palabras de la misma raíz, como «la risa ríe».
- No repite el molde anterior, los últimos seis nombres ni las últimas cuarenta frases.
- Solo usa frases que entran en el globo. Cargando, el globo es más angosto y usa las cortas.
- Hay 19.004 frases correctas posibles y 7.027 entran en el globo (2.227 con la cinta de carga).

## Serie

- `&` escribe diez versitos por serie. `$` abre o guarda el libro. `!` agrega `versos`.

## Pruebas

- Pasaron los veintisiete ejecutables locales, en uso normal y en ensayo. `tests/versos.cpp` revisa concordancia y repeticiones en 20.000 frases.
- Con el `loop()` real, una lectura entera dio unas 30 frases y un solo trino, al comienzo.
- Las canciones siguen en unas 42 por día y los juegos en 62.

Pendiente en la placa: compilar, cargar y verlo leer. No cambian ficha de vida, claves NVS ni particiones.
