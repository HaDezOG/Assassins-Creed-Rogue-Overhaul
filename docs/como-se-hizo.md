[Rogue Overhaul](../README_ES.md) | [English](making.md)

# Cómo se hizo

### Cómo nació

Rogue es un gran juego que llevaba años mereciendo algo a su altura. Este proyecto empezó por algo pequeño: sus menús no llenaban una pantalla ancha. Arreglar eso llevó a los mapas, los mapas al HUD y el HUD a un menú que se abre mientras juegas.

La primera versión salió el 22 de diciembre de 2026, y desde entonces le ha dado forma la gente que lo juega. El menú que funciona en cualquier copia, la máscara que de verdad protege del humo, el clima, los enemigos más duros, tus propias teclas y jugar como otros personajes salieron de sus comentarios.

**El objetivo:** que cualquiera disfrute Rogue como se merece, gratis y sin tocar lo que ya lo hace grande. La historia, los personajes y tu progreso siguen siendo tuyos.

### Cómo se hizo

El mod es un conjunto de complementos pequeños en C. `dinput8.dll` los carga al abrir el juego y casi todo ocurre en memoria: al cerrarlo solo quedan tus ajustes y los registros. Solo los trajes templarios y los mods de tipo `.forge` escriben en un archivo del juego, y lo deshacen exactamente.

<p align="center"><img src="how-es.svg" alt="Cómo funcionan las partes" width="1000"></p>

#### Un menú para cualquier copia del juego

Las copias de Steam y de Ubisoft Connect tienen las cosas en sitios distintos. En vez de direcciones fijas, el menú lleva una descripción de cada función que necesita y la busca al abrir el juego. Son 125 cosas y 420 descripciones.

#### Vestirse de otra persona

1. El juego construye a la otra persona con sus propios archivos, sin que se vea.
2. Cada pieza pasa al esqueleto de Shay, hueso por hueso. Los abrigos y las capas tienen huesos que él no tiene: esos siguen al más cercano.
3. La capa se copia para que la mueva la propia física de telas del juego.
4. El cambio se hace entre imagen e imagen, nunca mientras se dibuja una, y las piezas que ya no lleva se reutilizan: el juego no sabe contar más de 255.

#### Coser un traje

<table><tr><td width="45%"><img src="making-outfit.gif" alt="Del patrón al traje terminado"></td><td valign="top">Primero se pintó cada tela del abrigo de Shay de un color y con un número, dentro del juego, para saber qué es cada cosa.<br><br>Luego cada una recibió su color, su desgaste, sus ribetes y sus cruces. El diseño es propio, y los pliegues y la luz salen de la tela de tu propio juego. Por eso lo dibuja tu PC la primera vez, en unos dos segundos, y aquí no se comparte ninguna imagen del juego.<br><br>El original sigue en el archivo. Al apagar el traje se vuelve a él, y el archivo queda idéntico.</td></tr></table>

#### Redibujar el HUD

Los marcos azules, las barras y más de 100 iconos se recolorearon uno por uno. Los mapas se repintan mientras el juego los dibuja, así que tu progreso y tus marcas siempre están bien.

#### Un mod dentro de un .forge

<p align="center"><img src="forge-es.svg" alt="Los datos nuevos van al final del archivo y el índice apunta a ellos" width="1000"></p>

El juego guarda sus cosas en archivos `.forge`, y hasta ahora cambiar uno era desempaquetarlo con AnvilToolkit y volverlo a empaquetar. El launcher lee el contenedor, los bloques comprimidos y la lista de archivos de dentro, rehace el bloque que cambia con su propio compresor LZO y lo escribe al final. Después apunta el índice allí.

- Varios mods del mismo archivo conviven, y al apagar uno los otros siguen.
- Si Steam o Ubisoft reponen el archivo original, el launcher se da cuenta y muestra el mod como apagado.
- Un mod hecho para otra versión del juego se rechaza antes de escribir nada.

