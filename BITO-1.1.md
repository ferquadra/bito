# BITO — Desarrollo de la versión 1.1

## 1. Contexto del proyecto

Actualmente tenemos funcionando la versión 1.0 de BITO sobre
nuestro dispositivo Waveshare ESP32-C6-Touch-LCD-1.54.

La prueba gráfica fue satisfactoria y el personaje ya tiene
una identidad visual definida que queremos conservar.

Antes de modificar el código, revisar el AGENTS.md existente,
la arquitectura del proyecto, los drivers disponibles y la
implementación actual de las animaciones.

Partir del trabajo existente. Evitar reescribir componentes
que ya funcionan correctamente.

El proyecto debe continuar funcionando completamente offline,
sin WiFi, servicios externos, inteligencia artificial,
credenciales ni dependencias de una API.

Conservar los drivers de hardware desarrollados anteriormente,
aunque algunos todavía no se utilicen.

## 2. Filosofía de BITO

BITO es una pequeña criatura virtual que vive dentro del
dispositivo y está destinada a ser criada y cuidada por un
niño de siete años.

Su personalidad debe ser tierna, curiosa, afectuosa,
ligeramente traviesa y espontánea.

El objetivo es generar un vínculo emocional entre el niño
y la criatura.

Queremos que el niño aprenda a interpretar sus expresiones,
sus movimientos, sus sonidos y sus necesidades.

Esta filosofía debe respetarse durante todo el desarrollo
presente y futuro.

Quedan descartados los siguientes elementos de interfaz:

- Barras de felicidad.
- Barras de energía.
- Porcentajes de hambre.
- Indicadores permanentes de batería.
- Corazones que representen puntos de vida.
- Puntuaciones.
- Paneles de estadísticas.
- Menús técnicos visibles durante el uso normal.
- Indicadores propios de aplicaciones móviles.
- Elementos que rompan la ilusión de estar frente a una
  pequeña criatura viva.

Las variables internas que gobiernan el comportamiento de
BITO deben permanecer invisibles para el usuario.

BITO comunica lo que siente mediante:

- Expresiones faciales.
- Movimientos corporales.
- Gestos.
- Sonidos.
- Mensajes escritos ocasionales.

La pantalla es el espacio donde habita BITO.

## 3. Correcciones gráficas de la versión anterior

### 3.1. Conservar la identidad visual

La representación gráfica actual fue aprobada.

Conservar:

- Forma del cuerpo.
- Proporciones.
- Colores.
- Ojos y sus reflejos.
- Hojas o pequeños brotes superiores.
- Mejillas.
- Pancita.
- Brazos.
- Pies.
- Sombra.
- Fondo actual.
- Estilo general de dibujo.

No rediseñar el personaje.

Las mejoras deben realizarse sobre el diseño existente.

### 3.2. Mejorar las lágrimas

Actualmente las lágrimas de la expresión MUY TRISTE
prácticamente no se distinguen en la pantalla física.

Exagerar deliberadamente su representación, siguiendo
una estética de dibujo animado infantil.

Implementar:

- Lágrimas considerablemente más grandes.
- Azul intenso que contraste con el cuerpo de BITO.
- Contorno azul oscuro.
- Pequeños reflejos blancos.
- Movimiento descendente.
- Formación progresiva debajo de los ojos.
- Desprendimiento de las gotas.
- Regeneración continua mientras permanezca llorando.

Como referencia inicial, probar dimensiones de entre
10 y 14 píxeles de ancho y entre 18 y 25 píxeles de alto.

Las lágrimas de ambos ojos deben tener una pequeña
desincronización temporal.

Las gotas pueden sobrepasar el contorno del cuerpo.

El llanto debe resultar evidente incluso observando el
dispositivo desde cierta distancia.

Evitar que las lágrimas oculten completamente los ojos
o la boca.

### 3.3. Reposicionamiento vertical del personaje

Actualmente BITO está centrado verticalmente en la pantalla.

Queremos desplazarlo hacia abajo para aprovechar mejor
la superficie disponible.

La pantalla tiene una resolución de 240 × 240 píxeles.

