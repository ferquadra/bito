# BITO · Plan de desarrollo 1.2–1.7

**Revisión del 28 de diciembre de 2026 · Base funcional 1.1 con canción**

Cada huevo trae un BITO con rasgos y canciones propios. El chico podrá reconocer en la vejez la melodía que su mascota intentaba cantar de chiquita. La pantalla sigue siendo su mundo. Las necesidades se ven en su cuerpo, sin estadísticas, inventarios ni avisos técnicos.

Este plan unifica y actualiza los documentos de reloj y merienda. Ante diferencias, aplicar esta versión. Los apartados históricos de la 1.0 quedan como referencia. Las cifras de calibración y los criterios de prueba propuestos se ajustarán con Fer en la placa.

## Orden de entrega

| Versión | Experiencia | Prueba decisiva |
| --- | --- | --- |
| 1.2 | Reloj, sueño, energía y ánimo | Silencio de 22 a 08 y continuidad al despertar |
| 1.3 | Huevo, identidad, crecimiento y tres temas básicos | El mismo BITO crece sin perder su voz |
| 1.4 | Repertorio y variaciones | Distinguir tres canciones sin mirar la pantalla |
| 1.5 | Primera merienda | Descubrir cómo darle de comer sin tutorial |
| 1.6 | Paseos | Distinguir un paseo de una sacudida breve |
| 1.7 | Memoria y preferencias | Recordar una experiencia verdadera de la vida actual |

**Primera intervención del agente.** Leer el proyecto local y el apartado de 1.2. Respaldar la 1.1 con canción e implementar solo 1.2.0. Compilar, informar resultados y esperar la prueba de Fer antes de avanzar. Las reglas de reinicio del ciclo vital entran en producción en 1.3, después de comprobar las causas de arranque. No sustituir el BITO actual por un huevo durante las pruebas del reloj.

## Reglas comunes a todas las versiones

### Tres tiempos independientes

- **Hora local.** Gobierna el silencio y el descanso. Editar 08:00 a 21:00 no envejece al personaje.
- **Edad.** Tiempo transcurrido desde que se creó el huevo y desde la entrada a cada etapa. Propuesta inicial: incluir el sueño mientras haya continuidad de alimentación. La niñez comienza exactamente tres horas después de crear el huevo.
- **Actividad.** Solo vigilia efectiva para apetito, gestos y oportunidades de interacción. Sin necesidades acumuladas durante la noche.

Usar acumuladores de 64 bits y una fuente de tiempo transcurrido que incluya la suspensión para la edad. Si se usan muestras de millis(), sumar diferencias sin signo con suficiente frecuencia y verificar qué ocurre al dormir. Evitar sumar dos veces la suspensión. Simular al menos 400 días, con correcciones de hora, medianoches y varios desbordamientos del contador de 32 bits.

### Qué conserva al individuo

| Evento | Resultado |
| --- | --- |
| Dormir, despertar o conectar el cargador antes de perder alimentación | Mismo BITO, edad, cuidados y canciones |
| Energía crítica con alimentación todavía presente | Conservar al individuo dormido. Solo una recarga comprobada permite salir de ese estado |
| Apagado completo con PWR o agotamiento total que corta la alimentación | Al volver la energía, crear un huevo nuevo, sin escena de muerte ni mensajes de culpa |
| Reinicio de software, fallo recuperable o actualización controlada | Recuperar al mismo individuo siempre que se pueda identificar la continuidad |
| Causa dudosa o registro inválido | Intentar recuperación, registrar diagnóstico y evitar borrar el único estado válido |

**Prueba de hardware previa a 1.3.** Registrar por serie la causa de arranque y la validez de una marca retenida. Probar con y sin USB, PWR, reset de software, suspensión, reconexión y carga de firmware. El botón PWR no proporciona un evento de software según la guía local. No asumir que una causa de reset identifica por sí sola la intención del usuario. Si dos casos se ven iguales, documentar la limitación y acordar el comportamiento antes de activar el reinicio automático. No provocar descargas forzadas para probarlo.

