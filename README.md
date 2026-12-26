<p align="center"><img src="docs/logo.svg" alt="Rogue Overhaul" width="100%"></p>

<p align="center">
<a href="https://github.com/RFC12/Assassins-Creed-Rogue-Overhaul/releases/latest"><img alt="Release" src="https://img.shields.io/github/v/release/RFC12/Assassins-Creed-Rogue-Overhaul?style=for-the-badge&labelColor=0b1219&color=9c1f22&label=version"></a>
<a href="https://www.nexusmods.com/assassinscreedrogue/mods/502"><img alt="Nexus Mods" src="https://img.shields.io/badge/Nexus-Mods-c9a35c?style=for-the-badge&labelColor=0b1219"></a>
<a href="LICENSE"><img alt="MIT" src="https://img.shields.io/badge/license-MIT-3d5a73?style=for-the-badge&labelColor=0b1219"></a>
</p>

<h3 align="center"><a href="#english">English</a> &nbsp;|&nbsp; <a href="#español">Español</a></h3>

## English

<p align="center"><b>Play as Haytham, walk out into the storm, call your allies and open the map of a sea captain. All in the game you already have.</b></p>

A free single-player mod for Assassin's Creed Rogue on PC. It does not change `ACC.exe`, it does not include files of the game, and every part can be taken off again.

### Play as 35 characters

<p align="center"><img src="docs/characters.gif" width="820" alt="Shay with the looks of other characters, front and back"></p>

Shay takes the looks of other people of his own game, with their capes, scarves and coat tails moving. He keeps his moves, his weapons and his story.

### Outfits, weapons and weather

<table><tr><td width="34%"><img src="docs/outfits.gif" alt="24 outfits"></td><td><img src="docs/weather.gif" alt="Fog, clear, overcast and storm"></td></tr>
<tr><td>24 outfits, 24 swords and 12 pairs of pistols, the ones of the DLC too. They change at once and are remembered.</td><td>The weather follows the clock of the game: fog before dawn, clear mornings, clouds in the afternoon and storms at dusk. You can also pick it yourself.</td></tr></table>

### Everything else

<table>
<tr><td width="50%"><img src="docs/allies.jpg" alt="Allies fighting"><br>Up to six allies who run, climb and fight at your pace, and up to eight enemies.</td><td width="50%"><img src="docs/maps.jpg" alt="The two new maps"><br>Two new maps with their minimap: sea chart and dark Templar.</td></tr>
<tr><td><img src="docs/templar-black.jpg" alt="Black and red Templar outfit"><br>Templar outfits, white or black and red, with your own name on the back.</td><td><img src="docs/ultrawide.jpg" alt="21:9"><br>Real 21:9 and 32:9, menus too, with no FPS cap.</td></tr>
<tr><td><img src="docs/menu.jpg" alt="The debug menu"><br>A debug menu in 12 languages, for controller, keyboard and mouse.</td><td><img src="docs/neckerchief.jpg" alt="The neckerchief"><br>An automatic hood, and a neckerchief that protects him from smoke and gas.</td></tr>
</table>

### Install