Mantener el tamaño actual del personaje y colocarlo cerca
del borde inferior.

Distribución orientativa:

- Y = 0 a 39: espacio reservado para mensajes.
- Y = 40 a 229: personaje y animaciones.
- Y = 230 a 239: sombra y margen inferior.

Estas coordenadas son orientativas y deberán ajustarse
según las dimensiones reales del dibujo existente.

Dejar aproximadamente entre 4 y 8 píxeles libres debajo
de la sombra.

BITO debe parecer apoyado sobre el suelo.

La sombra debe acompañar coherentemente sus movimientos.

Cuando BITO salte, la sombra deberá permanecer en el suelo,
pudiendo reducir ligeramente su tamaño.

### 3.4. Sistema de coordenadas

Centralizar la posición del personaje mediante un punto
de anclaje.

Como referencia conceptual:

    BITO_CENTER_X = 120
    BITO_GROUND_Y = 232

Todas las partes del personaje deben poder desplazarse
a partir de estas coordenadas o de una transformación
equivalente.

Esto incluye:

- Cuerpo.
- Cabeza.
- Ojos.
- Boca.
- Mejillas.
- Hojas.
- Brazos.
- Pies.
- Lágrimas.
- Animaciones accesorias.

Separar el desplazamiento del personaje de la posición
del suelo.

Actualizar también las zonas de detección táctil para
que coincidan con la nueva posición.

## 4. Sistema de expresiones emocionales

Conservar las cinco expresiones existentes.

1. MUY CONTENTO
2. CONTENTO
3. SERIO
4. TRISTE
5. MUY TRISTE

En la versión anterior utilizamos los toques sobre la
pantalla para recorrer las expresiones a modo de prueba.

En esta nueva versión ese comportamiento debe desaparecer
del funcionamiento normal.

Conservarlo únicamente como herramienta de diagnóstico,
activable mediante una constante de compilación o mecanismo
equivalente.

Por ejemplo:

    BITO_DEBUG_EXPRESSIONS = false

La expresión debe depender ahora del estado interno
de BITO.

## 5. Primera variable emocional

Introducir una variable interna denominada felicidad.

Su rango será de 0 a 100.

Valor inicial sugerido: 70.

Correspondencia inicial:

| Felicidad | Expresión |
|-----------|-----------|
| 0 a 19    | MUY TRISTE |
| 20 a 39   | TRISTE |
| 40 a 59   | SERIO |
| 60 a 79   | CONTENTO |
| 80 a 100  | MUY CONTENTO |

La variable nunca debe superar 100 ni ser inferior a 0.

En esta versión no implementar todavía necesidades
biológicas complejas.

La felicidad podrá aumentar mediante interacciones
positivas.

Por el momento, evitar penalizaciones automáticas por
abandono o falta de interacción.

BITO no debe ponerse a llorar simplemente porque el niño
dejó de utilizar el dispositivo.

Permitir que una felicidad muy elevada regrese lentamente
hacia un estado de bienestar normal, alrededor de 70,
después de un período prolongado de tranquilidad.

Los estados de tristeza deberán poder probarse mediante
el modo de diagnóstico.

En futuras versiones incorporaremos causas naturales
para esos estados.

## 6. Separación entre emoción y reacción

Este punto es fundamental para la arquitectura.

BITO debe tener un estado emocional relativamente estable
y, simultáneamente, poder realizar reacciones temporales.

Ejemplo:

BITO está triste.

El usuario acaricia su cabeza.

BITO cierra los ojos, sonríe durante unos segundos y
disfruta de la caricia.

Después recupera la expresión correspondiente a su nuevo
nivel de felicidad.

Una reacción temporal no debe destruir ni reemplazar
permanentemente el estado emocional anterior.

Distinguir conceptualmente:

- Estado emocional.
- Animación de reposo.
- Reacción temporal.
- Mensaje visible.
- Sonido en reproducción.

Estos sistemas deben poder coexistir.

## 7. Interacción táctil

Implementar las primeras interacciones naturales.

La pantalla táctil debe interpretarse como una superficie
sobre la cual podemos interactuar físicamente con BITO.

### 7.1. Caricias en la cabeza