Guardar una ficha versionada por individuo. Propuesta: semilla de 64 bits, versión del generador, etapa, edad, cuidados válidos, rasgos y partituras base. Separar las variables transitorias de animación. Guardar en cambios importantes y puntos de control espaciados, nunca por cuadro. Conservar una copia válida ante escrituras interrumpidas. Un huevo nuevo recibe un identificador nuevo y jamás hereda hambre, edad, recuerdos ni historial de canciones. No borrar la flash completa. Aislar las vidas simuladas de la partida diaria.

---

# 1.2 · Reloj, descanso y vida emocional

## La experiencia que buscamos

A las 21:45 BITO cabecea y dobla las hojitas. A las 22:00 cierra los ojos y la habitación queda en silencio. Si alguien lo agita suavemente a medianoche, abre un ojo, se estira y se vuelve a dormir. A las 08:00 se despierta por su cuenta, salvo que necesite recargar energía.

La hora solo se ve al configurarla. La carga, el cansancio y el ánimo se entienden por los gestos. Mantener el funcionamiento local, sin WiFi, microSD, API, teléfono ni computadora para el uso diario.

## Antes de cambiar el firmware

- Revisar el código actual de ~/ESP32/BITO, la parte vigente de AGENTS.md y la entrega 1.1. Respetar cambios locales. No modificar Hall, las particiones, el respaldo de fábrica ni el ZIP anterior.
- Crear y comprobar un respaldo nuevo de la 1.1 con la canción de 48 notas. El ZIP anterior es previo a esa mejora. Guardar fuentes, configuración, versiones, binarios y sumas. Confirmar que la copia descomprimida contiene CANCION y el comando serie g.
- Registrar la referencia de la placa. Fer observó más de nueve horas de funcionamiento con batería desde las 00:00. Es un límite inferior, todavía sin duración final. La muestra anterior de 22,8 FPS fue breve. Repetir la medición con ! por USB a 115200 antes y después de los cambios.
- Mantener los ensayos de toque, mensajes y canto. Conservar la calibración del CST816, los carteles sin nombres, la canción interrumpible y el envío de diferencias por fila.

## 1.2.0 · Poner el reloj en hora

**Objetivo comprobable.** Encender la placa sin conectarla a la Mac, fijar 23:30 con los botones y dos toques, corregir la hora sin reiniciar y verificar el cruce de medianoche. Este incremento incluye el silencio nocturno desde el primer arranque. La postura de sueño y el ahorro llegan en las entregas siguientes.

### Pantalla única

Dibujar HH:MM en formato de 24 horas con ceros iniciales, centrado en 240 × 240. Solo números y dos puntos. Fondo habitual, campo activo en verde menta con un subrayado corto y campo inactivo claro. Usar posiciones fijas para evitar saltos al cambiar de cifra. Probar dígitos de 56–64 px y medir el ancho de 88:88. Usar recursos locales. El reloj desaparece al confirmar.

| Acción | Resultado |
| --- | --- |
| Arranque sin hora válida | Entrar en edición de horas, con 12:00 como valor inicial sugerido. No asumir que esa es la hora real. |
| + o − | Avanzar o retroceder una unidad. Horas 00–23 y minutos 00–59, con vuelta circular independiente. |
| Mantener un botón | Una acción inicial. Repetir después de 450 ms, cada 120 ms. Tras 2 s, cada 70 ms. |
| Toque y suelta en cualquier parte | Confirmar horas y pasar a minutos. Exigir un contacto nuevo para confirmar minutos. |
| Segunda confirmación | Fijar segundos en cero, recalcular el horario, consumir la suelta y entrar en la escena correspondiente. |
| + y − juntos durante 3 s | Reabrir la edición con la hora vigente. Habilitar también durante el sueño nocturno si hay energía suficiente. |
| Corrección abandonada durante 30 s | Volver al reloj anterior, que siguió avanzando. En primer arranque sin hora, atenuar o apagar la luz y esperar entrada. Consumir el toque que enciende la pantalla. |

