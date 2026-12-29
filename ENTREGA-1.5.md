# BITO 1.5 · La primera merienda

Simulaciones de 1.4.3 hechas. Fer autorizó la carga. En placa está el ensayo 1.5: misma vida `23c1a051c26422be`, vejez, `rapido=1`, merienda en calma. Tras la carga pide la hora (`ajuste=1`, `sonido=0`). Respaldo `~/ESP32/BITO-1.4.2.zip`. Hall y el volcado de fábrica siguen intactos.

## Qué cambia

El apetito cuenta solo la vigilia desde la última comida del mismo individuo. El sueño lo pausa. El huevo no come. Un individuo ya nacido empieza a contar al cargar esta versión. No hay deuda ni castigo.

1. A los 20 min de vigilia, BITO baja la mirada y acerca una mano a la pancita unos 2 s. Entre indicios hay varios minutos de calma.
2. A los 30 min, si la escena está libre, agita una hoja y cae una frutilla roja hasta la mano, a la derecha del cuerpo y debajo del cartel.
3. La ofrece unos 25 s. Si nadie la toma, la guarda y vuelve a ofrecerla tras 3–5 min. Tras una ausencia larga presenta una sola oferta.
4. Un toque breve sobre la fruta, con contacto y suelta, la lleva a la boca. Dos mordiscos la achican. Al tragar cuenta una sola comida, sonríe y emite el trino de alegría. Un dedo que ya estaba apoyado no acepta la oferta. Un deslizamiento sigue sirviendo para caricia o cosquillas.
5. A los 60 min, en un turno normal de cartel, puede aparecer «Tengo hambrita». El sueño y la batería baja siguen primero.

En el ensayo de incubación los plazos de hambre son 20, 30 y 60 s; la oferta dura 8 s y la nueva espera 5–10 s.

Por USB, `!` informa fase, hambre y comidas. El apetito se guarda en la clave `m` del mismo espacio NVS que la vida.

## Compilaciones

Pasaron los trece ejecutables locales, incluida la merienda en tiempos normales y de ensayo.

- Normal `build`: 472.540 bytes de sketch, archivo 472.800. SHA-256 `654ede45f9a6a096f14888207d83871f15df562e5518df8688a320a0dd0b93bc`. Globales: 23.116 bytes.
- Ensayo `build/ensayo`: 472.726 bytes de sketch, archivo 472.976. SHA-256 `b2f8bcd474fdf2f829c46d5bdf468894cb197d88d9b45c2d7589ecb68c2dcdf7`.

## Prueba física

Fer vio primero la oferta irse sola. Tras corregir la suelta y volver a cargar, confirmó la comida: «Perfecto». Serie: hora confirmada, `sonido=1`, `comidas=1`, `cuidados=12`, `merienda_fase=0`. Después pidió cerrar 1.6 y 1.7 sin más pruebas intermedias. Ver `ENTREGA-1.7.md`.

