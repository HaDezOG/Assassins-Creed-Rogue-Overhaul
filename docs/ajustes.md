# Ajustes de Rogue Overhaul

[English](settings.md) | [Volver](../README.md#español)

En `plugins\AC-Rogue-Menu-Background.ini`; los cambios entran con el juego abierto.

- `ChartMinimap`: 0 el del juego, 1 carta náutica, 2 templario oscuro, 3 clásico (el verde y amarillo de antes). También se cambia en el menú, en Ajustes.
- `RedBlades = 1` (sección `[Weapons]`): hojas rojas en espadas y dagas. Se lee al abrir el juego. Con el menú debug instalado solo las lleva Shay y se cambian en Equipo > Hojas rojas; sin él, las de todos.
- Trajes y armas: en el menú, Equipo. 24 trajes, 24 espadas y 12 pares de pistolas, los del DLC incluidos, cada uno con su imagen, que sale de tu propio juego (aquí no se incluye ninguna). El traje lleva la cara de la etapa de la historia en la que estés, y todo se recuerda al volver a abrir el juego.
- Clima: en el menú, Mundo > Clima. Dinámico (así viene) cambia solo con el reloj del juego: la niebla nace de madrugada y la levanta el sol, la mañana tiende a despejado, las nubes se cargan por la tarde y las tormentas llegan al anochecer, siempre después de nublarse. Si una misión trae su propio clima, se respeta. Auto deja el del juego.
- Personaje: en el menú, Equipo > Personaje. Shay toma el aspecto de otras 35 personas de su juego, con sus capas en movimiento (Haytham, Hope, Liam, Weeks, Aquiles, soldados...), y conserva sus movimientos, sus armas y su historia. Eligiendo Shay vuelve a ser él.
- Ropa de: en el menú, Equipo > Ropa de. Shay viste la ropa de cualquiera de esas personas, con su sombrero, y conserva su rostro y su pelo. Eligiendo Shay recupera la suya.
- Tecla y botones del menú: en Ajustes, elige la fila y pulsa lo que quieras: una tecla sola o con Ctrl, Mayús o Alt, o dos o más botones del mando. Izquierda vuelve a F1 y a Back + Start.
- Enemigos: en Personajes, su fuerza (cada tipo aguanta distinto, y se puede multiplicar por 2 o por 4) y que los que estén cerca se pasen al lado de Shay.
- Traje de inicio: el del juego. El abrigo templario (menú, Shay) y los trajes templarios empiezan apagados.
- Pañoleta: en el menú, su propia página. Shay, joven o adulto, se tapa la cara a la vez que se pone la capucha y se la quita con ella, o por sus propios motivos si las separas. Es la máscara del propio juego: protege del gas y de las bombas de humo, y se la pone sola si le cae una cerca. Es negra; `BlackNeckerchief = 0` deja la tela del juego.
- Trajes templarios: en `AC-Rogue-Templar-Outfit.ini`, `Enabled = 1` y abre el juego. Con `Enabled = 0` el archivo del juego vuelve a ser el que era, aunque hayas borrado antes el plugin y lo vuelvas a copiar. `Style` 1 blanco, 2 negro y rojo; `Name` pone tu nombre en la espalda y la banda del negro y rojo.
- `Colours = 0`: iconos y barras originales.
- `Buttons`: 0 Xbox, 1 DualSense, 2 PlayStation a color.
- Tu propia imagen de fondo: `plugins\AC-Rogue-Menu-Background.jpg` o `.png`.

## Agacharse

En `plugins\AC-Rogue-Cheats.ini`, sección `[Stance]`, o en el menú, en Ajustes y Capucha.

- Un toque del botón (Círculo o B de serie) agacha. Agachado y quieto, un toque silba y mantener levanta; andando, un toque levanta. En combate hay que mantenerlo medio segundo. [Cómo funciona](agacharse.md).
- `Hold = 1` vuelve a lo de antes, mantener para agacharse. `Whistle = 0` quita el silbido.
- `Crouch`: 0 Círculo/B, 1 Cruz/A, 2 Cuadrado/X, 3 toque de L2/LT, 4 R2+R3, 5 ninguno. `ScanCode` es la tecla, 29 es Ctrl izquierda.
- `Sight`: cuánto les cuesta verte agachado. 0 como el juego, 1 un 35 % menos, 2 un 60 % menos.
- `Label = 0` quita el nombre junto al botón. `HoodCrouch` decide si la capucha se pone al agacharse.

## Capucha, pañoleta y recarga

En `plugins\AC-Rogue-Cheats.ini`, sección `[Menu]`. Todo está también en el menú, menos la tecla.

- `Hood` y `Neckerchief`: 0 como el juego, 1 automática, 2 siempre, 3 nunca, 4 a mano.
- `NeckerchiefWithHood`: 1 va con la capucha, 0 sigue sus propios motivos.
- `HoodDetected` y `HoodSmoke`: 1 se pone al ser visto, y en el humo o el gas. `HoodEnemyNear`: 0; con 1, también cuando hay enemigos cerca.
- `RestoreDelay`: 1500, las milésimas que esperan antes de bajarse cuando ya nada las pide.
- `FastLoading`: 0 la del juego, 1 (x1,5), 2 (x2, así viene) o 3 (x3).
- `LoadKey`: la tecla de recargar, si la cambiaste en el juego, con su código de Windows: 82 es la R.

Salvo en «como el juego» y «nunca», la pañoleta sigue poniéndose sola en el humo y el gas.

## Escenas de la historia

En `plugins\AC-Rogue-Cheats.ini`, sección `[Cinematics]`. Las dos están encendidas si no aparecen.

- `PreserveOriginalCutscenes`: en las escenas, Shay sale como lo tiene el juego. El aspecto y la ropa de otros, el abrigo templario, la pañoleta, las hojas rojas y una velocidad distinta de 1x se apartan, y vuelven al acabar. Si elegiste la capucha «siempre» o «en escenas», eso se respeta.
- `PreserveOriginalHair`: el pelo y la coleta, como los tiene el juego.

## Cuánto tarda en arrancar

`plugins\AC-Rogue-Startup.log` dice cuándo estuvo lista cada parte, en milisegundos.

## Launcher

- Tus partidas se copian en `Documentos\RogueOverhaul\Saves`. Las que llevan `-OK` cargaron y te dejaron jugar. Nunca se borra ninguna.
- Los mods de otros autores se guardan en `Documentos\RogueOverhaul\Mods`. Una imagen `preview.jpg` dentro de la carpeta de un mod sale en su fila.
- «Recuperar sola una partida buena» se apaga en Opciones.