Botones activos en bajo según la guía local. + en GPIO 18, BOOT/− en GPIO 9. PWR conserva el encendido y apagado físico. Leer botones después del arranque, exigir suelta inicial y evitar mantener BOOT durante un reinicio. Proponer antirrebote de 30 ms. Cuando ambos están pulsados, suspender repeticiones. Al entrar por combinación, ignorar ambos hasta la suelta. Nunca transmitir ese gesto a BITO.

### Reloj y audio

- Separar el reloj de hora local de los temporizadores de animación. Implementar en bito_reloj.h una función pura de clasificación por minuto del día. Noche si el minuto es mayor o igual a 1320 o menor que 480. Evaluar el intervalo actual al arrancar, confirmar, despertar y cambiar el minuto. Evitar depender de detectar un instante exacto.
- Usar el reloj de sistema respaldado por RTC con una referencia local de hora y minuto, sin exigir fecha. Verificar su continuidad en suspensión con la configuración real del núcleo. El tiempo de animaciones sigue siendo monotónico. Corregir la hora no debe adelantar una canción ni alargar un toque.
- Mantener una marca de validez. Tras corte de alimentación o pérdida de referencia, pedir hora. No usar la última hora guardada en flash como si el tiempo apagado fuera conocido. Un despertar con referencia válida nunca abre la edición.
- Mientras falte hora, se esté editando o sea de noche, bloquear todas las fuentes de audio, incluidos los comandos de prueba. Al entrar en silencio cancelar la cola y el canto activo, silenciar el amplificador y restablecer la boca. Comprobar el límite de las 22:00 con una canción ya iniciada. Evitar chasquidos.
- Tras una corrección, programar eventos futuros desde el momento actual. No reproducir eventos vencidos. En esta primera entrega BITO puede permanecer visible en silencio de noche. Documentar que el ahorro aún no está activo.

### Prueba de salida de 1.2.0

1. Probar 00 menos uno, 23 más uno, 00 minutos menos uno y 59 más uno. Verificar que cambiar minutos no modifica horas.
2. Mantener un dedo apoyado 5 s. Solo debe cambiar un campo. La última suelta no debe provocar una reacción de atención.
3. Ajustar 21:59 y lanzar g unos segundos antes de las 22:00. Verificar silencio al cruzar el límite. Repetir el arranque a las 23:30, sin sonido inicial.
4. Probar 23:59 → 00:00 y 07:59 → 08:00. Corregir hacia atrás y hacia adelante. Comprobar que la mañana habilita sonidos sin disparar una ráfaga.
5. Medir desfase contra un reloj de referencia al configurar y después de una noche. Registrar el resultado. Usar reloj simulado en tests/reloj.cpp para no depender de esperas reales.

## 1.2.1 · Rutina y sueño visible

| Hora local | Comportamiento |
| --- | --- |
| 08:00–19:59 | Vida normal de la 1.1. Al salir del sueño, estiramiento y apertura gradual de ojos. |
| 20:00–21:29 | Más pausas y menos saltos espontáneos. |
| 21:30–21:59 | Cabeceos, bostezos y hojas caídas. «Tengo sueñito» puede ocupar un turno normal de mensaje. |
| 22:00–07:59 | Silencio absoluto. Cerrar los ojos, acomodar el cuerpo y dejar reposar las hojas. |

Si se configura una hora nocturna, dibujar directamente la pose dormida. Al entrar en la noche, retirar el cartel y cancelar eventos de día. Probar 45 s de respiración lenta antes de apagar la luz. Si se adelanta la hora directamente al mediodía, mostrar la escena de día sin representar toda la mañana. Al despertar reprogramar cantos y mensajes con pausas normales.

**Prueba.** Revisar transiciones, ausencia de rastros y silencio incluso con caricias. El personaje debe distinguirse de la pose de llanto. La boca no debe conservar el último nivel de audio.

