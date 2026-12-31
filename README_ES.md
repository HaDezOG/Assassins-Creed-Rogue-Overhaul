<p align="center"><img src="docs/logo.svg" alt="Rogue Overhaul" width="100%"></p>

<h3 align="center"><a href="README.md">English</a> &nbsp;|&nbsp; <b>Español</b></h3>

<p align="center"><img src="docs/banner-r35.jpg" alt="Assassin’s Creed Rogue Overhaul, R35. Una escena del juego" width="100%"></p>

<p align="center"><b>Juega como Haytham, sal a la tormenta, llama a tus aliados y abre el mapa de un capitán. Todo en el juego que ya tienes.</b></p>

Un mod gratuito para un jugador de Assassin's Creed Rogue en PC. No modifica `ACC.exe` y cada parte se puede quitar.

<p align="center"><a href="#es-born">Cómo nació</a> &nbsp;·&nbsp; <a href="#es-new">Lo nuevo</a> &nbsp;·&nbsp; <a href="#es-before">Antes y después</a> &nbsp;·&nbsp; <a href="#es-see-it">Míralo</a> &nbsp;·&nbsp; <a href="#es-made">Cómo se hizo</a> &nbsp;·&nbsp; <a href="#es-care">Qué se tuvo en cuenta</a> &nbsp;·&nbsp; <a href="#es-tested">Cómo se probó</a> &nbsp;·&nbsp; <a href="#es-trust">Por qué fiarte</a> &nbsp;·&nbsp; <a href="#es-install">Instalar</a> &nbsp;·&nbsp; <a href="#es-why">¿No te funciona?</a></p>

<p align="center"><a href="INSTALLATION.md">Instalación</a> &nbsp;·&nbsp; <a href="CONTROLS.md">Controles</a> &nbsp;·&nbsp; <a href="COMPATIBILITY.md">Compatibilidad</a> &nbsp;·&nbsp; <a href="TROUBLESHOOTING.md">Solución de problemas</a> &nbsp;·&nbsp; <a href="CHANGELOG.md">Cambios</a> &nbsp;·&nbsp; <a href="BUILD.md">Compilar</a> &nbsp;·&nbsp; <a href="CONTRIBUTING.md">Colaborar</a></p>

<a name="es-r35"></a>

### Nuevo en la R35: estabilidad y comodidad

- **El juego ya no se cierra al arrancar con el HDR automático de Windows.** Con el HDR de Windows encendido, Direct3D podía negarle una imagen al juego. El juego no lo esperaba y se cerraba a los dos segundos. Ahora el mod le da una que puede usar.
- **El menú debug está listo antes.** A 4K, en el PC donde se hace, estuvo listo entre 5,2 y 5,7 s después de abrir el juego; en la R34, unos 6,5 s.
- **El launcher se maneja con el mando**, en ventana o a pantalla completa, con los botones del tuyo dibujados abajo.
- **El launcher nunca repone solo una partida antigua.** Sigue copiándolas antes de jugar; recuperar una es decisión tuya.
- **Un arranque que falla por otra causa ya no deja apagado el menú debug.**

<p align="center"><img src="docs/launcher-controller.gif" alt="El launcher manejado con un mando: portada, opciones y las demás páginas" width="860"></p>

[Todo lo de la R35, qué se probó y qué sigue abierto](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/tag/v2.11.8-r35)

<a name="es-born"></a>

### Cómo nació

Rogue es un gran juego que llevaba años mereciendo algo a su altura. Este proyecto empezó por algo pequeño: sus menús no llenaban una pantalla ancha. Arreglar eso llevó a los mapas, los mapas al HUD y el HUD a un menú que se abre mientras juegas.

La primera versión salió el 22 de diciembre de 2026, y desde entonces le ha dado forma la gente que lo juega. El menú que funciona en cualquier copia, la máscara que de verdad protege del humo, el clima, los enemigos más duros, tus propias teclas y jugar como otros personajes salieron de sus comentarios.

**El objetivo:** que cualquiera disfrute Rogue como se merece, gratis y sin tocar lo que ya lo hace grande. La historia, los personajes y tu progreso siguen siendo tuyos.

<a name="es-new"></a>

### El launcher y mucho más

<p align="center"><img src="docs/launcher.gif" alt="El launcher en movimiento: instalar, ver los mods y encenderlos" width="860"></p>

Un solo archivo, [`RogueOverhaul-Setup.exe`](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases). Instala en una copia limpia, pone al día la 2.11.3 y anteriores conservando tus ajustes, y desde él se juega.