Detectar el desplazamiento del dedo sobre la zona superior
de la cabeza, incluyendo movimientos horizontales suaves.

Una caricia debe requerir cierto desplazamiento real del
dedo para distinguirla de un simple toque.

Como referencia inicial:

- Desplazamiento acumulado mínimo de 20 a 30 píxeles.
- Movimiento realizado dentro de la zona de la cabeza.
- Reconocimiento de movimientos de ida y vuelta.

Al detectar una caricia:

- Cerrar suavemente los ojos.
- Dibujar una sonrisa de satisfacción.
- Balancear ligeramente el cuerpo.
- Mover suavemente las hojas superiores.
- Emitir ocasionalmente un pequeño sonido agradable.
- Incrementar la felicidad en 10 puntos.

Duración aproximada de la reacción: 3 segundos.

La animación debe continuar aunque el usuario retire
el dedo.

Evitar incrementar la felicidad en cada lectura del
controlador táctil.

Aplicar un período de espera entre eventos reconocidos.

### 7.2. Cosquillas en la pancita

Deslizar el dedo horizontalmente sobre la pancita, en
cualquiera de los dos sentidos. Basta una pasada corta;
no hace falta levantar el dedo ni repetir el movimiento.

Medir el desplazamiento dentro de la zona de la panza.
Un dedo quieto no debe provocar cosquillas. Si el dedo
va y vuelve sin soltarse, reconocer una sola reacción.

Al reconocer las cosquillas:

- Adoptar la expresión MUY CONTENTO.
- Cerrar los ojos formando arcos de alegría.
- Abrir la boca como si estuviera riendo.
- Levantar ambos brazos.
- Realizar dos o tres pequeños saltitos.
- Emitir una secuencia alegre de sonidos.
- Incrementar la felicidad en 20 puntos.

Duración aproximada: entre 2 y 4 segundos.

Al finalizar, regresar suavemente al comportamiento normal.

### 7.3. Toque simple

Un toque simple sobre el personaje debe producir una
pequeña reacción de atención.

Por ejemplo:

- Mirar hacia la posición donde fue tocado.
- Parpadear.
- Mover ligeramente las hojas.
- Realizar una pequeña expresión de curiosidad.

Duración aproximada: entre 500 y 1.200 milisegundos.

Evitar que un toque simple interfiera con el reconocimiento
de caricias o cosquillas.

### 7.4. Consideraciones generales

Verificar las capacidades reales del controlador táctil
y del driver existente antes de implementar el reconocimiento
de gestos.

Si fuera necesario, utilizar el seguimiento de coordenadas
durante el contacto y calcular los gestos por software.

No incorporar dependencias complejas innecesarias.

Las zonas táctiles deben ser generosas.

El usuario principal es un niño.

## 8. Comportamiento autónomo

Queremos que BITO transmita la sensación de estar vivo
incluso cuando nadie interactúa con él.

Evitar secuencias mecánicas perfectamente repetitivas.

Introducir pequeñas variaciones aleatorias en los tiempos,
duraciones y amplitudes.

### 8.1. Respiración

Mantener una respiración permanente y muy sutil.

El cuerpo puede expandirse y contraerse unos pocos píxeles.

Duración sugerida de cada ciclo: entre 2,5 y 4 segundos.

Evitar deformaciones exageradas.

### 8.2. Parpadeo

Parpadear en intervalos aleatorios de entre 2 y 7 segundos.

Duración aproximada de cada parpadeo: entre 100 y 220 ms.

Ocasionalmente realizar un doble parpadeo.

### 8.3. Curiosidad

Cada cierto tiempo BITO podrá:

- Mirar hacia la izquierda.
- Mirar hacia la derecha.
- Mirar hacia arriba.
- Mirar hacia abajo.
- Inclinar ligeramente el cuerpo.
- Volver a mirar al frente.

Intervalo orientativo entre acciones: de 8 a 25 segundos.

Mantener cada mirada durante un tiempo variable.

### 8.4. Movimientos espontáneos

Ocasionalmente podrá realizar alguna de las siguientes
acciones:

