# Assassin's Creed Rogue Overhaul

![Rogue Overhaul](docs/cover.jpg)

A free single-player mod for Assassin's Creed Rogue on PC. [Nexus Mods](https://www.nexusmods.com/assassinscreedrogue/mods/502) · [Downloads](https://github.com/RFC12/Assassins-Creed-Rogue-Overhaul/releases/latest) · [Español](README.es.md)

It does not change `ACC.exe` and does not include files of the game. Everything can be taken off again, all at once or part by part.

| Part | File in `plugins` | What it does |
| --- | --- | --- |
| Debug menu | `AC-Rogue-Cheats.asi` | 35 characters to play as, 24 outfits, 24 swords and 12 pairs of pistols, allies and enemies, dynamic weather, time of day, travel, automatic hood and cheats. In 12 languages |
| Map, HUD and menus | `AC-Rogue-Menu-Background.asi`, `AC-Rogue-Menu-Pointer.asi` | Sea chart or dark Templar map, coloured icons, red and black menus, button prompts for Xbox, DualSense, PlayStation or Nintendo, and a pointer that picks what you point at |
| Templar outfits | `AC-Rogue-Templar-Outfit.asi` | White, or black and red with your own name. Off until you turn them on |
| Red blades | `AC-Rogue-Red-Blades.asi` | Red swords and daggers |
| Ultrawide and FPS | `AC.Rogue.PatchFix.asi` | 21:9 and 32:9, menus too, and no FPS cap |
| Sharp textures | `AC-Rogue-Sharp-Textures.asi` | 16x filtering |
| Controller | `AC-Rogue-Controller.asi` | The game finds the controller again after turning it off and on |

![Play as somebody else](docs/characters.jpg)

## Install

1. Download a zip from [Releases](https://github.com/RFC12/Assassins-Creed-Rogue-Overhaul/releases/latest) and extract all of it. If you aren't sure which one, take the All in one.
2. Close the game and open `INSTALL.bat`. **1** installs or updates, **2** checks it after playing once, **3** removes one part or everything.
3. Play. **F1**, or **Back + Start** on the controller, opens the debug menu. You can choose your own key or buttons in Settings.

It finds the game in Steam and Ubisoft Connect. The installer is plain text: [`instalador/install.ps1`](instalador/install.ps1).

By hand: copy `dinput8.dll` and the `plugins` folder next to `ACC.exe`.

## If something fails

- **Another mod with `.asi` files:** they work together, and one `dinput8.dll` is enough for all of them. Use the one of this download (Ultimate ASI Loader 10, 64-bit).
- **A menu looks wrong in ultrawide:** set `WidescreenMenus=false` in `plugins\AC.Rogue.PatchFix.ini`.
- **Windows Defender says `Wacatac.B!ml`:** [what it is and how to check every file](ANTIVIRUS.md).
- **Anything else:** [open an issue](https://github.com/RFC12/Assassins-Creed-Rogue-Overhaul/issues) with the `.log` files of the `plugins` folder.

## Source

| Folder | What it builds |
| --- | --- |
| [`trucos/`](trucos) | The debug menu |
| [`fondo/`](fondo) | Map, HUD and menus |
| [`puntero.c`](puntero.c) | Menu pointer |
| [`traje/`](traje) | Templar outfits |
| [`hojas/`](hojas) | Red blades |
| [`nitidez.c`](nitidez.c), [`mando.c`](mando.c) | Sharp textures and controller |
| [`menus-panoramicos.patch`](menus-panoramicos.patch) | The change made to PatchFix for the menus |

[`compila.sh`](compila.sh) builds the small plugins, and since 2.11.0 the result is identical to the published files.

Until 2.11.1 this lived in [RFC12/Latinizalo](https://github.com/RFC12/Latinizalo), where the older releases still are. That is why the 2.11.1 files name that repository in their properties.

## Credits

- Ultrawide: [PatchFix](https://github.com/playday3008/PatchFix) by PlayDay (MIT), with a small change for the menus.
- Plugin loader: [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader) by ThirteenAG (MIT).
- The picture of the story tile was made with AI, and the code was written with the help of AI.

[MIT](LICENSE). Not affiliated with Ubisoft. Assassin's Creed is a trademark of Ubisoft Entertainment.
