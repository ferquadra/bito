# BITO 1.10.1 · Hambre y humor

Pedidos de Fer: con 80 % de hambre una sola planta la dejaba en 0 %, y la cara tiene que acompañar. **Compila y enlaza con el core oficial 3.3.5. No está cargada en ningún dispositivo.**

- Cada fruta baja 40 puntos: de 80 pasa a 40, y con otra a 0. Antes bajaba todo. Más de cuatro horas sin comer no acumula deuda.
- Con más de 60 % de hambre pone cara de **enojado**, también en «Preguntar». Se le pasa al comer, cuando queda en 60 o menos (`BITO_HAMBRE_ENOJO`).
- Si nadie lo toca durante 90 minutos despierto, pone cara **triste** hasta que alguien lo toca (`BITO_SOLO_MS`). Ya no se pone triste al azar.
- Si pasan las dos cosas, gana el enojo.
- Es solo la cara: sigue paseando, leyendo, cantando y jugando igual. Un mimo, una escena o el sueño la tapan.
- Las plantas siguen apareciendo igual que antes, solas o desde el menú.
- Mismo registro en la memoria: no cambian claves, ficha de vida ni particiones.

Pasaron los treinta ejecutables locales, en uso normal y en ensayo.
