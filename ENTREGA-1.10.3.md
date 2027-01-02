# BITO 1.10.3 · Menos brillo a los 10 minutos

Pedido de Fer para ahorrar batería. Incluye todo lo de la 1.10.2. **Compila y enlaza con el core oficial 3.3.5. No está cargada en ningún dispositivo.**

- Sin un toque, un botón ni movimiento durante **10 minutos**, la pantalla baja a un tercio en cuatro segundos (`BITO_TENUE_MS`). Antes eran 2 horas.
- Cualquier contacto o movimiento la devuelve al máximo en 0,3 s. El toque además hace lo de siempre.
- BITO sigue igual con la luz baja: pasea, lee, canta, juega y come.
- Enchufado no baja el brillo, como antes.
- La tormenta dependía del mismo tiempo. Ahora tiene el suyo, `BITO_PRESENCIA_MS`, de 2 horas, y aparece con la misma frecuencia.
- La siesta sola a las 4 horas no cambió.
- Mismo registro en la memoria: no cambian claves, ficha de vida ni particiones.

Falta medir en el aparato cuánto más dura la batería.

Pasaron los treinta ejecutables locales, en uso normal y en ensayo.
