[English](crouching.md) | [Volver](../README.md#español)

# Cómo se agacha Shay

<p align="center"><img src="one-button-es.gif" alt="Un botón: agacharse, silbar y levantarse" width="860"></p>

Rogue no tiene botón para agacharse. Shay solo se agacha cuando entra en un arbusto, y se levanta al salir. Así que la postura, los pasos y la forma de verlo ya estaban en el juego: faltaba poder pedirlos.

## 1. Pedir la postura

Al entrar en un arbusto, el juego llama a una función del cuerpo de Shay que suma uno a un contador. Al salir, otra resta uno. Mientras el contador no es cero, anda agachado. El mod usa esas mismas dos funciones.

| Función | Qué hace |
| --- | --- |
| `cuerpo + 0x5d0` | Pide la postura: suma uno. Con el segundo dato a 1, además queda escondido |
| `cuerpo + 0x5d8` | La devuelve: resta uno |
| `cuerpo + 0x600` | Dice si alguien la está pidiendo |

- Es un contador, así que un arbusto de verdad y el botón no se estorban.
- El mod lee los tres trozos de código antes de usarlos. Si no son los que conoce, no toca nada y lo escribe en el registro.
- Se levanta solo en escenas, al timón y si carga otra partida.

## 2. Que no quede invisible

La petición del mod va con el segundo dato a 0: agachado, pero no escondido. Los guardias siguen viéndolo, desde más cerca. El juego ya guarda cuánto ven a alguien agachado en cinco números, y el mod los baja mientras dura la postura. Al levantarse vuelven a su valor exacto.

## 3. Un botón que ya tenía dueño

Círculo (o B) también registra cadáveres y abre cofres. Por eso el botón se reparte por tiempo:

| Qué haces | Qué pasa |
| --- | --- |
| Toque, de pie | Se agacha. El juego no ve el botón |
| Mantener, de pie | Es para el juego: registrar, abrir |
| Toque, agachado y andando | Se levanta al momento |
| Toque, agachado y quieto | Silba |
| Mantener, agachado y quieto | Se levanta |
| En una pared o en el agua | Todo es del juego |
| En combate | El juego lo recibe sin retraso; mantenerlo medio segundo agacha |

Algunos mandos llegan al juego por dos caminos a la vez. Una pulsación cuenta como un solo cambio: en la prueba, 200 toques de 40 a 270 ms agacharon 200 veces.

## 4. El silbido

El juego solo deja silbar a quien está escondido. Al tocar el botón, el mod pide la postura una segunda vez, ahora con el dato de escondido, y le pasa el botón al juego. A los 0,9 segundos la devuelve.

<p align="center"><img src="whistle-es.jpg" alt="Las ondas del silbido en la cubierta de un barco" width="860"></p>

**Visto en el juego:** el 29 de diciembre de 2026, en la cubierta de un barco y en un tejado, salieron las ondas doradas del silbido, y el registro anota cada vez la petición y su vuelta. Durante esos 0,9 segundos los guardias lo toman por escondido. `Whistle = 0` lo apaga, y `Whistle = 2` pasa el botón sin esconderlo, algo que aún no se ha probado.

Cerca de un borde, el juego ofrece «Descolgarse» en el mismo botón. Un toque también lo agacha ahí: mantenlo para descolgarte.

## 5. Correr agachado

La animación avanza a 1,4 m/s aunque se acelere. En cada imagen, el mod mide lo que Shay acaba de andar por sí mismo y lo empuja un poco más en esa dirección, hasta 2,5 m/s. En el juego se midió justo eso.

- Contra una pared no anda, así que no hay nada que añadir.
- Antes de cada empujón se comprueba que haya suelo delante y que no haya un muro.
- En la cubierta de un barco no se empuja.

## 6. La capucha y el pañuelo

Suben juntos al agacharse. Son los del juego: el pañuelo es la máscara de Shay contra el gas.

En la revisión 27, la capucha bajaba nada más dejar de correr. Si justo entonces apuntabas, sus manos iban a la capucha en mitad del disparo. Ahora:

- Mientras apunta, y segundo y medio después, no se mueve.
- Tarda varios segundos en bajar, y nunca lo hace justo después de subir.
- El pañuelo se queda mientras siga la capucha.

## 7. El nombre junto al botón

Sale al lado del botón del juego, en el idioma del juego, y solo mientras el juego dibuja su propio minimapa. En menús, mapa, tiendas, escenas y cargas no aparece. Tampoco cuando no hace falta: solo con soldados cerca o unos segundos al agacharte.

El código está en [`plugins/gen/sigilo.h`](../plugins/gen/sigilo.h), y sus pruebas en [`plugins/sigilo_prueba.c`](../plugins/sigilo_prueba.c).

## El mismo botón, con un arma en la mano

Mantén Círculo (B en Xbox) para enfundar. Después mantenlo otra vez para abrir cofres, registrar cuerpos, usar puertas, tomar el timón o empezar misiones. Una línea bajo los botones del juego lo recuerda mientras lleva el arma fuera y no hay pelea.