## 1.2.2 · Ahorro y despertar por movimiento

Empezar con Light-sleep. El beneficio se mide sobre la placa completa. No proyectar autonomía a partir del consumo teórico del chip.

1. Validar primero el QMI8658 despierto. Reutilizar el driver local, comprobar identificación, línea INT en GPIO 10, polaridad y liberación de la interrupción. Calibrar una agitación suave y deliberada frente a apoyar el dispositivo o mover la mesa.
2. Al dormir, detener dibujo y transferencias, coordinar la pausa de la tarea I2S, dejar GPIO 15 bajo y apagar la luz en GPIO 6. Probar el reposo del panel por separado. Comprobar que la configuración del núcleo admite las fuentes de despertar elegidas.
3. Armar un temporizador hasta las 08:00 y la interrupción de movimiento. Incluir comprobaciones internas espaciadas de batería. Para la corrección horaria, permitir que un botón despierte al procesador y validar la combinación con la pantalla apagada. Una pulsación aislada no despierta al personaje.
4. Al volver, comprobar primero energía y hora. Validar movimiento antes de encender la luz. Si fue vibración incidental, limpiar la interrupción y volver a suspender. Si falla la IMU, conservar temporizador y corrección manual, dejando constancia del fallo por serie.
5. Una agitación válida abre una vigilia silenciosa de 30 s desde la última interacción. Si dan las 08:00 durante esa ventana, continuar despierto. Si sigue siendo de noche y cesa la interacción, retomar el sueño. El toque solo no despierta desde el sueño nocturno.
6. Restaurar panel y buses en orden, invalidar la copia del cuadro previo si corresponde y enviar un cuadro completo antes de encender la luz. Evitar saltos de animación y repeticiones de eventos acumulados.

**Prueba.** Repetir diez ciclos, medir falsos despertares y comparar dos noches de duración similar, con y sin ahorro. Verificar que un temporizador interno de batería no encienda luz ni sonido. Registrar la desviación horaria tras dormir.

## 1.2.3 · Dormir por batería agotada

**Regla prioritaria.** Con energía crítica, ni la hora, ni la agitación, ni el tacto, ni un reinicio deben devolver a BITO a la actividad normal. Solo una recarga comprobada permite salir. Si todavía es de noche, vuelve al sueño nocturno.

### Primero medir

- Revisar el esquema de la revisión física y el código de Hall. Buscar señal de alimentación externa o estado del cargador que el firmware pueda leer. Probar cargador de pared, USB de datos y batería sola. La presencia de una sesión serie no sirve como criterio general.
- Contrastar el ADC de GPIO 0 con la implementación existente. Registrar muestras al cantar, en reposo, con luz apagada y al conectar y desconectar. La recuperación de tensión al quitar carga puede imitar una recarga.
- Definir umbrales de entrada y recuperación separados, con filtrado y varias lecturas estables. No fijar porcentajes sin calibración. Si la placa solo permite inferir la carga por voltaje, informar la limitación y mantener la función estricta en prueba hasta validar la detección. No afirmar que está garantizada.

### Después integrar

Con poca energía BITO baja los brazos y bosteza. Puede decir «Necesito recargarme» si está despierto. En nivel crítico omitir cualquier espera de cartel, apagar pantalla y audio y suspender. Comprobar el estado al arrancar antes de mostrar el reloj. Conservar la condición crítica entre reinicios si hace falta, escribiendo solo en transiciones.

Preferir una señal física de alimentación para despertar. Si se requiere sondeo, hacerlo con la escena apagada y medir su costo. Para volver a la actividad exigir evidencia de recarga y energía estable. Si el circuito corta toda alimentación, comprobar si el cable por sí solo arranca la placa o si hace falta PWR. Ante pérdida de hora, pedirla una vez recuperada la energía.