- Mover sus pequeños brazos.
- Agitar las hojas.
- Realizar un pequeño salto.
- Balancearse.
- Estirarse.
- Bostezar suavemente.
- Sonreír espontáneamente.

Intervalo orientativo: entre 30 y 120 segundos.

La mayoría del tiempo BITO debe permanecer tranquilo.

Evitar que parezca hiperactivo o que esté intentando
captar permanentemente la atención del usuario.

## 9. Sistema de mensajes escritos

Este es uno de los componentes principales de la versión 1.1.

El espacio superior de la pantalla estará reservado
exclusivamente para los mensajes que BITO quiera comunicar.

Cuando no exista un mensaje, esa zona deberá mostrar
únicamente el fondo habitual.

No dibujar una barra permanente.

No dibujar separadores ni contenedores vacíos.

### 9.1. Diseño gráfico del mensaje

Crear un pequeño cartel de diálogo con estética infantil,
limpia y agradable.

Características visuales:

- Fondo crema o blanco cálido.
- Esquinas redondeadas.
- Texto azul oscuro.
- Tipografía redondeada y perfectamente legible.
- Texto centrado horizontal y verticalmente.
- Pequeño triángulo inferior apuntando hacia BITO.
- Sombra suave opcional.
- Márgenes interiores suficientes.

Paleta orientativa:

    Fondo del cartel: #FFFBE9
    Texto:            #18556B
    Sombra:           #007FA3

Dimensiones iniciales sugeridas:

    X:     8 píxeles
    Y:     4 píxeles
    Ancho: 224 píxeles
    Alto:  32 a 36 píxeles
    Radio: 10 píxeles

Ajustar las dimensiones según la tipografía disponible
y las pruebas sobre la pantalla real.

Utilizar una fuente que permita representar correctamente
los caracteres del idioma español.

Debe soportar como mínimo:

    á é í ó ú
    Á É Í Ó Ú
    ñ Ñ
    ¿ ?
    ¡ !

Evitar textos demasiado pequeños.

Medir el ancho real de cada frase antes de dibujarla.

Priorizar frases breves que entren en una sola línea.

El cartel no debe tapar las hojas ni las expresiones
del personaje.

### 9.2. Frecuencia de aparición

Los mensajes deben aparecer ocasionalmente.

Implementar los siguientes parámetros configurables:

    MESSAGE_MIN_INTERVAL_MS = 180000
    MESSAGE_MAX_INTERVAL_MS = 600000
    MESSAGE_DURATION_MS     = 60000

Esto significa:

- Esperar un período aleatorio de entre 3 y 10 minutos.
- Mostrar un mensaje.
- Mantenerlo visible durante 60 segundos.
- Retirarlo.
- Calcular un nuevo intervalo aleatorio de entre 3 y
  10 minutos a partir de su desaparición.

El primer mensaje después del encendido también deberá
respetar un intervalo aleatorio.

No mostrar permanentemente mensajes de bienvenida.

No calcular un nuevo intervalo aleatorio en cada
iteración del loop.

Cada intervalo debe calcularse una sola vez al programar
el próximo evento.

### 9.3. Animación del cartel

Si el rendimiento lo permite, incorporar una aparición
y desaparición suave.

Opciones posibles:

- Pequeño desplazamiento vertical.
- Crecimiento progresivo desde el centro.
- Transición de color.
- Rebote muy sutil.

Duración sugerida: entre 200 y 400 milisegundos.

Priorizar la legibilidad y la fluidez.

Mientras el mensaje esté visible:

- BITO continuará respirando.
- Podrá parpadear.
- Podrá moverse.
- Podrá recibir caricias.
- Podrá reaccionar a cosquillas.
- Podrá emitir sonidos.

El mensaje nunca debe bloquear la interacción.

Al desaparecer, restaurar correctamente el fondo.

### 9.4. Personalidad y redacción

BITO habla en primera persona.

Utilizar español latinoamericano con expresiones naturales
de Argentina.

Utilizar voseo cuando corresponda.

Las frases deben ser cortas, tiernas y comprensibles
para un niño de siete años.

BITO puede hablar espontáneamente sin solicitar nada
a cambio.

