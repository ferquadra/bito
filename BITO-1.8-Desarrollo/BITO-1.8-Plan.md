# BITO 1.8 · Autonomía y cuatro juegos silenciosos

Plan para el agente de programación · Base revisada en ferquadra/bito, [main, 854a2b9](https://github.com/ferquadra/bito/tree/854a2b952325ad776feac44a656acd792f023a72). Comparar con la copia local. Preparar binarios sin cargar firmware en la placa de Joaquín.

**Objetivo de uso.** Joaquín puede irse a natación y volver sin encontrar una cadena de reclamos. Si pasa por delante del dispositivo puede descubrir a BITO entretenido. Cuando decide tocarlo, recibe la misma respuesta expresiva que conoce.

**Encargo.** Implementar 1.8 de forma incremental. Este documento reemplaza el borrador que pedía elegir un único juego. Se incluyen mariposa, pelota, burbujas y avioncito. Completar en orden todos los incrementos que se puedan verificar localmente. Dejar una compilación intermedia de autonomía y otra completa. No esperar una selección de juegos. Informar qué queda sin verificar si falta hardware.

**Estado y límites.** Fer confirmó que el rayito aparece al conectar el cargador de pared. Mantener el detector existente. Esa observación no certifica el final de carga ni la precisión de la estimación. La prueba física de apagado total está aplazada por Fer. No apagar el dispositivo, agotar la batería ni condicionar esta entrega a dicha prueba. La continuidad tras carga y reinicio de software está documentada en ENTREGA-1.7.md.

**Entregas previstas.** 1.8.0 protege la partida y mide la base. 1.8.1 ajusta las intervenciones. 1.8.2 integra los modos. 1.8.3 introduce las cuatro escenas, una por vez. 1.8.4 valida la convivencia y prepara la entrega. Los tiempos son valores iniciales para probar. No agregar pantallas, estadísticas visibles, premios diarios, servicios externos ni cambios a las fases de crecimiento.

## 1.8.0 · Proteger al BITO actual y medir

- Leer AGENTS.md local si existe, ENTREGA-1.7.md y los cambios locales. Conservar la última política de continuidad. El firmware debe conservar al individuo tras perder alimentación. El tiempo apagado no suma edad. No ejecutar `~N~`, borrar NVS ni cambiar particiones. Conservar la incubación acelerada por diez toques que usa esta revisión.
- Guardar fuentes y binarios actuales por separado. Un ZIP del sketch no resguarda la partida. Registrar por serie con ! a 115200 la identidad, etapa, modo y estado de guardado antes y después de cualquier carga autorizada. Verificar qué revisión se instaló. Si falta acceso a la placa, dejar esa verificación pendiente.
- Reutilizar los contadores de BITO.ino. En diagnóstico distinguir trino autónomo, canción, sonido de cartel, llamada de hambre, gesto respondido y aviso de maceta. Contar lo que efectivamente se reproduce. Separar solicitudes explícitas de simples mensajes. No mostrar estadísticas al chico.
- Si hay mediciones previas, comparar 30 minutos con interacción y 90 minutos sin tocar en ambas versiones. Anotar qué interrumpió a Joaquín y qué buscó espontáneamente. Usar un reloj inyectable para ensayar también jornadas completas. Mantener datos de prueba fuera del guardado real.

## 1.8.1 · Menos llamados, misma respuesta

Centralizar intervalos en bito_config.h. Los intervalos siguientes son propuestas iniciales, ajustables después de la prueba. Separar el tiempo de vigilia del reloj local. Usar diferencias sin signo y temporizadores no bloqueantes.

| Ajuste | Base 1.7 | Propuesta 1.8 |
| --- | --- | --- |
| Trino espontáneo | 2–6 min | 8–20 min en modo social |
| Canción completa | Cada 3–5 cantos elegibles | Mantener la sustitución y las variantes |
| Pausa desde que desaparece un cartel | 3–10 min | 15–30 min en modo social |
| Cartel cotidiano | 60 s | 45 s |
| Pedido explícito de afecto | Alternancia entre dos tipos | Una vez como máximo por cada 120 min de vigilia |
| Primer gesto de apetito | 20 min | 2 h |
| Maceta con manzana | Desde 30 min | Desde 3 h |
| Frase de hambre | Desde 60 min | Desde 4 h, una sola vez por ciclo |
| Espera tras retirar la planta | 3–5 min | 30–60 min |

### Mensajes y sonido

En bito_mensajes.h separar intención del tipo de frase. Marcar explícitamente los pedidos, incluso «¡Mimos!», «¡Upa!», «¡Un beso!», «¡Otra vez!» y preguntas que invitan a actuar. Evitar que la alternancia obligue a pedir algo. Ampliar el vocabulario de niñez con frases breves sin demanda, por ejemplo «¡Qué lindo día!», «Estoy contento» y «Qué lindo estar acá». Mantener el filtro de etapa, ánimo, hechos registrados, ancho de texto y las tres últimas frases. No afirmar que ocurrió un evento que el juego no vio.

Los carteles cotidianos se muestran en silencio. En BITO.ino desacoplar CHIRP_MESSAGE y CHIRP_SAD de la aparición automática del globo. Conservar los sonidos de respuesta al contacto. Unificar los límites de llamadas autónomas, incluida la maceta. Si coinciden varios eventos, mostrar solo el de mayor prioridad y volver a sortear los demás. No reproducir una cola al tocarlo, volver del sueño o cerrar el reloj.

Conservar la cinta, la celebración «¡Ya tengo energía!» una vez por ciclo y los avisos de energía existentes. No convertirlos en pedidos afectivos. Los avisos de energía respetan el silencio nocturno. Dejar intacto el control eléctrico.

### Merienda

Cambiar los umbrales en bito_merienda.h sin borrar actividad acumulada ni el contador de comidas. La actividad sigue corriendo aunque BITO esté solo y despierto. Caricias, cosquillas, paseos y juegos no reinician el apetito. El huevo no come. El sueño pausa el cómputo.

Conservar la maceta y el toque breve sobre la manzana. Probar una ventana de 10 minutos visible, ajustable frente a los 30 minutos de la 1.7, para liberar la escena. Si la ignoran, retirar sin penalización y reofrecer tras 30–60 minutos. Los tres tonos de aparición solo se permiten en la primera oferta del ciclo y en modo social. Las siguientes son silenciosas. Al tragar, reiniciar el ciclo y descartar el pedido pendiente. Pasadas cuatro horas, «Tengo hambrita» puede ocupar un turno habitual de cartel en vigilia, sin audio. No apilar raciones ni convertir hambre en llanto. Si la actualización encuentra una partida con más de cuatro horas, escalonar la primera oportunidad para evitar una ráfaga.

## 1.8.2 · Tres modos internos

| Tiempo despierto desde el último contacto intencional | Modo | Comportamiento |
| --- | --- | --- |
| Menos de 10 min | Social | Las respuestas a gestos son inmediatas. Trino cada 8–20 min si corresponde. Carteles con pausa de 15–30 min. |
| Desde 10 hasta menos de 30 min | Independiente | Juegos silenciosos autónomos. Trinos cada 15–25 min. Carteles cada 20–35 min. Sin pedidos de cariño ni canciones completas. |
| Desde 30 min | Tranquilo | Respiración, miradas y juego suave. Trino breve cada 35–60 min. Carteles cada 45–75 min, sin solicitudes afectivas. Las canciones completas quedan para el modo social. |

En arranque o despertar sin interacción, comenzar independiente, sin saludo sonoro, y llegar a tranquilo a los 30 minutos de vigilia sin contacto. Desde el primer gesto reconocido usar los tres tramos completos. Un toque válido, una caricia, cosquillas o alimentar reinician la cuenta. Un paseo detectado, el cargador, un roce fallido, un mensaje o el juego autónomo no la reinician. Los modos no modifican la felicidad, el temperamento ni los recuerdos.

**Implementación sugerida.** Aislar la política en bito_compania.h con una función pura de modo y plazos para cada canal. Programar una sola vez al emitir o cambiar de modo. Al pasar a un modo más tranquilo, calcular el plazo desde la última emisión y respetar el silencio ya cumplido. Si ya venció, añadir una espera aleatoria y evitar un aviso en el instante de transición. Al volver al modo social, evitar que cada caricia vuelva a sortear los temporizadores. Usar el límite de 120 min aunque se cambie de modo. Contar desde el pedido efectivamente mostrado. Al arrancar, aplicar una espera inicial de 120 min para evitar pedidos repetidos por reinicio.

**Prioridad.** Energía crítica, edición de hora y noche conservan sus reglas. Después, nacimiento y cambios de etapa, contacto humano, alimentación y paseo, celebración de carga, cartel o canto ya iniciado, juego autónomo y reposo. No activar juegos durante somnolencia ni batería baja. No cambiar la sensibilidad de toque ni la duración de las reacciones actuales.


### Reglas para que los modos no se estorben

- Usar como referencia de vigilia la actividad acumulada de Vida, con una marca al entrar en vigilia normal. Excluir editor de hora, sueño y despertares nocturnos de cortesía. El tiempo de animación de un juego avanza con un reloj monotónico en milisegundos. No alterar la edad para probar plazos.
- Para cada canal guardar el último evento real, el plazo sorteado y el modo que lo determinó. Pausa del cartel desde su desaparición. Pausa del canto desde su emisión. Si pasa a un modo más activo, acortar un plazo largo una vez y dejar al menos 60 s hasta el siguiente evento espontáneo. Los sonidos en respuesta directa siguen siendo inmediatos. Una interacción jamás provoca por sí sola un canto autónomo pendiente.
- Evitar que el cálculo dependa de un fotograma exacto. Coincidencias de cartel y canto favorecen al cartel silencioso y reprograman el canto. Respetar el silencio mínimo existente entre audios. No interrumpir una canción solo por cruzar el minuto 10. Sí interrumpirla ante un gesto según la lógica actual o al entrar en silencio nocturno.
- El contador de 3–5 trinos elegibles para una canción solo avanza si el evento espontáneo social es audible y la emoción es apta. No cuentan la maceta, el paseo, el toque, los juegos ni un intento descartado. Conservar selección de temas, variaciones, voz individual y registro de canción terminada. Si las canciones se vuelven demasiado escasas, medirlo y comunicarlo antes de cambiar el repertorio.
- Aplicar el límite afectivo a todos los textos que inviten al chico a actuar. La merienda tiene un límite separado de una frase de hambre por comida. Elegir otra frase o dejar silencio si todas quedan filtradas. En la primera infancia verificar que la combinación de vocabulario reducido, historial y modo no bloquee todos los carteles.
- Una vuelta de paseo puede conservar su reacción visual. Su trino espontáneo solo se permite en modo social, con la pausa mínima de audio. No usar movimiento de la mochila como prueba de que el chico quiere atención.
- Marcar la primera oferta como consumida aunque haya sido silenciosa. Recordar si se mostró la frase de hambre. Para sobrevivir a un reinicio sin cambiar la ficha de vida, usar si hace falta un registro auxiliar versionado asociado al ID y al inicio de la comida actual. Escribir solo al cambiar esos eventos. Conservar separación entre ensayo y uso diario. Si falta la marca en partidas migradas con hambre, optar por una primera oferta silenciosa. No reemitir ante cada apertura del reloj.
- A los 120 minutos hacer un indicio breve. Espaciar los siguientes al menos 20 min y suprimirlos cuando ya corresponde la planta. Revisar el temporizador de indicios de 1.7 para que no postergue la oferta de las tres horas. Si un cartel de hambre sigue visible al comer, retirarlo en la animación de tragar.

### Ejemplo reproducible

A las 08:00 se despierta sin cantar. A las 08:05 recibe una caricia y entra en social. A las 08:15 pasa a independiente y a las 08:35 a tranquilo si no hubo más contacto. Si comió justo a las 08:05 y permaneció despierto, puede tocarse la panza desde las 10:05 y mostrar la planta desde las 11:05. La planta será silenciosa aunque nadie la toque. Si a las 11:10 recibe una caricia, responde enseguida y conserva la manzana. Una comida confirmada reinicia el apetito. Si no come, a partir de las 12:05 puede aparecer un único «Tengo hambrita» en un turno normal.

## 1.8.3 · Cuatro juegos autónomos

**Regla de diseño.** Cada juego tiene comienzo y final propios. BITO puede disfrutarlo aunque nadie mire. No dar instrucciones, pedir ayuda, añadir puntuaciones, mostrar objetos coleccionables ni premiar al niño por interrumpirlo. No modificar felicidad, cuidados, comidas, paseos ni recuerdos por jugar solo.

Las referencias BITO-juegos.gif y BITO-escenas.html del paquete comparan las cuatro opciones en simultáneo. En la placa usar una escena a la vez. Redibujar con las primitivas gráficas existentes y los rasgos del individuo. Mantener su tamaño, ojos, color, hojas y postura. No cargar el GIF, HTML ni una secuencia de imágenes en la placa.

### 1.8.3a · Coordinación y mariposa

Crear una máquina de estados sencilla en bito_juegos.h, independiente de Arduino para poder probarla. Estados sugeridos ESPERA, ENTRADA, ACCION y SALIDA. Guardar tipo, inicio, duración, variante y próximo plazo. Exponer una pose temporal con desplazamiento de mirada, brazos, boca, hojas y coordenadas de objetos. El renderizador solo consume esa pose. La cancelación no genera otro contacto.

- **Oportunidades.** En independiente, sortear 5–9 min. En tranquilo, 12–20 min. Contar desde entrada al modo o final del juego. Al pasar de independiente a tranquilo, terminar la escena actual si es apta y programar el intervalo más largo. En social mantener las respuestas habituales. Si hay otro evento prioritario, descartar la oportunidad y volver a sortear sin deuda.
- **Selección.** Rotar los cuatro juegos mediante una lista barajada, sin repetir al cambiar de bloque. Durante la calma de 20:00 a 21:30 usar solo mariposa o burbujas. Desde las 21:30 suspenderlos. No empezar durante un episodio emocional, tristeza visible, crecimiento, nacimiento, paseo, batería baja, celebración, contacto, comida, maceta, cartel ni audio activo. Excluir el huevo. Usar el mismo repertorio en las demás edades y adaptar el alcance de los movimientos.
- **Mariposa, 12 s.** De 0 a 3 s entra por un lateral con dos pares de alas coral y puntos amarillos. De 3 a 7 s cruza en un arco suavemente ondulado y BITO la sigue con los ojos. De 7 a 10 s se posa en la punta real de una hojita, pliega las alas, la hoja baja 2 px y BITO cierra los ojos con una sonrisa. De 10 a 12 s sale por el lateral y la hoja recupera su posición. Probar 22–30 px de envergadura y batido de 3–4 ciclos por segundo. No tapar los ojos.
- **Aceptación.** La mariposa debe poder posarse en la hoja con cualquier semilla y edad. El usuario puede acariciar la cabeza durante el aterrizaje. Confirmar la limpieza del cuadro tras la interrupción antes de reutilizar el mecanismo en las otras escenas.

### 1.8.3b · Pelota, 10 segundos

Una pelota roja de franjas crema y amarilla aparece junto a una mano. Usar radio de 12–16 px según espacio disponible. Durante el primer segundo BITO la empuja. Después dibujar cuatro arcos con alturas decrecientes de referencia de 64, 38, 20 y 9 px. Para cada arco, interpolar la altura con 4 · H · t · (1 − t) para t entre 0 y 1, acortando los tiempos de vuelo con la altura. Comprimir la pelota 1–2 px en el contacto. La sombra permanece en el suelo y se achica con la altura. Hacer que BITO mire la pelota y la reciba con el brazo más cercano durante los últimos 2 s. Diferenciarla de la manzana mediante las franjas y el movimiento. No aceptar una comida por tocarla.

### 1.8.3c · Burbujas, 14 segundos

Durante 2 s BITO redondea la boca. Emitir tres burbujas escalonadas desde el borde de la boca con radios finales de 6, 10 y 15 px. Moverlas hacia un lateral antes de que suban para dejar libre la cara. Dibujar solo un contorno celeste y dos reflejos breves blanco y rosa. Cada burbuja se abre en 4–6 puntos durante unos 200 ms. BITO sigue a la más grande, parpadea y sonríe al final. No abrir el canal de audio. Si empieza un sonido prioritario, devolver inmediatamente el control de la boca a la animación de voz. Mantener las tres burbujas en un arreglo fijo.

### 1.8.3d · Avioncito, 12 segundos

Durante 2 s BITO levanta un avioncito de papel. Componerlo con tres triángulos color marfil, celeste y azul, de unos 30 × 17 px en conjunto. Entre los segundos 2 y 10 recorre una curva amplia desde la mano, planea por encima de la cabeza y vuelve por un costado. Orientar la punta con la tangente de la curva. La estela opcional usa como máximo cinco puntos que se borran al avanzar. En los últimos 2 s atrapa el avión, mueve las hojas y vuelve a reposo. Evitar que el avión pase por delante de la cara o atraviese la cinta. Si falta espacio, usar un arco lateral más pequeño.

### Integración con la pantalla de 240 × 240

1. Leer el táctil una sola vez por ciclo por la vía ya existente. Ante el primer contacto detener el juego en el próximo cuadro y dejar que actualizarToque procese el gesto completo. Un roce descartado puede detener el juego sin activar el modo social.
2. En el loop resolver primero condiciones de descanso, eventos de vida, merienda y paseo. No considerar un juego en marcha como causa para bloquear el crecimiento de la planta. Si aparece un evento de mayor prioridad, cancelar y devolver la pose a la animación correspondiente.
3. En actualizarAnimacion superponer la pose del juego a la respiración. Mantener parpadeos, salvo cuando los ojos deban permanecer cerrados. Suspender miradas y gestos espontáneos incompatibles. Al terminar, sortear nuevos plazos para evitar que salte un gesto vencido.
4. En presentarCuadro calcular un único estado por fotograma antes del bucle de franjas. Dibujar los objetos con anclajes de la pose transformados una sola vez a la escala final. El cuerpo usa crecimiento.escala y el lienzo vuelve a 100 después de dibujarBito. Verificar específicamente la escala infantil del 75 %. Mantener la cinta como última capa. Reservar y=0–44 para mensajes y excluir x=0–48, y=0–58 si la cinta está entrando, visible o saliendo. Incluir el radio del objeto al recortar trayectorias.
5. Si actualizarMensajesYCanto elige un evento cuando el juego ya está calculado, resolver la cancelación antes de presentar ese cuadro. Evitar que una burbuja deje la boca redonda debajo de un canto. Para una salida normal interpolar 200–300 ms. Un toque, la noche y la energía crítica tienen prioridad inmediata.
6. Reutilizar el dibujo por diferencias. Sin framebuffer adicional, asignaciones dinámicas por cuadro ni esperas bloqueantes. Reproducir exactamente la misma escena con lienzo completo y con franjas, incluidos objetos que atraviesan sus límites.

### Mapa de cambios

| Archivo | Responsabilidad |
| --- | --- |
| bito_config.h | Parámetros por modo, duración y activación individual de los cuatro juegos |
| bito_compania.h, nuevo | Tiempo despierto sin contacto, permisos y plazos de intervención |
| bito_mensajes.h | Intención de la frase, límites, vocabulario y elección contextual |
| bito_merienda.h y .cpp | Umbrales, reofertas, consumo de avisos y continuidad entre sesiones |
| bito_juegos.h, nuevo | Estado, selección y cálculo de poses y trayectorias |
| BITO.ino | Integración del toque, arbitraje, dibujo, audio y contadores |
| tests/compania.cpp y tests/juegos.cpp | Reloj y azar reproducibles, límites y cancelaciones |

Mantener bito_audio.cpp, los drivers y la ficha de identidad sin cambios salvo necesidad concreta. Conservar los comandos de diagnóstico existentes. Para forzar una escena, usar únicamente un modo de prueba aislado o comandos de desarrollo sin colisiones, deshabilitados en producción. No usar la partida diaria para adelantar la edad.

## 1.8.4 · Verificación y cierre

| Ensayo | Aceptación |
| --- | --- |
| Dos horas de vigilia desde una comida y un contacto inicial, sin jugar | Sin pedidos de afecto, sin merienda antes de 3 h desde la última comida, sin pérdida de felicidad por ausencia |
| Cinco horas solo desde una comida | Una oportunidad inicial a partir de 3 h, reofertas silenciosas y como máximo una frase de hambre. Sin sanción al regresar |
| Tres horas de caricias y pausas | No más de un pedido de afecto en cualquier período móvil de 120 min. Un gesto no reinicia el hambre |
| 09:59, 10:00, 29:59, 30:00 desde un contacto | Modo correcto y ninguna ráfaga de mensajes ni cantos |
| Día de 14 h con sueño posterior | Registrar máximos y medias por hora en 100 semillas. Separar sonidos provocados por el chico y espontáneos. Cero audio de 22 a 08 |
| Contacto en cada fase del juego | Se conserva el primer gesto. Sin rastros en pantalla ni sonidos involuntarios |
| Reinicio y recuperación simulados | Mismo ID, etapa, melodías y recuerdos. Sin cambios en la semántica NVS ni en la hora perdida al cortar energía |

Para cada uno de los cuatro juegos, simular inicio, mitad y último cuadro. Inyectar toque, caricia, cosquillas, paso a las 22 h, energía crítica y oferta de comida. Verificar que un gesto produzca una sola reacción y que el juego cancelado no se reanude a mitad de camino. Comparar el cuadro completo con la unión de franjas para el mismo instante y semilla. Verificar el fondo en el cuadro siguiente a la salida. Probar también el cruce de las 08 h y la conexión del cargador durante el juego.

En las 100 jornadas contar canciones completas y cuántas partidas quedaron sin ninguna. Con los tramos sociales breves y el intervalo de 8–20 min, es posible que apenas se escuchen. Conservar el progreso entre tramos sociales de una misma vigilia. Informar el resultado para ajustar después de la prueba de uso, sin añadir reclamos para compensar.

Ejecutar los tests existentes y agregar tests/compania.cpp con tiempo simulado, desbordamiento de millis(), pausas por sueño y coincidencia de eventos. Verificar compilación normal y de ensayo. Comparar tiempos de cuadro y memoria libre con la misma placa antes y después. Medir autonomía en una prueba separada.

**Criterio de uso diario.** Durante dos días registrar en qué momentos el sonido interrumpió una actividad, si Joaquín volvió por curiosidad y si dejó a BITO solo con tranquilidad. Si pierde interés, enriquecer primero la respuesta al contacto. Si hay demasiados avisos, reducir el canal que interrumpe.

Entregar cambios, pruebas realizadas, pendientes físicos y tiempos finales. Actualizar las notas de entrega y la guía privada sin publicar AGENTS.md. Mantener desactivados los modos de prueba al finalizar.

### Paquete de entrega

- Dejar dos compilaciones identificadas por revisión, autonomía sola y versión completa. Usar la configuración de placa y partición comprobadas en el proyecto actual. Informar bytes usados, límite real de aplicación, margen, RAM estática y mínimo de heap medido si se dispone de otra placa. No deducir el límite de aplicación de los 16 MB de flash.
- Documentar en ENTREGA-1.8.md los comandos reproducibles, resultado de cada prueba, diferencias respecto de 1.7 y valores finales de configuración. Distinguir simulación, compilación, prueba en placa y observación familiar.
- Poder volver a la versión intermedia desactivando los juegos mediante una constante. Comprobar que la versión anterior pueda ignorar cualquier dato auxiliar. No borrar la partida para retroceder. Dejar la carga en el dispositivo de Joaquín y la prueba de apagado total para cuando Fer las indique.