#### La partida que funciona

<p align="center"><img src="saves-es.svg" alt="Cómo copia las partidas el launcher y recuerda la última buena" width="1000"></p>

Desde la R35 reponerla sola viene apagado: se enciende en Opciones, y si no, eliges tú la copia.

Una sesión puede terminar bien y aun así dejar una partida que no carga. Por eso se marca como buena la que el juego **cargó**, no la que dejó al cerrar. Si una partida que ya funcionaba cierra el juego, no se toca, porque entonces la causa es otra.

#### Correr agachado

La animación del juego va a 1,4 m/s, se le diga la velocidad que se le diga. Así que se le adelanta un poco más por el camino que acaba de andar él solo. Contra una pared no avanza solo, así que no hay nada que sumar, y antes de cada paso se comprueba el suelo para que no salga corriendo de un tejado.

### Qué se tuvo en cuenta

| | |
| --- | --- |
| **Tu juego** | `ACC.exe` nunca se modifica. Lo único del juego que se incluye son los tres archivos de ajustes, 10 KB, de No slow motion, de ForkNuke |
| **La historia** | Los trajes llevan la cara que Shay tiene en esa etapa, joven o adulto. Los disfraces de las misiones no se tocan |
| **Volver atrás** | Cada parte se quita por separado y el juego queda como estaba |
| **Fallos** | Una opción que falla tres veces se apaga sola, y un registro dice por qué |
| **Tus manos** | Todo funciona con mando, teclado y ratón, con los botones que tienes en pantalla |
| **Otros mods** | Comparte el cargador con cualquier mod que use archivos `.asi` |
| **Confianza** | El código es público, y los complementos pequeños salen idénticos al compilarlos |
| **El clima** | Si una misión trae su propio clima, se respeta |

### Cómo se probó