**Prueba.** Simular umbrales antes de probar con batería. Cubrir caída breve durante canto, rebote de tensión, agitación a las 08:00 con batería crítica, reinicio sin carga, conexión breve y recuperación de día y de noche. Evitar ciclos continuos de encendido y apagado.

## 1.2.4 · Una tarde pensativa

Conservar la felicidad existente y sumar episodios temporales de ánimo, con inicio, duración y recuperación. El sueño y la energía tienen prioridad sobre la pose emocional. Estar cansado no implica estar triste.

- Probar una oportunidad cada 45–90 minutos de vigilia tranquila. Variar entre continuar como está, explorar con curiosidad o ponerse pensativo. Solo algunos episodios pensativos derivan en tristeza leve. Tiempos experimentales, ajustables según la observación.
- Ejemplo de prueba forzada. BITO baja la mirada, juega con una hojita durante 20 s y después se entristece por 1–3 min. Una caricia relaja las cejas, devuelve la sonrisa y acorta el episodio. Sin intervención se recupera gradualmente.
- Evitar que una felicidad alta oculte toda la secuencia. Aplicar una pose emocional temporal y volver al estado base al concluir. Reservar el llanto intenso para diagnóstico hasta evaluar la tristeza leve. Sin culpa, castigo por ausencia ni pedidos repetidos.
- Filtrar frases y canciones según la emoción visible. Mantener el historial de tres mensajes, su duración normal y los silencios. Pausar los episodios durante interacciones especiales y cerrarlos al dormir.

**Prueba.** Usar secuencias reproducibles en modo de ensayo. Verificar recuperación con y sin caricia, transición a la noche y ausencia de canciones alegres durante la tristeza. En uso diario observar si Fer reconoce el cambio de ánimo antes de leer un mensaje.

En 1.2 se ensaya el ánimo con el BITO juvenil actual. A partir de 1.3, aplicar esas variaciones espontáneas solo en juventud y vejez.

# 1.3 · Cada huevo tiene su historia

## 1.3.0 · Identidad y continuidad

Generar la identidad una sola vez al crear el huevo. Derivar semillas independientes para aspecto, temperamento, voz y cada tema. La actividad táctil y el orden de los sorteos de animación no deben cambiar la composición. Guardar las partituras o conservar el generador correspondiente a cada versión para que una actualización mantenga canciones y rasgos.

| Rasgo | Variación propuesta | Límite |
| --- | --- | --- |
| Piel y mejillas | Menta, turquesa, lima, celeste, lavanda o durazno | Paletas comprobadas con fondo, ojos y lágrimas |
| Hojas y ojos | Ángulo, asimetría y proporciones sutiles | Conservar silueta y ajustar las zonas de toque |
| Temperamento | Curioso, tranquilo, juguetón o cariñoso | Variar pausas y gestos sin anular cuidados ni silencio |
| Voz | Registro y articulación propios | Mantener volumen cómodo y alturas reproducibles |
| Música | Tres temas y una preferencia | Ninguna preferencia excluye los otros temas |

Probar varias semillas fijas en una lámina con las cuatro edades. La misma semilla y versión deben producir la misma ficha. No prometer que dos individuos jamás coincidirán en algún rasgo.

## 1.3.1 · Incubación y nacimiento

**El nacimiento es automático al cumplirse exactamente tres horas desde la creación del huevo.** Se cuentan 10.800 segundos de vida, incluido el sueño. Las caricias provocan respuestas y permiten acompañar al huevo. Su cantidad, la presencia del chico y la actividad de la pantalla jamás condicionan, aceleran ni demoran el nacimiento. Cambiar la hora local tampoco afecta el plazo.

| Tiempo desde la creación | Escena propuesta |
| --- | --- |
| 0–60 min | Cascarón intacto, balanceos y reacción suave a caricias |
| 60–120 min | Vibraciones y pequeños golpecitos desde adentro |
| 120 min–2 h 59 min 50 s | Grietas finas y balanceos cada vez más claros |
| Últimos 10 s | Dos o tres soniditos amortiguados con el timbre del individuo. Tras una pausa, el huevo tiembla y la grieta se abre |
| 3 h exactas | Se separan las dos mitades y aparece BITO niño. Comienza la niñez |
| Segundos siguientes | Parpadea, despliega las hojitas y, si es de día, ensaya su primer motivo musical |

