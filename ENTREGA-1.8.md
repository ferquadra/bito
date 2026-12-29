# BITO 1.8 · Autonomía y cuatro juegos silenciosos

Fer pidió la carga. En placa está la 1.8 normal. Recuperó la vida `cc122ccf63ce64ea`. Hall y el volcado de fábrica no se tocaron.

## Resguardo de la 1.7

Fuentes y binarios de la revisión de continuidad: `~/ESP32/BITO-1.7-continuidad/` y `~/ESP32/BITO-1.7-continuidad.zip`. El binario normal coincide con el cargado: SHA-256 `528c1be34dea862dbafcaeb4a5ffa25c3feb9e66f0b5098103e24d716cc04321`. La partida sigue en `~/ESP32/BITO-vida-20261229/`. Un ZIP del sketch no resguarda NVS.

## Qué cambia respecto de 1.7

Los carteles cotidianos salen en silencio. Los sonidos de caricia, cosquillas, toque y comida se conservan. El pedido de afecto queda limitado a uno cada 120 min de vigilia, y solo en modo social. El apetito arranca a las 2 h, la planta a las 3 h y «Tengo hambrita» una sola vez desde las 4 h. La manzana permanece 10 min. Si la ignoran, vuelve a ofrecerse a los 30–60 min, en silencio. Los tres tonos de la maceta solo suenan en la primera oferta del ciclo y en modo social.

Hay tres modos internos: social hasta 10 min desde el último contacto intencional, independiente hasta 30 min y tranquilo después. Un arranque o un despertar sin gesto empieza independiente. El paseo, el cargador y un roce fallido no reinician la cuenta.

En independiente y tranquilo pueden aparecer, de a uno, mariposa, pelota, burbujas o avioncito. De 20:00 a 21:30 solo mariposa o burbujas. Desde las 21:30 se suspenden. `BITO_JUEGOS=0` deja la autonomía sin escenas.

En niñez las canciones conservan el tema del individuo y tocan las dos primeras frases, no solo la primera. En la vida actual eso pasa de 4 notas y 1,3–2,6 s a 8–9 notas y 3,0–5,4 s. El fragmento de oído sigue en una frase. Juventud y vejez siguen enteras.

Un toque corto en el cuerpo conserva la mirada y el trino. Una de cada cinco veces, al terminar esa reacción, sale un juego. Un toque posterior lo corta. No arranca de noche, con poca batería, durante la comida ni en somnolencia.

La merienda guarda un aviso auxiliar en la clave `h`, asociado al identificador y al inicio de la comida. La 1.7 puede ignorarlo. No se cambió la ficha de vida ni las particiones.

## Valores finales

| Canal | Social | Independiente | Tranquilo |
| --- | --- | --- | --- |
| Trino | 8–20 min | 15–25 min | 35–60 min |
| Pausa de cartel | 15–30 min | 20–35 min | 45–75 min |
| Cartel visible | 45 s | 45 s | 45 s |
| Juego autónomo | no | cada 5–9 min | cada 12–20 min |
| Juego por toque corto | 1 de 5 | 1 de 5 | 1 de 5 |

Pedido de afecto: como máximo uno cada 120 min, también al arrancar. Silencio mínimo entre canales al volverse más activo: 60 s.

## Pruebas

Pasaron los ejecutables locales, incluidos `tests/compania.cpp`, `tests/juegos.cpp` y `tests/jornada.cpp`. El reloj de esas pruebas es inyectable: avanzan milisegundos simulados, incluido el desborde de 32 bits.

En 100 jornadas simuladas de 14 h, con un contacto de 40 s cada 25 min, hubo 361 canciones completas y ninguna partida sin canción. Ese patrón mantiene tramos sociales. Con menos contacto las canciones pueden escasear; no se añadieron reclamos para compensarlo.

Compilación, sin carga:

- Completa `build`: 492.294 bytes de sketch, archivo 492.544. Límite de aplicación 1.310.720. SHA-256 `956e74f7dceabffe4610de5ac632fa3c5bf797f1decbe0c77cbfba7b0f40b55b`. Globales: 23.548 bytes.
- Ensayo `build/ensayo`: 492.478 bytes, archivo 492.736. SHA-256 `fc0032ee05142cbca71885fc301f0d5559247f463079e14af144bed2a747ea9d`.
- Autonomía sola `build/autonomia` (`-DBITO_JUEGOS=0`): 491.588 bytes, archivo 491.840. SHA-256 `af261aebd3b8ee49ef6bdc1b5c00f854e659b17b9ad1b68133a23bf5da98a0b8`.

No hubo medición de cuadro, heap mínimo ni autonomía en placa. Tampoco la observación de 30/90 min ni los dos días de uso familiar. `!` informa `modo`, trinos, canciones, sonido de cartel, hambre, gestos, maceta, pedidos y juego.

## Carga

Antes: `BITO 1.7`, `vida=cc122ccf63ce64ea`, `rev=110`, `cuidados=310`, niñez, `comidas=14`, `paseos=36`, `recuerdos=7`, `touch=1`, hora confirmada, planta visible porque la 1.7 ofrece a los 30 min.

Después: `BITO 1.8`, misma vida, `rev=110`, `cuidados=310`, niñez, `comidas=14`, `paseos=36`, `touch=1`, `juegos=1`, `modo=1` independiente, reloj pendiente. La planta se retiró: con 34 min de hambre la 1.8 todavía no ofrece. Hay que confirmar la hora con un toque.

## Comandos

```bash
cd ~/ESP32/BITO
c++ -std=c++11 tests/compania.cpp -o build/test_compania && build/test_compania
arduino-cli compile --fqbn esp32:esp32:esp32c6:FlashSize=16M,CDCOnBoot=cdc --libraries /Users/fer/ESP32/arduino-libs --build-path /Users/fer/ESP32/BITO/build .
arduino-cli compile --fqbn esp32:esp32:esp32c6:FlashSize=16M,CDCOnBoot=cdc --libraries /Users/fer/ESP32/arduino-libs --build-property compiler.cpp.extra_flags=-DBITO_PRUEBA_INCUBACION --build-path /Users/fer/ESP32/BITO/build/ensayo .
arduino-cli compile --fqbn esp32:esp32:esp32c6:FlashSize=16M,CDCOnBoot=cdc --libraries /Users/fer/ESP32/arduino-libs --build-property compiler.cpp.extra_flags=-DBITO_JUEGOS=0 --build-path /Users/fer/ESP32/BITO/build/autonomia .
```

No ejecutar `~N~`, no borrar NVS y no cambiar particiones.
