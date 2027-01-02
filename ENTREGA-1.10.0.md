# BITO 1.10.0 · Preguntar

Fer pidió una opción «Preguntar» para que BITO cuente cómo está, con números grandes, dibujos y barras. Sirve para jugar y también para revisar el aparato. **Compila y enlaza con el core oficial 3.3.5. No está cargada en ningún dispositivo.**

## Menú

- Nueve opciones en páginas de cinco. Al pasar la quinta cambia la página entera; dos puntos indican cuál es.
- Página 1: Preguntar, Regalo, Cantar, Planta, Libro. Página 2: Tormenta, Jugar, Siesta, Baño.
- **Jugar** empieza uno de los cuatro juegos. **Siesta** lo duerme en el momento, aunque lo tengan en la mano; cuando se apaga la pantalla, moverlo lo despierta como siempre. **Baño** es el de siempre, con sus 7 minutos; si va por la mañana, el del mediodía igual ocurre.

## Preguntar (`bito_preguntar.h`)

- Nombre, hambre, energía, felicidad, edad, mimos y regalos. Cuatro segundos cada una. Un toque o «+» adelanta, «-» sale.
- El hambre va de 0 a 100 % en cuatro horas despierto: más alta es peor. Energía y felicidad, al revés. Verde, naranja y rojo según la urgencia.
- Al final anuncia qué va a hacer y lo hace: «¡Ahora a cantar!», «¡Ahora a jugar!», «¡Ahora a leer!» o «Ahora voy a caminar». Al azar, sin repetir el último. Un toque o «+» lo adelanta; «-» corta y no hace nada.
- Con la planta a la vista solo puede cantar. Sin sonido no canta. Con batería baja no anuncia nada.
- La caminata va de punta a punta doce veces, algo más de un minuto, y termina en el centro. Un dedo encima la corta.
- La energía se estima desde el voltaje, de a 5 %. Cargando no muestra número: dice «¡Estoy cargando!».
- La edad cuenta solo el tiempo encendido, desde que nació. El primer día va en horas.
- Dedo apoyado 3 s: pantalla técnica con versión, vida, voltaje, cuadros por segundo, memoria, apagones, tiempo encendido y récord. Un toque la cierra.

## Diario (`bito_diario.h` y `.cpp`)

- Cuenta apagones, tiempo encendido, récord, mimos, regalos, canciones, libros y tormentas. Sobrevive a los apagones.
- **Usa un espacio propio, `bito_diario`.** No lee ni escribe en `bito_vida`. Si fallara, la vida no se entera.
- Un apagón se reconoce porque falta la marca de `bito_arranque.h`, que se pierde sin energía. Dormir, reiniciar y actualizar por USB no deberían contar.
- Guarda cada 15 min, al dormirse y antes de bloquearse por batería. Un corte brusco puede perder hasta 15 min de cuentas.
- Arranca en cero, salvo los mimos: toma los cuidados que la ficha ya tenía contados.
- Un BITO nuevo en el mismo aparato empieza sus mimos y regalos de cero. Los apagones y el récord siguen.
- `!` agrega la línea `diario`.

## Versitos (`bito_versos.h`)

- De 42 a 243 nombres: más animales, planetas con nombre propio, comidas, personajes, cosas y naturaleza. También más verbos, cualidades y lugares.
- Seis moldes nuevos: saludos («¡Hola, pulpo!»), lugares («Un koala a upa»), cuentos («Soñé con Saturno»), rimas («El mago y el lago»), comparaciones y preguntas («¿Cuándo duerme el sol?»).
- De 7.027 a 165.853 frases distintas que entran en el cartel, contadas una por una.
- Las reglas de género, plural y redundancia siguen. Los planetas van sin artículo. Recuerda las últimas 120 frases para no repetirlas.

## Cara triste

- Las cejas de pena estaban dibujadas al revés y parecían de enojo. Corregidas en todas las caras tristes.

## Pruebas

- Pasaron los treinta ejecutables locales, en uso normal y en ensayo.
- Con el `loop()` real: todas las opciones nuevas de día y de noche, con planta, leyendo y con el aparato en la mano, sin errores de memoria.

Pendiente en la placa: que un apagón real sume uno, y que dormir o actualizar no sume. No cambian ficha de vida, claves existentes ni particiones.