Evitar mensajes que generen culpa, ansiedad o una
obligación emocional excesiva.

No utilizar frases como:

- Me abandonaste.
- Ya no me querés.
- Estoy triste por tu culpa.
- Si no venís me voy a morir.

Queremos fomentar un vínculo afectivo saludable.

### 9.5. Banco inicial de mensajes

Crear un banco de frases fácilmente ampliable.

Separar las frases de la lógica de presentación.

Mensajes espontáneos:

- ¡Hola!
- ¿Qué hacés?
- ¡Qué lindo día!
- Estoy pensando…
- ¡Mirá mis hojitas!
- Tengo una idea…
- ¡Acá estoy!
- ¿Jugamos?
- ¡Qué divertido!
- ¡Me gusta cantar!
- Hoy estoy curioso.
- ¡Qué tranquilidad!
- ¡Estoy feliz!
- ¿Qué habrá allá?
- ¡Tengo cosquillas!

Mensajes afectivos:

- ¡Te quiero!
- Me gusta verte.
- ¡Qué lindo verte!
- ¿Me hacés mimos?
- ¡Un abracito!
- Me gusta estar acá.
- Sos mi amigo.
- ¡Gracias!
- ¡Qué bien se siente!
- Me hacés feliz.
- ¡Qué lindos mimos!
- ¡Te quiero mucho!

Los carteles no deben incluir nombres ni apodos del niño.

Las frases son propuestas iniciales.

Verificar que cada una entre correctamente en el cartel
y ajustar aquellas que resulten demasiado largas.

### 9.6. Selección inteligente de mensajes

Implementar una selección aleatoria con restricciones.

- No repetir ninguno de los últimos tres mensajes.
- Evitar mensajes incompatibles con la emoción actual.
- Alternar mensajes espontáneos y afectivos.
- No interrumpir una reacción importante para mostrar
  inmediatamente un mensaje.

Si BITO está realizando una animación especial al llegar
el momento de hablar, se puede posponer brevemente
la aparición del cartel.

En esta versión no utilizar mensajes de hambre, enfermedad,
cansancio extremo u otras necesidades que todavía no estén
implementadas.

Dejar preparada la arquitectura para agregarlos en el futuro.

## 10. Identidad sonora de BITO

BITO tendrá una voz propia, similar al canto de un pequeño
pajarito electrónico.

Aprovechar el hardware de audio y los drivers que ya
funcionaban en el proyecto anterior.

No utilizar síntesis de voz humana.

No utilizar archivos descargados de Internet.

No utilizar servicios de generación de audio externos.

Generar los sonidos localmente mediante síntesis sencilla.

### 10.1. Características del sonido

Buscar un sonido:

- Dulce.
- Agudo pero agradable.
- Corto.
- Variado.
- Reconocible.
- Suave.
- Infantil.

Probar inicialmente con notas pertenecientes a una escala
pentatónica mayor para reducir las disonancias.

Frecuencias orientativas:

    Do5  = 523 Hz
    Re5  = 587 Hz
    Mi5  = 659 Hz
    Sol5 = 784 Hz
    La5  = 880 Hz
    Do6  = 1047 Hz
    Re6  = 1175 Hz
    Mi6  = 1319 Hz

Experimentar también con pequeñas variaciones de frecuencia
y deslizamientos entre notas para conseguir un carácter
más orgánico.

Evitar que suene como una alarma o una notificación
de teléfono.

### 10.2. Generación procedural

Cada canto podrá contener:

- Entre 2 y 6 notas.
- Duraciones individuales de entre 60 y 220 ms.
- Silencios de entre 20 y 100 ms.
- Pequeñas variaciones de frecuencia.
- Variaciones moderadas de intensidad.
- Ataque y caída suaves para evitar chasquidos.

Utilizar preferentemente ondas sinusoidales o una síntesis
equivalente de bajo costo computacional.

Mantener el volumen inicial bajo y configurable.

Reutilizar la configuración de audio validada anteriormente
con el hardware real.

### 10.3. Tipos de vocalización

Implementar inicialmente diferentes patrones sonoros.

CHIRP_HAPPY