| | |
| --- | --- |
| **Instala y repara** | Encuentra el juego de Steam o de Ubisoft Connect, o eliges tú la carpeta. Cada cambio se puede deshacer |
| **Conserva lo que elegiste** | Desinstala y vuelve a instalar: tus ajustes y tus mods siguen ahí. Antes de jugar repone lo que falte o sea viejo |
| **Mods de otros autores** | Un interruptor para cada uno, con su imagen, su autor, su tipo, dónde se nota y lo que le falta. También reconoce los que instalaste a mano |
| **Cuida tus partidas** | Las copia antes de jugar y marca las que funcionaron. Tú decides si vuelve alguna |
| **Dice qué falla** | Lee los registros y explica el cierre en claro. También hay «Probar sin mod» |
| **Se actualiza** | Avisa de cada versión nueva y comprueba su huella antes de abrirla |
| **12 idiomas** | Los mismos que el juego |

**[Guía de instalación en 12 idiomas](docs/install.md)**

<p align="center"><img src="docs/launcher-card-es.jpg" alt="Launcher" width="1000"></p>

#### Tu propio fondo del menú

<p align="center"><img src="docs/background-es.png" alt="La página Fondo del menú del launcher" width="860"></p>

Sirve cualquier imagen. En el launcher, abre **Imágenes del menú** y suelta la tuya sobre el menú principal o sobre la tarjeta de Historia: se ajusta a la resolución de tu juego sin estirarla, y lo que ves es lo que saldrá. Puedes moverla, acercarla, girarla o dejar que rellene los lados con una copia difuminada. Admite PNG, JPG, WEBP, BMP, TIFF, TGA, GIF y DDS.

Tu archivo no se toca: se guarda una copia en `Documentos\RogueOverhaul\CustomImages`, y si cambias de resolución las dos se rehacen desde ella. **Restaurar original** vuelve a la del mod. El brillo, el movimiento y la nieve van aparte. *Las imágenes que trae el mod se hicieron con IA, bajo la dirección de HaDezOG.*

#### La ropa de otros, tu mismo Shay

<p align="center"><img src="docs/clothes.jpg" alt="Capturas del juego: Shay con la ropa de Haytham, Gist, Monro, Cook, Lee, Johnson, Washington y Le Chasseur" width="1000"></p>

En el menú, **Equipo > Ropa de**: 30 ropas de la gente del juego, con sus sombreros, y Shay conserva su rostro y su pelo. **Personaje** sigue convirtiéndolo del todo. En las escenas de la historia siempre es él, y lo que elegiste vuelve después.

#### Agacharse

<p align="center"><img src="docs/crouch-es.jpg" alt="Agachado en un tejado y silbando: se ven las ondas del silbido" width="1000"></p>

<p align="center"><img src="docs/crouch-es.svg" alt="Agacharse con un botón, los guardias lo ven de más cerca y correr agachado" width="1000"></p>

<p align="center"><img src="docs/one-button-es.gif" alt="Un toque agacha, otro silba si está quieto, y mantener levanta" width="860"></p>

Un toque lo agacha, con la capucha y el pañuelo. Agachado y quieto, un toque silba y mantener lo levanta. Con RT corre agachado. Es Círculo o B de serie, y puedes elegir otro o una tecla. **[Cómo se hizo, paso a paso](docs/agacharse.md)**

<p align="center"><img src="docs/whistle-es.jpg" alt="El silbido en la cubierta de un barco" width="1000"></p>

#### Mods de otros autores, con un interruptor

<p align="center"><img src="docs/mods-es.png" alt="La página de Mods del launcher" width="860"></p>