La duración de diez segundos para el preludio es ajustable. Comenzarlo antes del plazo permite que el niño aparezca a las tres horas. Dar prioridad a esta secuencia sobre los cantos y mensajes ordinarios. Un toque, una caricia o un fallo de audio nunca deben frenar la transición.

**Sueño y energía.** Entre las 22:00 y las 08:00 mantener silencio incluso durante el preludio. Si la pantalla está apagada, conservar el descanso. Al despertar ya estará el niño con la edad que corresponda. Con energía crítica y alimentación todavía presente, aplicar la misma regla de continuidad sin activar la pantalla ni el parlante. Si se corta totalmente la alimentación se aplica la regla general de huevo nuevo.

**Implementación y prueba.** Hacer depender la etapa del tiempo acumulado. Al cruzar el umbral, registrar el inicio de la niñez en el instante previsto, incluso si la siguiente actualización ocurre tarde. Separar ese cambio de la animación para que una suspensión o reinicio recuperable no duplique la eclosión. Probar sin tocar el dispositivo durante las tres horas, con muchas caricias, con reloj corregido, al atravesar las 22:00 y al reanudar después del plazo. Comprobar huevo a los 10.799 s, niño a los 10.800 s y una única transición a los 10.801 s. En modo rápido usar tres minutos y conservar el orden de los eventos.

## 1.3.2 · Crecer sin perder la identidad

| Etapa | Duración desde su entrada | Conducta |
| --- | --- | --- |
| Huevo | 3 horas exactas | Balanceos, grietas y sonidos amortiguados |
| Niñez | 7 días completos desde la eclosión | Pequeño, ojos grandes, torpe y alegre. Solo el hambre o la energía baja pueden entristecerlo |
| Juventud | Un año, propuesto como 365 días desde el fin de la niñez | Aspecto actual, repertorio completo y variaciones emocionales |
| Vejez | Indefinida | Hojas doradas, gestos pausados, anteojos opcionales y humor amable |

En la niñez, hasta que llegue 1.5 solo la energía baja puede causar tristeza. Conservar la felicidad interna separada de la pose por cansancio. Aumentar el vocabulario de «¡Hola!» y «¡Mimos!» a frases breves. En la vejez probar «Lo lindo lleva tiempo», «Hoy aprendí algo» y «Qué bien hace reír». Medir las frases con la fuente real. No inventar recuerdos. No hay muerte ni reinicio por edad.

Separar cambios de etapa y animaciones. Si el aniversario ocurre de noche, presentar la transformación en el siguiente despertar normal. Validar límites un segundo antes, en el instante exacto y un segundo después. Mantener en todas las edades la posición baja, la franja superior libre y la respuesta táctil coherente con el tamaño.

## 1.3.3 · Tres composiciones desde el nacimiento

Antes de cerrar 1.3, generar y guardar como mínimo tres partituras originales por individuo. Cada una lleva notas relativas, duraciones, silencios y separación en frases. Conservar los trinos cortos de 1.1. La canción anterior sirve como referencia de escucha. Tres transposiciones de aquella canción no cumplen el requisito.

# 1.4 · Que se lo reconozca por su canto

## 1.4.0 · Componer tres temas distinguibles

| Tema | Firma musical | Desarrollo | Duración juvenil orientativa |
| --- | --- | --- | --- |
| A · Alegría | Tres notas cortas ascendentes y una larga | Repetición con respuesta y final saltarín | 12–18 s |
| B · Curiosidad | Salto amplio, silencio y dos notas cortas | Pregunta y respuesta con pausas desiguales | 10–15 s |
| C · Serenidad | Nota sostenida y descenso por pasos | Frases ligadas, respiración amplia y cierre suave | 15–22 s |