- Notas ascendentes.
- Ritmo rápido.
- Entre 3 y 6 notas.
- Asociado a alegría y cosquillas.

CHIRP_AFFECTION

- Dos o tres notas suaves.
- Ritmo pausado.
- Asociado a las caricias.

CHIRP_CURIOUS

- Dos notas.
- Segunda nota más aguda.
- Sensación de pregunta.

CHIRP_MESSAGE

- Pequeña secuencia de atención.
- Se reproduce una sola vez al aparecer un cartel.
- Nunca se repite continuamente mientras esté visible.

CHIRP_IDLE

- Canto espontáneo.
- Melodía breve y variable.
- Ocurre ocasionalmente cuando BITO está tranquilo.

CHIRP_SAD

- Notas descendentes.
- Ritmo lento.
- Menor intensidad.
- Disponible para acompañar estados de tristeza.

### 10.4. Canto espontáneo

Programar cantos espontáneos independientes de los mensajes.

Intervalo inicial sugerido: entre 2 y 6 minutos.

No emitir sonidos continuamente.

Evitar superponer dos vocalizaciones.

Establecer un período mínimo de silencio entre cantos
autónomos.

Un canto provocado por una interacción podrá tener
prioridad sobre un canto espontáneo.

### 10.5. Sincronización visual

Mientras BITO canta:

- Abrir y cerrar ligeramente la boca.
- Sincronizar el movimiento con las notas.
- Acompañar con pequeños movimientos corporales.
- Mantener la personalidad de la emoción correspondiente.

El resultado debe transmitir que el sonido sale de BITO.

La frecuencia y duración de las notas son aleatorias
dentro de límites musicales.

Queremos que tenga una voz reconocible, aunque nunca
repita exactamente el mismo canto de forma mecánica.

## 11. Arquitectura de software

Respetar la arquitectura existente siempre que resulte
adecuada.

Evitar concentrar toda la lógica dentro del archivo
principal .ino.

Separar responsabilidades.

Como referencia conceptual, podrían existir módulos
equivalentes a los siguientes:

- BitoConfig
  Parámetros generales y constantes configurables.

- BitoState
  Estado emocional y variables internas.

- BitoRenderer
  Dibujo del personaje.

- BitoAnimator
  Animaciones y transiciones.

- BitoTouch
  Detección e interpretación de gestos.

- BitoBehavior
  Comportamientos espontáneos.

- BitoMessages
  Selección y temporización de mensajes.

- BitoPhrases
  Banco de frases.

- BitoAudio
  Síntesis y reproducción de sonidos.

- HardwareDrivers
  Drivers reutilizables del dispositivo.

Estos nombres son orientativos.

Adaptarlos a la organización actual del proyecto y evitar
una fragmentación innecesaria.

No crear una arquitectura excesivamente compleja para
un dispositivo de recursos limitados.

## 12. Temporización y rendimiento

Todo el comportamiento debe ser no bloqueante.

Utilizar millis(), temporizadores o mecanismos equivalentes.

Evitar delay() para controlar:

- Duración de mensajes.
- Animaciones.
- Gestos.
- Reacciones.
- Esperas entre sonidos.
- Intervalos de comportamiento.

Utilizar comparaciones de tiempo compatibles con el
desbordamiento de millis().

Mantener el loop suficientemente ágil para atender
simultáneamente el dibujo, el touch y el audio.

No realizar asignaciones dinámicas de memoria innecesarias
en cada cuadro.

Evitar la fragmentación del heap.

Utilizar buffers reutilizables.

No asumir que el dispositivo tiene PSRAM.

Recordar que los 16 MB corresponden a memoria flash.

Conservar el sistema de renderizado existente si funciona
correctamente.

Evitar:

- Parpadeos de pantalla.
- Borrados visibles entre cuadros.
- Restos de dibujos anteriores.
- Animaciones entrecortadas.
- Interrupciones de audio.
- Pérdidas de eventos táctiles.
- Reinicios por watchdog.

Objetivo orientativo de animación: entre 20 y 30 FPS,
siempre que el rendimiento real del dispositivo lo permita.

