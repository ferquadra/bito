# BITO 1.4.3 · Prueba de oído

Fer no cargó el ensayo de oído. Pidió avanzar a las simulaciones del punto 3 y seguir. En placa permanece 1.4.2. Respaldo `~/ESP32/BITO-1.4.2.zip`, 71 archivos, sin NVS.

## Qué cambia

No hay títulos en la pantalla. Por USB, `u` reproduce la siguiente pieza del ensayo y solo la serie dice `oido`, tema, variante y si es fragmento.

1. Las tres primeras `u` son las bases enteras de A, B y C.
2. Las nueve siguientes son fragmentos mezclados: variantes 2, 5 y 8 de cada tema.

La meta propuesta es que Fer reconozca al menos 7 de 9 fragmentos. Comparar dos individuos queda para cuando se autorice otra vida. Las 1.200 selecciones ya se simularon en 1.4.2.

## Compilaciones

Pasaron los doce ejecutables locales. Globales: 23.068 bytes.

- Normal `build`: 468.460 bytes de sketch, archivo 468.720. SHA-256 `881ff193ec41f2c0d8fab671c47c4b1b09d4ae5c0260b550a1e833da882694e1`.
- Ensayo `build/ensayo`: 468.664 bytes de sketch, archivo 468.912. SHA-256 `e9507fcfe4a0a0be8102ef8ff9d937441f84490021faa76f46ce321e01bfbbf1`.

## Simulación local del punto 3

`tests/seleccion.cpp` pasó cinco veces. Por cada favorito, 1.200 selecciones: ningún tema se repite seguido, cada tema sale 400 veces y cada una de sus ocho variantes, 50. El ánimo que no está contento no gasta el turno. El audio queda cerrado sin hora, con el editor abierto, a las 22:00 y a las 07:59; se abre a las 08:00 y a las 21:59. Un gesto interactivo interrumpe la canción; un canto automático no. En este individuo la pieza más larga dura 17.387 ms de día juvenil, 19.386 ms en vejez y el fragmento más largo 2.815 ms.

Siguen sin placa: la escucha de 7 de 9, el segundo individuo, carteles, caricias, cosquillas, FPS y memoria frente a 1.1.