Para cada tema componer un motivo de entrada, una respuesta, un regreso reconocible y un cierre. Variar el contorno y el patrón de ataques entre temas antes de aplicar tempo, timbre o tonalidad. Comparar los primeros compases normalizados por altura y tempo. Regenerar coincidencias con intentos limitados y un patrón alternativo propio por tema. No forzar las tres piezas al mismo molde de 48 notas.

## 1.4.1 · Ocho interpretaciones por tema

Preparar ocho variantes por composición. Conservar reconocible el inicio y variar sobre todo la respuesta o la última frase.

| Variante | Cambio audible |
| --- | --- |
| 1 | Interpretación base |
| 2 | Eco breve y más suave de la respuesta |
| 3 | Dos notas de adorno antes del cierre |
| 4 | Desplazar un acento y compensar la pausa |
| 5 | Sostener la nota central y acortar el remate |
| 6 | Respuesta en otro registro dentro del rango útil |
| 7 | Trino corto seguido de un silencio |
| 8 | Cadencia alternativa que vuelve al centro tonal |

Objetivo de 24 interpretaciones por individuo. Permitir microvariaciones de tempo de hasta ±15 %, intensidad y deslizamiento. No acumular todos los efectos a la vez. Si una variante coincide con otra después de limitar el registro, elegir otra ornamentación.

## 1.4.2 · Cuándo y cómo canta

- Conservar como punto de partida los trinos cada 2–6 min y una canción cada 3–5 cantos espontáneos elegibles. No aumentar la frecuencia para exhibir el repertorio.
- Sortear los tres temas sin reposición por bloques. Evitar que el primero del bloque siguiente repita el último del anterior. Rotar las ocho variantes por tema. La preferencia individual influye en el orden. Si el ánimo no acompaña, posponer la canción sin acumular deuda.
- Huevo y niñez interpretan fragmentos. En la juventud aparecen las tres melodías completas. En la vejez bajar suavemente el tempo y alargar las pausas conservando los motivos.
- Reutilizar bito_canto.h, bito_audio.cpp, ES8311, I2S y el nivel publicado para la boca. Componer fuera de la tarea de audio, con buffers acotados. Ante contacto, terminar la nota actual y dar prioridad al gesto. A las 22:00 o con energía crítica prevalece el silencio inmediato.

## 1.4.3 · Prueba de oído

**La prueba importante es distinguir la canción de la interpretación.** Usar un modo de ensayo local con identificadores por serie, sin títulos en la pantalla.

1. Escuchar una versión base de A, B y C en el parlante real. Después reproducir nueve fragmentos mezclados, tres variaciones de cada tema, sin mirar la etiqueta. Meta inicial propuesta para la prueba con Fer, identificar al menos 7 de 9. Si dos piezas se confunden, cambiar su ritmo inicial o contorno antes de añadir adornos.
2. Comparar dos individuos con el mismo repertorio de categorías. Verificar que se distingue la voz y que al cambiar de edad aún se reconoce el tema.
3. Simular 1.200 selecciones elegibles. Comprobar ausencia de repetición inmediata, cobertura de variantes, duración acotada, silencios nocturnos e interrupciones. Repetir en placa con carteles, caricias y cosquillas. Comparar FPS, memoria mínima y confort auditivo con 1.1.

# 1.5 · La primera merienda

Recuperar la propuesta de la frutilla. Contar vigilia desde la última comida, con valores iniciales de 20 min para el primer indicio, 30 min para ofrecer y 60 min para habilitar «Tengo hambrita» en un turno normal. Pausar durante el sueño. El huevo no come. No hay deuda de comidas ni castigo. Guardar el apetito solo para el mismo individuo. Un huevo nuevo comienza de cero.