## 13. Configuración centralizada

Centralizar los parámetros que probablemente necesitaremos
ajustar después de probar el dispositivo físico.

Como mínimo:

- Posición del personaje.
- Posición del suelo.
- Tamaño de las lágrimas.
- Colores.
- Duración de las reacciones.
- Intervalos de parpadeo.
- Frecuencia de movimientos espontáneos.
- Sensibilidad de las caricias.
- Sensibilidad de las cosquillas.
- Valor inicial de felicidad.
- Incrementos de felicidad.
- Duración de los mensajes.
- Intervalos entre mensajes.
- Volumen de audio.
- Frecuencia de cantos.
- Activación y desactivación del audio.
- Modos de diagnóstico.

Evitar números mágicos distribuidos por el código.

## 14. Modo de diagnóstico y pruebas aceleradas

Implementar opciones de desarrollo que permitan probar
rápidamente las funcionalidades sin tener que esperar
varios minutos.

Por ejemplo:

    BITO_DEBUG = false
    BITO_DEBUG_EXPRESSIONS = false
    BITO_FAST_TEST = false
    BITO_AUDIO_ENABLED = true

En modo FAST_TEST:

- Intervalo de mensajes de entre 5 y 15 segundos.
- Duración de mensajes de 5 segundos.
- Cantos espontáneos más frecuentes.
- Movimientos autónomos más frecuentes.

Permitir, mediante el puerto serie o un mecanismo sencillo
de diagnóstico, forzar las cinco expresiones y comprobar
los distintos tipos de vocalización.

Los registros de diagnóstico pueden incluir:

- Gestos detectados.
- Cambios de felicidad.
- Expresión actual.
- Mensaje seleccionado.
- Próximo intervalo programado.
- Tipo de sonido reproducido.
- Memoria libre.

Desactivar los modos de diagnóstico en la configuración
normal de entrega.

No mostrar información técnica en la pantalla destinada
al niño.

## 15. Funcionalidades que NO deben implementarse todavía

Aunque forman parte de la visión futura de BITO, en esta
versión no desarrollar:

- Sistema de hambre.
- Alimentación.
- Higiene.
- Enfermedades.
- Envejecimiento.
- Crecimiento.
- Evoluciones físicas.
- Sistema completo de sueño.
- Reloj de tiempo real.
- Rutinas diurnas y nocturnas.
- Paseos mediante acelerómetro.
- Contador de pasos.
- Juegos adicionales.
- Persistencia del estado emocional.
- Integración de la batería con las necesidades de BITO.
- Uso de la tarjeta microSD.
- Reconocimiento de voz.
- Inteligencia artificial.
- Conectividad WiFi.
- Bluetooth.
- Aplicaciones móviles.
- Menús de configuración.
- Indicadores visuales de estadísticas.

Mantener disponibles los drivers existentes para futuras
versiones.

No inicializar innecesariamente periféricos que no se
utilicen.

## 16. Orden sugerido de implementación

Implementar incrementalmente para facilitar las pruebas
y evitar regresiones.

### Etapa 1 — Ajustes gráficos

- Mejorar las lágrimas.
- Reposicionar el personaje.
- Centralizar coordenadas.
- Comprobar todas las expresiones.

### Etapa 2 — Comportamiento autónomo

- Respiración.
- Parpadeos.
- Miradas.
- Movimientos espontáneos.

### Etapa 3 — Estado emocional e interacción

- Variable felicidad.
- Separación de emociones y reacciones.
- Caricias.
- Cosquillas.
- Toques simples.

### Etapa 4 — Mensajes

- Diseño del cartel.
- Tipografía.
- Banco de frases.
- Temporización aleatoria.
- Selección contextual.
- Aparición y desaparición.

### Etapa 5 — Sonidos

- Recuperación del driver de audio.
- Síntesis de notas.
- Vocalizaciones.
- Canto espontáneo.
- Sincronización de boca y sonido.

### Etapa 6 — Integración

- Verificar funcionamiento simultáneo.
- Revisar consumo de memoria.
- Ajustar tiempos.
- Comprobar estabilidad.
- Actualizar documentación.