| Mod | Autor | Cómo llega |
| --- | --- | --- |
| [No slow motion](https://www.nexusmods.com/assassinscreedrogue/mods/365) | ForkNuke | Viene incluido, apagado |
| [AC5Tools](https://www.nexusmods.com/assassinscreedrogue/mods/437) (B) | 45hgv43whgf | Enlace a su página |
| [Community Rewards Items Unlocked](https://www.nexusmods.com/assassinscreedrogue/mods/385) | 0xOFF, hfdhre243wgr, translu | Lo descargas de su página y sueltas el archivo en el launcher |
| [No-Effects - Toggle Fog - Outlines and MORE](https://www.nexusmods.com/assassinscreedrogue/mods/371) | Gametism, Frans Bouma, crosire | Lo descargas de su página y sueltas el archivo en el launcher |
| [Order and Chaos Sir Gunn Sword](https://www.nexusmods.com/assassinscreedrogue/mods/200) | Fruitfool | Lo descargas de su página y sueltas el archivo en el launcher |
| [AC3 NPC Musket And Axe](https://www.nexusmods.com/assassinscreedrogue/mods/484) | Shadowghost7 | Lo descargas de su página y sueltas el archivo en el launcher |

Cada mod es de su autor, y aquí solo se incluyen los que su autor permite compartir con crédito. Los demás se descargan de su página, y el launcher los reconoce, los instala y los quita. Acepta `.zip`, `.rar`, `.7z`, `.asi` y carpetas, también de mods que no estén en la lista. El launcher enseña la imagen principal de cada mod, tal como la puso su autor en Nexus: la descarga de allí y aquí no se incluye ninguna. Sin internet se ven dibujos propios.

<a name="es-before"></a>

### Antes y después

<p align="center"><img src="docs/ba-shay.jpg" alt="Shay y el HUD, antes y con el mod" width="1000"></p>

<p align="center"><img src="docs/ba-map.jpg" alt="El mapa, antes y con el mod" width="1000"></p>

<table><tr><td width="50%" valign="top"><img src="docs/ba-title.jpg" alt="La pantalla de inicio"></td><td width="50%" valign="top"><img src="docs/ba-pause.jpg" alt="El menú de pausa"></td></tr></table>

<p align="center"><img src="docs/ba-menu.jpg" alt="El menú principal" width="1000"></p>

A la izquierda, el juego solo con la parte de pantalla ancha, para que las dos llenen lo mismo. A la derecha, con el mod y los ajustes que trae; la capucha y el pañuelo se activan en el menú debug.

<a name="es-see-it"></a>

### Míralo

#### Últimas capturas

Hechas jugando el 29 de diciembre de 2026.

<table>
<tr><td width="50%"><img src="docs/captures/whistle-deck.jpg" alt="Silbar en la cubierta"></td><td width="50%"><img src="docs/captures/whistle-roof.jpg" alt="Silbar desde un tejado"></td></tr>
<tr><td width="50%"><img src="docs/captures/crouch-pier.jpg" alt="Agachado en el muelle"></td><td width="50%"><img src="docs/captures/skeleton.jpg" alt="Juega como el esqueleto"></td></tr>
<tr><td width="50%"><img src="docs/captures/hat-allies.jpg" alt="Aliados a tu espalda"></td><td width="50%"><img src="docs/captures/allies-dock.jpg" alt="Tus hombres en el puerto"></td></tr>
<tr><td width="50%"><img src="docs/captures/menu-gear.jpg" alt="Trajes, espadas y personajes"></td><td width="50%"><img src="docs/captures/menu-world.jpg" alt="Clima y hora del día"></td></tr>
<tr><td width="50%"><img src="docs/captures/menu-travel.jpg" alt="Viaja al objetivo"></td><td width="50%"><img src="docs/captures/menu-resources.jpg" alt="Dinero y materiales"></td></tr>
<tr><td colspan="2"><img src="docs/captures/menu-settings.jpg" alt="Tus botones y tu idioma"></td></tr>
</table>


#### 35 personajes

<p align="center"><img src="docs/company-es.jpg" alt="Un esqueleto con aliados en un tejado" width="1000"></p>

<p align="center"><img src="docs/characters.gif" alt="Shay con el aspecto de otros personajes, por delante y por detrás" width="820"></p>

Shay toma el aspecto de otras personas de su propio juego, con sus capas, pañuelos y faldones en movimiento. Conserva sus movimientos, sus armas y su historia.

#### El menú debug

<p align="center"><img src="docs/menu.gif" alt="Las páginas del menú debug" width="820"></p>

Se abre mientras juegas, con mando, teclado o ratón, en 12 idiomas.

<details><summary><b>Todas las páginas del menú</b></summary>

| Página | Qué tiene |
| --- | --- |
| **Shay** | Invulnerable, munición y aire sin fin, los enemigos lo ignoran, curar, rellenar, abrigo templario |
| **Equipo** | 24 trajes, 24 espadas, 12 pares de pistolas, espadas rojas y 35 personajes |
| **Capucha** | Automática, a mano, siempre puesta o siempre quitada, con un interruptor para cada motivo |
| **Pañoleta** | Lo mismo, junto con la capucha o por su cuenta. Sigue protegiéndolo del humo y del gas |
| **Morrigan** | No se hunde, invisible, sin viento en contra |
| **Personajes** | Traer aliados o enemigos, su fuerza, y que los enemigos cercanos se unan a ti |
| **Mundo** | Clima, hora del día, velocidad del juego, escenas, terminar la pelea |
| **Viajar** | Al objetivo, a tu marcador, a tu barco o de vuelta |
| **Recursos** | Dinero y materiales, también en el menú de pausa |
| **Estadísticas** | Tiempo, distancia, enemigos, dinero |
| **Ajustes** | Idioma, mapa, botones en pantalla, tu propia tecla y botones del mando |

</details>

#### Trajes, clima y hora del día

<table><tr><td width="34%" valign="top"><img src="docs/outfits.gif" alt="24 trajes"><br>24 trajes, 24 espadas y 12 pares de pistolas, también los del DLC. Cambian al instante y se recuerdan.</td><td valign="top"><img src="docs/weather.gif" alt="Niebla, despejado, nublado y tormenta"><br>El clima sigue el reloj del juego: niebla de madrugada, mañanas despejadas, nubes por la tarde y tormentas al anochecer. También puedes elegirlo tú.</td></tr></table>

<p align="center"><img src="docs/time.gif" alt="Mañana, mediodía, tarde y noche" width="700"></p>

#### Aliados y enemigos

<p align="center"><img src="docs/fight.gif" alt="Aliados peleando junto a Shay" width="820"></p>

Los aliados corren, trepan y pelean a tu ritmo, y vuelven contigo después. Cada enemigo tiene su propia vida, y puedes hacerlos dos o cuatro veces más duros.

#### Mapas y HUD

<p align="center"><img src="docs/maps.gif" alt="Carta náutica, templario oscuro y clásico" width="820"></p>

Tres mapas, o el del juego. Se cambian desde el menú, y el minimapa va con ellos: aro con brújula e iconos a color.

<p align="center"><img src="docs/minimap.jpg" alt="El minimapa del juego y los tres del mod" width="1000"></p>

#### Trajes templarios

<table><tr><td width="38%" valign="top"><img src="docs/turn.gif" alt="El traje negro y rojo por todos lados"></td><td valign="top"><img src="docs/templar-white.jpg" alt="El traje blanco"><br>Blanco y carmesí, o negro y rojo con tu nombre en la espalda. Mientras juegas y en las escenas. Apagados hasta que los enciendas.</td></tr></table>

<details><summary><b>Más imágenes</b></summary>

<table><tr><td width="50%" valign="top"><img src="docs/ultrawide.jpg" alt="21:9 en el Morrigan"><br>21:9 y 32:9 de verdad, también en los menús, y sin límite de FPS</td><td width="50%" valign="top"><img src="docs/weapons.jpg" alt="Katana y pistolas indias"><br>Cualquier arma con cualquier traje</td></tr>
<tr><td width="50%" valign="top"><img src="docs/neckerchief.jpg" alt="El pañuelo"><br>Un pañuelo que lo protege del humo y del gas</td><td width="50%" valign="top"><img src="docs/hood.jpg" alt="La capucha automática"><br>La capucha se pone sola cuando la necesita</td></tr>
<tr><td width="50%" valign="top"><img src="docs/allies-follow.jpg" alt="Aliados en un tejado"><br>Lo siguen por los tejados</td><td width="50%" valign="top"><img src="docs/red-blades.jpg" alt="Espadas rojas"><br>Espadas rojas, solo las suyas</td></tr>
<tr><td width="50%" valign="top"><img src="docs/capes.jpg" alt="Capas"><br>Capas que se mueven con él</td><td width="50%" valign="top"><img src="docs/keys.jpg" alt="Tecla y botones"><br>Tu propia tecla y botones</td></tr></table>

</details>

<a name="es-made"></a>

### Cómo se hizo

El mod es un conjunto de complementos pequeños en C. `dinput8.dll` los carga al abrir el juego y casi todo ocurre en memoria: al cerrarlo solo quedan tus ajustes y los registros. Solo los trajes templarios y los mods de tipo `.forge` escriben en un archivo del juego, y lo deshacen exactamente.

<p align="center"><img src="docs/how-es.svg" alt="Cómo funcionan las partes" width="1000"></p>

#### Un menú para cualquier copia del juego

Las copias de Steam y de Ubisoft Connect tienen las cosas en sitios distintos. En vez de direcciones fijas, el menú lleva una descripción de cada función que necesita y la busca al abrir el juego. Son 125 cosas y 420 descripciones.

#### Vestirse de otra persona

1. El juego construye a la otra persona con sus propios archivos, sin que se vea.
2. Cada pieza pasa al esqueleto de Shay, hueso por hueso. Los abrigos y las capas tienen huesos que él no tiene: esos siguen al más cercano.
3. La capa se copia para que la mueva la propia física de telas del juego.
4. El cambio se hace entre imagen e imagen, nunca mientras se dibuja una, y las piezas que ya no lleva se reutilizan: el juego no sabe contar más de 255.

#### Coser un traje

<table><tr><td width="45%"><img src="docs/making-outfit.gif" alt="Del patrón al traje terminado"></td><td valign="top">Primero se pintó cada tela del abrigo de Shay de un color y con un número, dentro del juego, para saber qué es cada cosa.<br><br>Luego cada una recibió su color, su desgaste, sus ribetes y sus cruces. El diseño es propio, y los pliegues y la luz salen de la tela de tu propio juego. Por eso lo dibuja tu PC la primera vez, en unos dos segundos, y aquí no se comparte ninguna imagen del juego.<br><br>El original sigue en el archivo. Al apagar el traje se vuelve a él, y el archivo queda idéntico.</td></tr></table>

#### Redibujar el HUD

Los marcos azules, las barras y más de 100 iconos se recolorearon uno por uno. Los mapas se repintan mientras el juego los dibuja, así que tu progreso y tus marcas siempre están bien.

#### Un mod dentro de un .forge

<p align="center"><img src="docs/forge-es.svg" alt="Los datos nuevos van al final del archivo y el índice apunta a ellos" width="1000"></p>

El juego guarda sus cosas en archivos `.forge`, y hasta ahora cambiar uno era desempaquetarlo con AnvilToolkit y volverlo a empaquetar. El launcher lee el contenedor, los bloques comprimidos y la lista de archivos de dentro, rehace el bloque que cambia con su propio compresor LZO y lo escribe al final. Después apunta el índice allí.

- Varios mods del mismo archivo conviven, y al apagar uno los otros siguen.
- Si Steam o Ubisoft reponen el archivo original, el launcher se da cuenta y muestra el mod como apagado.
- Un mod hecho para otra versión del juego se rechaza antes de escribir nada.

#### La partida que funciona

<p align="center"><img src="docs/saves-es.svg" alt="Cómo copia las partidas el launcher y recuerda la última buena" width="1000"></p>

Desde la R35 reponerla sola viene apagado: se enciende en Opciones, y si no, eliges tú la copia.

Una sesión puede terminar bien y aun así dejar una partida que no carga. Por eso se marca como buena la que el juego **cargó**, no la que dejó al cerrar. Si una partida que ya funcionaba cierra el juego, no se toca, porque entonces la causa es otra.

#### Correr agachado

La animación del juego va a 1,4 m/s, se le diga la velocidad que se le diga. Así que se le adelanta un poco más por el camino que acaba de andar él solo. Contra una pared no avanza solo, así que no hay nada que sumar, y antes de cada paso se comprueba el suelo para que no salga corriendo de un tejado.

<a name="es-care"></a>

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

<a name="es-tested"></a>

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
| **Antivirus** | Analizado con Windows Defender y consultado en [VirusTotal](ANTIVIRUS.md#español) |

**Probado en** Windows 11 a 2560x1080, con una RTX 5060 Ti y un DualSense. Otras resoluciones y tarjetas no se han probado aquí: si algo se ve mal en la tuya, abre un issue.

**Lo probado en el juego y lo que falta:** la revisión 30 se jugó en ese PC el 29 de diciembre de 2026. Funcionaron agacharse, el silbido de pie y colgado, y escalar paredes lisas. Solo se vieron en pruebas simuladas: la línea que recuerda enfundar, las últimas correcciones de la escalada (por eso va en el paquete Experimental) y el arranque seguro en un PC donde el juego se cerraba.

**No está:** cambiar de barco, posturas de combate y gestos. Aún no hay una forma de hacerlo que funcione.

<details><summary><b>Cómo creció</b></summary>

| Versión | Qué llegó |
| --- | --- |
| **2.11.5** | El silbido del propio juego, que atrae a los guardias cercanos y funciona colgado. El botón de agacharse cede el paso a misiones, timón, cofres y puntos. Espadas rojas que no vuelven a las normales. Un arranque que se protege solo. Tres paquetes: Light, Standard y Experimental |
| **2.11.8** | El arranque con el HDR automático de Windows, un launcher para el mando y un menú debug que está listo antes |
| **2.11.7** | Pistolas que siguen cargando a la velocidad que elegiste hasta que están las dos. La capucha y la pañoleta se ponen juntas en combate, al ser visto, al correr o al agacharse, y cada motivo tiene su interruptor. [Problemas conocidos](docs/problems.md#español) |
| **2.11.6** | El juego ya no se cierra al arrancar con ReShade y el overlay de Ubisoft. Un menú debug donde una pulsación hace una cosa. Dos fondos nuevos para el menú, o el tuyo, desde el launcher. Barras de salud enteras. Las escenas de la historia conservan al Shay original. Ropa de Haytham y de otros 29 con su propio rostro. [Problemas conocidos](docs/problems.md) |
| **2.11.4** | El launcher, mods de otros autores con interruptor, partidas que vuelven solas, agacharse, y el idioma del juego y salir desde el menú |
| **2.11.3** | El menú debug ya no cierra el juego en versiones distintas a la que se usó para hacerlo |
| **2.11.2** | El mapa, el HUD y los menús vuelven a funcionar en un juego limpio |
| **2.11** | 35 personajes, tu propia tecla y botones, partes que se quitan una por una |
| **2.10** | Clima dinámico, fuerza de los enemigos, estadísticas |
| **2.9** | 24 trajes y todas las armas, con imagen. Aliados que trepan |
| **2.8** | Traje negro y rojo con tu nombre, dos mapas nuevos, el pañuelo |
| **2.7** | Aliados y enemigos, hora del día |
| **2.4** | El menú funciona en cualquier copia del juego |
| **2.2** | El menú debug y el traje templario blanco |
| **1.x** | HUD de carta náutica, menús en rojo y negro, pantalla ancha |

</details>

### Ayúdame a probarlo

Esta revisión se corrigió con lo que pasó al jugarla: cierres, misiones que no empezaban, espadas que cambiaban de color, paredes que te soltaban. Se puede hacer lo mismo con tu juego. Si tienes un rato, prueba:

1. **Una partida nueva**, hasta que camines libremente por primera vez.
2. **La partida que ya tienes**, sobre todo si se cerraba con una versión anterior. Guarda antes una copia; el launcher hace una antes de jugar.
3. Agacharte, silbar, abrir un cofre, empezar una misión y tomar el timón.

Si se cierra, abre un [issue](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) con tu Windows, tu tarjeta gráfica, dónde compraste el juego, si la partida era nueva o vieja, y estos archivos de `plugins`: `AC-Rogue-Session.log`, `AC-Rogue-Cheats.log` y `AC.Rogue.PatchFix.log`. Un «a mí me funciona» también ayuda.

### Vienen más proyectos

Rogue Overhaul es el primero de varios. Estoy probando lo mismo con otros juegos y los compartiré aquí cuando funcionen. Si te interesa este tipo de proyectos, no dudes en [apoyarme](docs/support.md#español). Los mods siguen siendo gratis para todos, con apoyo o sin él.

<a name="es-trust"></a>

### Por qué fiarte

- **Todo el código está aquí.** Puedes leer cada línea y compilar los complementos tú mismo. Desde la 2.11.0 casi todos salen idénticos, byte a byte; el de texturas nítidas solo cambia en la fecha. [Cómo comprobar cada archivo](ANTIVIRUS.md#español).
- **No sale del juego.** Los complementos no se conectan a internet. El launcher pregunta a GitHub si hay una versión nueva y a Nexus Mods por la imagen de cada mod, y nada más. Nada arranca con Windows ni recoge nada tuyo.
- **Es gratis.** Sin anuncios, pagos ni cuentas.
- **Te dice qué falló.** Cada complemento escribe un registro en texto normal, y solo en tu PC.
- **Dice lo que no sabe.** Lo que no se ha probado o no se pudo hacer está escrito en esta página.

<a name="es-install"></a>

### Instalar

1. Descarga `RogueOverhaul-Setup.exe` de [Releases](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases).
2. Cierra el juego, ábrelo y pulsa **Instalar**. Si no encuentra tu juego, pulsa **Cambiar** y elige la carpeta donde está `ACC.exe`.
3. Pulsa **Iniciar partida**. **F1**, o **Back + Start** en el mando, abre el menú.

Para Windows 10 (64 bits) y 11. Para Linux y Steam Deck, mira [docs/linux.md](docs/linux.md#español).

**Qué archivo**

| Archivo | Para quién |
| --- | --- |
| **RogueOverhaul-Setup.exe** | El launcher solo. Instala, actualiza, repara y desinstala |
| **Rogue-Overhaul-R35-Universal-Complete.zip** | El launcher, los archivos para copiar a mano y las guías, todo junto |
| **Rogue-Overhaul-R35-Manual.zip** | Sin instalador: extráelo y copia lo que trae junto a `ACC.exe` |
| **Rogue-Overhaul-R35-Update.zip** | Ya tienes la R30 o posterior, puesta a mano. No trae ajustes, así que los tuyos se quedan |

Escalar cualquier cosa y el traje templario siguen en pruebas. Se quedan en el [paquete experimental de la R34](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/tag/v2.11.7-r34) y no forman parte de la R35.

**¿Ya tienes el mod?** El mismo botón lo pone al día, tengas la versión que tengas. Tus ajustes, tu imagen y las partes que tenías apagadas se quedan igual, y los archivos viejos se guardan en `_RogueOverhaul_backup`.

Windows puede decir que no conoce el archivo, porque no está firmado. Compara su SHA-256 con el de la página de la versión antes de seguir.

### Las partes y su código

| Parte | Archivo en `plugins` | Código |
| --- | --- | --- |
| Launcher e instalador | `RogueOverhaul-Setup.exe` | [`launcher/`](launcher) |
| Menú debug | `AC-Rogue-Cheats.asi` | [`plugins/gen/`](plugins/gen) |
| Mapa, HUD y menús | `AC-Rogue-Menu-Background.asi`<br>`AC-Rogue-Menu-Pointer.asi` | [`plugins/fondo/`](plugins/fondo), [`puntero.c`](puntero.c) |
| Trajes templarios | `AC-Rogue-Templar-Outfit.asi` | [`traje/`](traje) |
| Pantalla ancha y FPS | `AC.Rogue.PatchFix.asi` | [PatchFix](https://github.com/playday3008/PatchFix) + [nuestro cambio](menus-panoramicos.patch) |
| Texturas nítidas | `AC-Rogue-Sharp-Textures.asi` | [`nitidez.c`](nitidez.c) |
| Mando que se reconecta | `AC-Rogue-Controller.asi` | [`mando.c`](mando.c) |
| Protección del arranque (HDR) | `AC-Rogue-Compatibility.asi` | [`compat.c`](compat.c) |

Para compilarlo todo y compararlo:

```sh
sudo apt install gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64 libz-mingw-w64-dev
sh plugins/compila.sh     # menú debug, mapa y HUD
sh launcher/compila.sh    # RogueOverhaul-Setup.exe
sh compila.sh /tmp/prueba # puntero y traje templario
```

Todos los ajustes: [docs/ajustes.md](docs/ajustes.md).

<a name="es-why"></a>

### ¿Por qué a algunos no les funcionaba?

**El fallo era del mod, no de tu juego, de tu PC ni de cómo lo instalaste.** Está arreglado en la 2.11.3.

- **No cambiaban el mapa, el HUD ni los menús.** El mod se hizo en un PC con ReShade instalado, y ahí todo funcionaba. Sin ReShade u otra capa parecida, Windows deshacía esos cambios mientras el juego dibujaba. El menú debug y los trajes sí funcionaban, y por eso parecía una mala instalación. La 2.11.2 se probó en un juego limpio, sin nada más instalado.
- **El juego se cerraba al cargar partida.** Hay más de una versión de `ACC.exe`. El menú debug busca cada cosa dentro de la tuya, pero el clima, las armas, los personajes y las espadas rojas del menú se quedaron fuera de esa búsqueda y usaban los sitios de una sola versión. El clima viene encendido, así que en las otras versiones podía cerrar el juego él solo. Arreglado en la 2.11.3. Si el tuyo sigue, [abre un issue](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) con `AC-Rogue-Cheats.log` y `AC.Rogue.PatchFix.log`.
- **El antivirus avisa, o Nexus no deja descargar un archivo.** Algunos antivirus marcan con nombres genéricos los complementos pequeños y sin firmar. Por eso, desde el 26 de diciembre de 2026, Nexus está revisando la All in one y la de texturas nítidas. [Qué hace cada archivo y cómo comprobarlo](ANTIVIRUS.md#español).
- **Tus partidas:** el mod no las borra, y al quitarlo se quedan donde están. El launcher las copia antes de cada sesión.

### Para que te funcione en Windows

1. Cierra el juego y abre `RogueOverhaul-Setup.exe`.
2. Pulsa **Instalar**, o **Reparar** si ya estaba: repone cada archivo que falte o haya cambiado.
3. Usa el `dinput8.dll` de esta descarga. Uno de otra página puede ser para juegos de 32 bits, y entonces no carga nada.
4. No necesitas ReShade. Si ya lo usas, puedes dejarlo.
5. Si desaparece un archivo de `plugins`, puede que lo haya quitado Windows Defender. No apagues el antivirus:
   - [Comprueba el archivo](ANTIVIRUS.md#español) primero. Si no te fías, juega sin esa parte, que las demás funcionan igual.
   - Si te fías, restaura solo ese archivo: Seguridad de Windows > Historial de protección > el archivo > Acciones.
   - Si lo vuelve a quitar, [envíalo a Microsoft](https://www.microsoft.com/wdsi/filesubmission) como detección errónea y cuéntanoslo.
6. Si algo sigue fallando, **Detectar problemas** dice qué es, y **Crear informe** escribe un archivo que puedes mandar. No sale de tu PC hasta que lo envías.

Probado en Windows 11.

### El juego se cierra al cargar

El launcher no cambia tu partida por su cuenta, salvo que lo enciendas en Opciones. Prueba en este orden:

1. **Probar sin mod**, en el launcher. Si así funciona, pulsa **Reparar**.
2. **Verifica los archivos del juego.**
   - Steam: Biblioteca > clic derecho en el juego > Propiedades > Archivos instalados > Verificar integridad. En el launcher: **Cambiar** > **Verificar los archivos del juego**.
   - Ubisoft Connect: el juego > Propiedades > Archivos locales > Verificar archivos.
3. **¿Tienes la partida en la nube?** En el launcher: **Respaldar partidas** > **Usar la partida de la nube**. La de tu PC se aparta, nunca se borra, y Ubisoft Connect baja la otra la próxima vez que juegues.
4. **Elige otra copia** en **Respaldar partidas**: las buenas llevan una marca.

Después de verificar los archivos, abre otra vez el launcher: verás si hay que volver a instalar algo.

### Si algo falla

- **Windows Defender, `Wacatac.B!ml`:** es un falso positivo. [Qué es y cómo comprobar cada archivo](ANTIVIRUS.md#español).
- **Otros mods con archivos `.asi`:** basta un `dinput8.dll` para todos. Usa el de esta descarga.
- **Un menú se ve mal en pantalla ancha:** `WidescreenMenus=false` en `plugins\AC.Rogue.PatchFix.ini`.
- **Otra cosa:** [abre un issue](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) con los archivos `.log` de `plugins`.

### Mejorado por la comunidad

Este mod mejora porque la gente lo prueba, dice qué falla y manda sus registros. En orden alfabético:

- **Agent471965**: pidió una tecla propia para abrir el menú.
- **ARTABANUSS** y **Chr0m8**: su apoyo en los comentarios.
- **BigJubs**: el registro que enseñó por qué se cerraba el juego en otras versiones de `ACC.exe` (2.11.3).
- **brianMoser1989**: los registros de la versión de Ubisoft Connect, la idea de jugar con otros personajes y dar a conocer el mod.
- **CristianZ**: encontró el conflicto con otros mods `.asi` y que el traje no se quitaba bien.
- **DerAlteFuchs**: el primer registro de la versión de Steam, el pelo de Shay que atravesaba la capucha y el aviso del antivirus.
- **Igor4Gunner** y **sam12212**: avisaron de que el juego se cerraba.
- **renisdue**: el registro que enseñó por qué no cambiaba el mapa (2.11.2).
- **Tyugf1999**: la idea de la máscara que protege del humo.

Y todos los que lo descargan, lo recomiendan y comentan en [Nexus Mods](https://www.nexusmods.com/assassinscreedrogue/mods/502).

### Créditos

- [PatchFix](https://github.com/playday3008/PatchFix), PlayDay (MIT): pantalla ancha.
- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), ThirteenAG (MIT): carga los complementos.
- Pirata One (OFL): las letras de tu nombre en el traje.
- [AnvilToolkit](https://www.nexusmods.com/site/mods/455), Kamzik123: la herramienta con la que se hace la mayoría de los mods de este juego. No viene incluida.
- Los autores de cada mod: [la tabla de arriba](#es-new). Sus mods son suyos y no se pueden vender.
- La imagen del recuadro de la historia se hizo con IA, y el código y esta página se escribieron con ayuda de IA. Las imágenes del juego son capturas reales del mod.

---

<p align="center"><sub>MIT. Not affiliated with Ubisoft. Assassin's Creed is a trademark of Ubisoft Entertainment.<br>Sin relación con Ubisoft. Assassin's Creed es una marca de Ubisoft Entertainment.</sub></p>