Agregar poses a la composición existente en BITO.ino. Conservar las coordenadas relativas, el fondo, la sombra y la transferencia de diferencias por fila. Usar primitivas de dibujo y el lienzo actual, sin otro cuadro completo en RAM.

1. **Indicio.** Bajar la mirada, acercar una mano a la pancita durante unos 2 s y recuperar la postura. Alternar pequeños detalles, por ejemplo una inclinación de las hojas. Dejar varios minutos de calma entre indicios.
2. **Oferta.** Con la escena libre, agitar una hoja y animar la caída de una frutilla roja con hojitas verdes hasta la mano. Mantener la trayectoria debajo de la zona de texto. Sostenerla a un lado del cuerpo, separada de la zona central de cosquillas. Probar 24–28 px de fruta y un área táctil mínima de 40 × 40 px dentro de la pantalla.
3. **Espera.** Mostrar la fruta unos 25 s. Si nadie responde, guardarla con naturalidad y repetir la oferta tras 3–5 min de calma. En prueba rápida, usar 8 s de oferta y 5–10 s de espera. No acumular eventos. Tras una ausencia larga, presentar una sola oferta.
4. **Comida.** Llevar la fruta a la boca en unos 400 ms. Dos mordiscos reducen visiblemente su tamaño. Al tragar, registrar una sola comida y retirar la fruta. Cerrar los ojos, sonreír y emitir un trino corto de satisfacción reutilizando el audio actual. Duración total sugerida de 3–4 s.

Usar contacto y suelta sobre la fruta. Si el dedo se desliza, conservar la trayectoria para caricias y cosquillas. Evitar que un dedo ya apoyado acepte la oferta. Probar que cada comida cuenta una vez y que se entiende con el sonido apagado.

# 1.6 y 1.7 · Paseos y recuerdos

- **1.6.** Medir el QMI8658 caminando, en escritorio, en mochila y durante una sacudida. Separar movimiento sostenido de la señal de despertar. No inferir distancia ni ubicación. Mostrar entusiasmo al volver sin mostrar estadísticas.
- **1.7.** Conservar un historial pequeño de experiencias del individuo, por ejemplo su primera canción completa o un paseo. Permitir preferencias suaves. Solo mencionar recuerdos registrados. El siguiente huevo comienza sin recuerdos anteriores.

# Integración y entrega

Responsabilidades sugeridas, adaptables a los archivos actuales. bito_reloj.h gestiona edición y hora. bito_descanso.h coordina energía y sueño. bito_vida.h maneja edad y etapas. bito_identidad.h genera rasgos. bito_repertorio.h compone partituras. Mantener BITO.ino como coordinador y reutilizar el dibujo, el toque y el audio probados. Sin un segundo lienzo adicional para cada edad.

Una única decisión por ciclo debe gobernar luz, audio y escena, en el siguiente orden.

1. Energía crítica.
2. Hora desconocida o ajuste solicitado.
3. Sueño nocturno o breve despertar silencioso.
4. Vigilia, gestos y ánimo.

La prioridad de energía prevalece incluso cuando se edita la hora. El bloqueo de audio se aplica también en la tarea de reproducción. Los ensayos acelerados deben usar tiempo simulado sin alterar la hora diaria.

En cada entrega informar cambios, compilación, memoria, pruebas locales, resultados físicos y pendientes. Conservar la configuración de Arduino CLI del proyecto con FlashSize=16M y CDCOnBoot=cdc. No cargar automáticamente el firmware durante esta planificación. Al cerrar la versión actualizar AGENTS.md, documentar la recuperación, verificar el respaldo y dejar apagados los modos de prueba.

### Referencias para la implementación

- [Waveshare · placa y recursos de la variante C6](https://docs.waveshare.com/ESP32-C6-Touch-LCD-1.54)
- [Espressif · reloj del sistema](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/system/system_time.html)
- [Espressif · suspensión y fuentes de despertar](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/system/sleep_modes.html)

Contrastar las API con la versión de ESP-IDF incluida en el núcleo Arduino instalado en la Mac.