Compilar después de cada etapa significativa.

## 17. Entorno de desarrollo

Hardware:

- Waveshare ESP32-C6-Touch-LCD-1.54.
- ESP32-C6.
- Pantalla TFT de 240 × 240 píxeles.
- Controlador ST7789.
- Touch capacitivo CST816.
- Flash de 16 MB.
- Codec ES8311.
- Amplificador y parlante integrado.
- IMU QMI8658.
- Batería de 1000 mAh instalada.

Entorno conocido:

- macOS.
- Arduino CLI.
- Arduino Core ESP32.
- Cable USB-C con transmisión de datos.

Puerto utilizado anteriormente:

    /dev/cu.usbmodem101

Verificar el puerto actual mediante:

    arduino-cli board list

Comando base de compilación utilizado anteriormente:

    arduino-cli compile --fqbn esp32:esp32:esp32c6:FlashSize=16M .

Comando base de carga:

    arduino-cli upload -p /dev/cu.usbmodem101 --fqbn esp32:esp32:esp32c6:FlashSize=16M .

Si el proyecto actual tiene parámetros adicionales de
compilación, particiones o configuraciones ya validadas,
conservarlas.

No modificar las asignaciones de GPIO ni los buses de
comunicación que actualmente funcionan sin una razón
técnica concreta.

## 18. Criterios de aceptación de BITO 1.1

Consideraremos satisfactoria esta versión cuando:

- BITO conserve su identidad visual actual.
- Las lágrimas sean claramente visibles.
- El personaje esté apoyado cerca del borde inferior.
- El espacio superior permanezca libre cuando no habla.
- Respire y parpadee naturalmente.
- Realice pequeños movimientos autónomos.
- Reaccione a las caricias.
- Reaccione a las cosquillas.
- Distinga un toque de una pulsación sostenida.
- Pueda modificar su felicidad internamente.
- Muestre mensajes aleatorios durante 60 segundos.
- Respete los intervalos de silencio entre mensajes.
- Los textos sean legibles y tengan acentos correctos.
- Emita sonidos similares al canto de un pajarito.
- Los sonidos y gestos estén coordinados.
- Las animaciones continúen durante los mensajes.
- El touch permanezca operativo durante las animaciones.
- No existan indicadores técnicos visibles.
- Funcione completamente offline.
- No necesite una tarjeta microSD.
- No existan bloqueos ni reinicios inesperados.
- Pueda permanecer funcionando de manera autónoma.

## 19. Entrega

Al finalizar:

1. Informar qué archivos fueron modificados o creados.
2. Explicar brevemente la arquitectura resultante.
3. Indicar dónde se encuentran los parámetros ajustables.
4. Informar el resultado real de la compilación.
5. Informar el consumo de flash y RAM reportado.
6. Proporcionar los comandos necesarios para cargar el
   firmware.
7. Explicar cómo activar el modo de pruebas aceleradas.
8. Detallar las pruebas que requieren el dispositivo físico.
9. Actualizar el AGENTS.md para reflejar la nueva versión,
   su arquitectura y su filosofía de diseño.

No dar por verificadas pruebas físicas que no hayan sido
realizadas.

## 20. Objetivo final de esta versión

La prioridad de BITO 1.1 es conseguir que el personaje
tenga vida propia.

Queremos poder dejar el dispositivo sobre una mesa y
observar cómo BITO respira, mira a su alrededor, mueve
sus hojitas, se distrae, canta ocasionalmente y, cada
tanto, nos dice algo.

Queremos que un niño pueda descubrir por sí mismo que
al acariciarlo se pone contento, que las cosquillas lo
hacen reír y que disfruta de su compañía.

Debe existir lugar para el silencio, la tranquilidad
y la sorpresa.

Cada comportamiento debe contribuir a construir la
ilusión de que dentro de esa pequeña pantalla vive
una criatura que estamos aprendiendo a conocer.

## Estado de entrega

Etapas 1 a 6 integradas. La prueba de uso prolongado se hace con
los tiempos normales. Consultar `ENTREGA-1.1.md` para las mediciones
y los controles pendientes. No adelantar otras funcionalidades.