| | |
| --- | --- |
| **Personajes** | Los 35 fotografiados por delante y por detrás. 370 cambios al azar, en dos sesiones, sin ningún cierre |
| **Juego limpio** | Probado con las descargas tal cual, sin nada más en la carpeta del juego, y otra vez con ReShade |
| **Cargar** | Cargas y recargas con cuatro configuraciones, con y sin personaje |
| **Traje templario** | Puesto y quitado: el archivo del juego queda idéntico, byte a byte |
| **Quitar partes** | Cada parte quitada por separado, con el resto puesto |
| **Mods en archivos .forge** | Con un `DataPC.forge` real: encender, apagar, tres a la vez y un corte de luz a medias. Siempre queda idéntico, byte a byte |
| **Partidas** | 13 casos simulados, con partidas rotas, dos cuentas y una tienda desconocida |
| **Agacharse** | 200 toques de 40 a 270 ms sin fallar ninguno, con un mando que llega al juego por dos caminos a la vez |
| **Antivirus** | Analizado con Windows Defender y consultado en [VirusTotal](../ANTIVIRUS.md#español) |

**Probado en** Windows 11 a 2560x1080, con una RTX 5060 Ti y un DualSense. Otras resoluciones y tarjetas no se han probado aquí: si algo se ve mal en la tuya, abre un issue.

**Lo probado en el juego y lo que falta:** la revisión 30 se jugó en ese PC el 29 de diciembre de 2026. Funcionaron agacharse, el silbido de pie y colgado, y escalar paredes lisas. Solo se vieron en pruebas simuladas: la línea que recuerda enfundar, las últimas correcciones de la escalada (por eso va en el paquete Experimental) y el arranque seguro en un PC donde el juego se cerraba.

**No está:** cambiar de barco, posturas de combate y gestos. Aún no hay una forma de hacerlo que funcione.

### Por qué fiarte

- **Todo el código está aquí.** Puedes leer cada línea y compilar los complementos tú mismo. Desde la 2.11.0 casi todos salen idénticos, byte a byte. [Cómo comprobar cada archivo](../ANTIVIRUS.md#español).
- **No sale del juego.** Los complementos no se conectan a internet. El launcher pregunta a GitHub si hay una versión nueva y a Nexus Mods por la imagen de cada mod, y nada más. Nada arranca con Windows ni recoge nada tuyo.
- **Es gratis.** Sin anuncios, pagos ni cuentas.
- **Te dice qué falló.** Cada complemento escribe un registro en texto normal, y solo en tu PC.
- **Dice lo que no sabe.** Lo que no se ha probado o no se pudo hacer está escrito en esta página.

### Las partes y su código

| Parte | Archivo en `plugins` | Código |
| --- | --- | --- |
| Launcher e instalador | `RogueOverhaul-Setup.exe` | [`launcher/`](../launcher) |
| Menú debug | `AC-Rogue-Cheats.asi` | [`plugins/gen/`](../plugins/gen) |
| Mapa, HUD y menús | `AC-Rogue-Menu-Background.asi` | [`plugins/fondo/`](../plugins/fondo) |
| Puntero de los menús, retirado por ahora | `AC-Rogue-Menu-Pointer.asi` | [`puntero.c`](../puntero.c) |
| Trajes templarios | `AC-Rogue-Templar-Outfit.asi` | [`traje/`](../traje) |
| Pantalla ancha y FPS | `AC.Rogue.PatchFix.asi` | [PatchFix](https://github.com/playday3008/PatchFix) + [nuestro cambio](../menus-panoramicos.patch) |
| Texturas nítidas, retiradas por ahora | `AC-Rogue-Sharp-Textures.asi` | [`nitidez.c`](../nitidez.c) |
| Mandos: DualSense y DualShock 4 leídos directamente, y reconexión | `AC-Rogue-Controller.asi` | [`mando.cpp`](../mando.cpp), [`mando/`](../mando) |
| Protección del arranque (HDR) | `AC-Rogue-Compatibility.asi` | [`compat.c`](../compat.c) |

Para compilarlo todo y compararlo:

```sh
sudo apt install gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64 libz-mingw-w64-dev
sh plugins/compila.sh     # menú debug, mapa y HUD
sh launcher/compila.sh    # RogueOverhaul-Setup.exe
sh compila.sh /tmp/prueba # puntero y traje templario
```

Todos los ajustes: [docs/ajustes.md](ajustes.md).

### ¿Por qué a algunos no les funcionaba?

**El fallo era del mod, no de tu juego, de tu PC ni de cómo lo instalaste.** Está arreglado en la 2.11.3.

- **No cambiaban el mapa, el HUD ni los menús.** El mod se hizo en un PC con ReShade instalado, y ahí todo funcionaba. Sin ReShade u otra capa parecida, Windows deshacía esos cambios mientras el juego dibujaba. El menú debug y los trajes sí funcionaban, y por eso parecía una mala instalación. La 2.11.2 se probó en un juego limpio, sin nada más instalado.
- **El juego se cerraba al cargar partida.** Hay más de una versión de `ACC.exe`. El menú debug busca cada cosa dentro de la tuya, pero el clima, las armas, los personajes y las espadas rojas del menú se quedaron fuera de esa búsqueda y usaban los sitios de una sola versión. El clima viene encendido, así que en las otras versiones podía cerrar el juego él solo. Arreglado en la 2.11.3. Si el tuyo sigue, [abre un issue](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) con `AC-Rogue-Cheats.log` y `AC.Rogue.PatchFix.log`.
- **El antivirus avisa, o Nexus no deja descargar un archivo.** Algunos antivirus marcan con nombres genéricos los complementos pequeños y sin firmar. Las texturas nítidas están retiradas desde la R36, a la espera de una revisión manual de Nexus. [Qué hace cada archivo y cómo comprobarlo](../ANTIVIRUS.md#español).
- **Tus partidas:** el mod no las borra, y al quitarlo se quedan donde están. El launcher las copia antes de cada sesión.