1. Download the **All in one** from [Releases](https://github.com/RFC12/Assassins-Creed-Rogue-Overhaul/releases/latest) and extract the whole zip.
2. Close the game and open `INSTALL.bat`.
3. Play. **F1**, or **Back + Start** on the controller, opens the menu. You can choose your own key or buttons.

| Option of `INSTALL.bat` | |
| --- | --- |
| **1** | Installs or updates. It finds the game in Steam and Ubisoft Connect |
| **2** | Checks that everything works, after playing once |
| **3** | Removes one part, or everything |

By hand: copy `dinput8.dll` and the `plugins` folder next to `ACC.exe`.

### The parts

Take all of them or only the ones you want. Each one is a file of `plugins`.

| Part | File | Source |
| --- | --- | --- |
| Debug menu | `AC-Rogue-Cheats.asi` | [`trucos/`](trucos) |
| Map, HUD and menus | `AC-Rogue-Menu-Background.asi`<br>`AC-Rogue-Menu-Pointer.asi` | [`fondo/`](fondo), [`puntero.c`](puntero.c) |
| Templar outfits (off until you turn them on) | `AC-Rogue-Templar-Outfit.asi` | [`traje/`](traje) |
| Red blades | `AC-Rogue-Red-Blades.asi` | [`hojas/`](hojas) |
| Ultrawide and FPS | `AC.Rogue.PatchFix.asi` | [PatchFix](https://github.com/playday3008/PatchFix) + [`our change`](menus-panoramicos.patch) |
| Sharp textures | `AC-Rogue-Sharp-Textures.asi` | [`nitidez.c`](nitidez.c) |
| Controller that reconnects | `AC-Rogue-Controller.asi` | [`mando.c`](mando.c) |

All the settings are in [docs/settings.md](docs/settings.md).

### If something fails

- **Windows Defender says `Wacatac.B!ml`:** it is a false positive. [What it is and how to check every file](ANTIVIRUS.md).
- **You have other mods with `.asi` files:** they work together, and one `dinput8.dll` is enough for all of them. Use the one of this download.
- **A menu looks wrong in ultrawide:** set `WidescreenMenus=false` in `plugins\AC.Rogue.PatchFix.ini`.
- **Anything else:** [open an issue](https://github.com/RFC12/Assassins-Creed-Rogue-Overhaul/issues) with the `.log` files of the `plugins` folder.

### Build it yourself

```sh
sudo apt install gcc-mingw-w64-x86-64 libz-mingw-w64-dev
sh compila.sh /tmp/check
```

Since 2.11.0 the small plugins come out identical to the published files, byte by byte. The debug menu has its own script, [`trucos/haz.sh`](trucos/haz.sh).

### Credits

- [PatchFix](https://github.com/playday3008/PatchFix), PlayDay (MIT): ultrawide.
- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), ThirteenAG (MIT): loads the plugins.
- The picture of the story tile was made with AI, and the code was written with the help of AI.

---

## Español

<p align="center"><b>Juega como Haytham, sal a la tormenta, llama a tus aliados y abre el mapa de un capitán. Todo en el juego que ya tienes.</b></p>

Un mod gratuito para un jugador de Assassin's Creed Rogue en PC. No modifica `ACC.exe`, no incluye archivos del juego y cada parte se puede quitar.

### Juega como 35 personajes

<p align="center"><img src="docs/characters.gif" width="820" alt="Shay con el aspecto de otros personajes, por delante y por detrás"></p>

Shay toma el aspecto de otras personas de su propio juego, con sus capas, pañuelos y faldones en movimiento. Conserva sus movimientos, sus armas y su historia.

### Trajes, armas y clima

<table><tr><td width="34%"><img src="docs/outfits.gif" alt="24 trajes"></td><td><img src="docs/weather.gif" alt="Niebla, despejado, nublado y tormenta"></td></tr>
<tr><td>24 trajes, 24 espadas y 12 pares de pistolas, también los del DLC. Cambian al instante y se recuerdan.</td><td>El clima sigue el reloj del juego: niebla de madrugada, mañanas despejadas, nubes por la tarde y tormentas al anochecer. También puedes elegirlo tú.</td></tr></table>

### Y además

<table>
<tr><td width="50%"><img src="docs/allies.jpg" alt="Aliados peleando"><br>Hasta seis aliados que corren, trepan y pelean a tu ritmo, y hasta ocho enemigos.</td><td width="50%"><img src="docs/maps.jpg" alt="Los dos mapas nuevos"><br>Dos mapas nuevos con su minimapa: carta náutica y templario oscuro.</td></tr>
<tr><td><img src="docs/templar-black.jpg" alt="Traje templario negro y rojo"><br>Trajes templarios, blanco o negro y rojo, con tu nombre en la espalda.</td><td><img src="docs/ultrawide.jpg" alt="21:9"><br>21:9 y 32:9 de verdad, también en los menús, y sin límite de FPS.</td></tr>
<tr><td><img src="docs/menu.jpg" alt="El menú debug"><br>Un menú debug en 12 idiomas, con mando, teclado y ratón.</td><td><img src="docs/neckerchief.jpg" alt="El pañuelo"><br>Capucha automática y un pañuelo que lo protege del humo y del gas.</td></tr>
</table>

### Instalar

1. Descarga el **All in one** de [Releases](https://github.com/RFC12/Assassins-Creed-Rogue-Overhaul/releases/latest) y extrae todo el zip.
2. Cierra el juego y abre `INSTALL.bat`.
3. Juega. **F1**, o **Back + Start** en el mando, abre el menú. Puedes elegir tu propia tecla o botones.

| Opción de `INSTALL.bat` | |
| --- | --- |
| **1** | Instala o actualiza. Encuentra el juego en Steam y Ubisoft Connect |
| **2** | Comprueba que todo funciona, después de jugar una vez |
| **3** | Quita una parte, o todo |

A mano: copia `dinput8.dll` y la carpeta `plugins` junto a `ACC.exe`.

### Las partes

Ponlas todas o solo las que quieras. Cada una es un archivo de `plugins`.

| Parte | Archivo | Código |
| --- | --- | --- |
| Menú debug | `AC-Rogue-Cheats.asi` | [`trucos/`](trucos) |
| Mapa, HUD y menús | `AC-Rogue-Menu-Background.asi`<br>`AC-Rogue-Menu-Pointer.asi` | [`fondo/`](fondo), [`puntero.c`](puntero.c) |
| Trajes templarios (apagados hasta que los enciendas) | `AC-Rogue-Templar-Outfit.asi` | [`traje/`](traje) |
| Espadas rojas | `AC-Rogue-Red-Blades.asi` | [`hojas/`](hojas) |
| Pantalla ancha y FPS | `AC.Rogue.PatchFix.asi` | [PatchFix](https://github.com/playday3008/PatchFix) + [`nuestro cambio`](menus-panoramicos.patch) |
| Texturas nítidas | `AC-Rogue-Sharp-Textures.asi` | [`nitidez.c`](nitidez.c) |
| Mando que se reconecta | `AC-Rogue-Controller.asi` | [`mando.c`](mando.c) |

Todos los ajustes están en [docs/ajustes.md](docs/ajustes.md).

### Si algo falla

- **Windows Defender dice `Wacatac.B!ml`:** es un falso positivo. [Qué es y cómo comprobar cada archivo](ANTIVIRUS.md#español).
- **Tienes otros mods con archivos `.asi`:** funcionan juntos y basta un `dinput8.dll` para todos. Usa el de esta descarga.
- **Un menú se ve mal en pantalla ancha:** pon `WidescreenMenus=false` en `plugins\AC.Rogue.PatchFix.ini`.
- **Otra cosa:** [abre un issue](https://github.com/RFC12/Assassins-Creed-Rogue-Overhaul/issues) con los archivos `.log` de la carpeta `plugins`.

### Compílalo tú

```sh
sudo apt install gcc-mingw-w64-x86-64 libz-mingw-w64-dev
sh compila.sh /tmp/prueba
```

Desde la 2.11.0, los complementos pequeños salen idénticos a los publicados, byte a byte. El menú debug tiene su propio script, [`trucos/haz.sh`](trucos/haz.sh).

### Créditos

- [PatchFix](https://github.com/playday3008/PatchFix), PlayDay (MIT): pantalla ancha.
- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), ThirteenAG (MIT): carga los complementos.
- La imagen del recuadro de la historia se hizo con IA, y el código se escribió con ayuda de IA.

---

<p align="center"><sub>MIT. Not affiliated with Ubisoft. Assassin's Creed is a trademark of Ubisoft Entertainment.<br>Sin relación con Ubisoft. Assassin's Creed es una marca de Ubisoft Entertainment.</sub></p>
