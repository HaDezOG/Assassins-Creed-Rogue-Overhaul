[Rogue Overhaul](../README.md) | [Español](como-se-hizo.md)

# How it was made

### How it was born

Rogue is a great game that has deserved something at its level for years. This project began with something small: its menus did not fill an ultrawide screen. Fixing that led to the maps, the maps to the HUD, and the HUD to a menu that opens while you play.

The first version came out on 22 December 2026, and since then the people who play it have shaped it. The menu that works on any copy of the game, the mask that really protects from smoke, the weather, the tougher enemies, your own keys and playing as other characters all come from their comments.

**The goal:** give everyone the best experience of Rogue, free, without touching what already makes it great. The story, the characters and the progress stay yours.

### How it was made

The mod is a set of small plugins in C. `dinput8.dll` loads them when the game starts, and almost everything happens in memory: when you close the game, only your settings and the logs are left. Only the Templar outfits and the mods of `.forge` type write in a game file, and they undo it exactly.

<p align="center"><img src="how-en.svg" alt="How the parts work" width="1000"></p>

#### A menu for every copy of the game

Steam and Ubisoft Connect copies have things in different places. Instead of fixed addresses, the menu carries a description of each function it needs and looks for it when the game starts. There are 125 things and 420 descriptions of them.

#### Dressing as somebody else

1. The game builds the other person from its own files, out of sight.
2. Each piece goes to Shay's skeleton, bone by bone. Coats and capes have bones he doesn't have: those follow his nearest one.
3. The cape is copied so that the cloth of the game moves it.
4. The change is made between two pictures, never while one is being drawn, and the pieces he no longer wears are used again: the game cannot count more than 255.

#### Sewing an outfit

<table><tr><td width="45%"><img src="making-outfit.gif" alt="From the pattern to the finished outfit"></td><td valign="top">First, every cloth of Shay's coat was painted in one colour and numbered, inside the game, to know what is what.<br><br>Then each one got its colour, its wear, its trims and its crosses. The design is ours, and the folds and the light come from the cloth of your own game. That is why your PC draws it the first time, in about two seconds, and no picture of the game is shared here.<br><br>The original stays in the file. Turning the outfit off points back to it, and the file ends up identical.</td></tr></table>

#### Redrawing the HUD

The blue frames, the bars and more than 100 icons were recoloured one by one. The maps are repainted while the game draws them, so your progress and your markers are always right.

#### A mod inside a .forge

<p align="center"><img src="forge-en.svg" alt="The new data goes at the end of the file and the index points to it" width="1000"></p>

The game keeps its things in `.forge` files, and until now changing one meant unpacking it with AnvilToolkit and packing it again. The launcher reads the container, the compressed blocks and the list of files inside, builds the changed block again with its own LZO compressor, and writes it at the end. Then it points the index there.

- Several mods in the same file work together, and switching one off leaves the others on.
- If Steam or Ubisoft puts the original file back, the launcher sees it and shows the mod as off.
- A mod made for another version of the game is refused before anything is written.

#### The save that works

<p align="center"><img src="saves-en.svg" alt="How the launcher copies saves and remembers the last good one" width="1000"></p>

Since R35, bringing it back without asking is off as it comes: switch it on in Options, or choose the copy yourself.

A session can end well and still leave a save that will not load. That is why the one marked as good is the one the game **loaded**, not the one it left on closing. If a save that did work closes the game, it is left alone, because then the cause is another.

#### Running crouched

The animation of the game goes at 1.4 m/s whatever speed it is told. So he is moved a little further along the way he has just walked by himself. Against a wall he does not move by himself, so there is nothing to add, and the ground is checked before each step so that he does not run off a roof.

### What was taken into account

| | |
| --- | --- |
| **Your game** | `ACC.exe` is never changed. The only pieces of the game included are the three settings files, 10 KB, of ForkNuke's No slow motion |
| **The story** | Outfits wear the face Shay has at that stage, young or adult. Mission disguises are left alone |
| **Going back** | Every part comes off by itself, and the game ends up as it was |
| **Faults** | An option that fails three times turns itself off, and a log says why |
| **Your hands** | Everything works with controller, keyboard and mouse, with the buttons you have on screen |
| **Other mods** | It shares the loader with any mod that uses `.asi` files |
| **Trust** | The source is public, and the small plugins come out identical when you build them |
| **Your weather** | If a mission brings its own weather, that one stays |

### How it was tested

| | |
| --- | --- |
| **Characters** | All 35 photographed front and back. 370 changes in random order, in two sessions, without a crash |
| **Clean game** | Tested with the downloads as they are, with nothing else in the game folder, and again with ReShade |
| **Loading** | Loaded and reloaded with four different settings, with and without a character |
| **Templar outfit** | Put on and taken off: the game file ends up identical, byte by byte |
| **Removing parts** | Each part taken off on its own, with the rest left in place |
| **Mods in .forge files** | On a real `DataPC.forge`: on, off, three at once and a power cut halfway. Always identical afterwards, byte by byte |
| **Saves** | 13 simulated cases, with broken saves, two accounts and an unknown store |
| **Crouching** | 200 taps of 40 to 270 ms without missing one, with a controller that reaches the game two ways at once |
| **Antivirus** | Scanned with Windows Defender and looked up on [VirusTotal](../ANTIVIRUS.md) |

**Tested on** Windows 11 at 2560x1080 and 3840x2160 (HDR on), with an RTX 5060 Ti and a DualSense. Other resolutions and cards have not been tried here: if something looks wrong on yours, open an issue.

**Tried in the game, and not yet:** revision 30 was played on the PC above on 29 December 2026. Crouching, the whistle standing and hanging, and climbing bare walls worked. Seen only in simulated tests: the line that reminds you to put the weapon away, the last corrections to climbing (that is why it is in the Experimental package) and the safe start on a PC where the game closed.

**Not in:** changing ships, combat stances and emotes. There is no way found yet to do them that works.

### Why trust it

- **All the code is here.** You can read every line, and build the plugins yourself. Since 2.11.0 most come out identical, byte by byte. [How to check each file](../ANTIVIRUS.md).
- **It stays inside the game.** The plugins do not connect to the internet. The launcher asks GitHub whether there is a new version and Nexus Mods for the picture of each mod, and nothing else. Nothing starts with Windows or collects anything about you.
- **It is free.** No ads, no payments, no accounts.
- **It tells you what went wrong.** Each plugin writes a log in plain text, and only on your PC.
- **It says what it does not know.** What has not been tested or could not be done is written on this page.

### The parts and their source

| Part | File in `plugins` | Source |
| --- | --- | --- |
| Launcher and installer | `RogueOverhaul-Setup.exe` | [`launcher/`](../launcher) |
| Debug menu | `AC-Rogue-Cheats.asi` | [`plugins/gen/`](../plugins/gen) |
| Map, HUD and menus | `AC-Rogue-Menu-Background.asi` | [`plugins/fondo/`](../plugins/fondo) |
| Menu pointer, withdrawn for now | `AC-Rogue-Menu-Pointer.asi` | [`puntero.c`](../puntero.c) |
| Templar outfits | `AC-Rogue-Templar-Outfit.asi` | [`traje/`](../traje) |
| Ultrawide and FPS | `AC.Rogue.PatchFix.asi` | [PatchFix](https://github.com/playday3008/PatchFix) + [our change](../menus-panoramicos.patch) |
| Sharp textures, withdrawn for now | `AC-Rogue-Sharp-Textures.asi` | [`nitidez.c`](../nitidez.c) |
| Controllers: DualSense and DualShock 4 read directly, and reconnecting | `AC-Rogue-Controller.asi` | [`mando.cpp`](../mando.cpp), [`mando/`](../mando) |
| Protection of the start (HDR) | `AC-Rogue-Compatibility.asi` | [`compat.c`](../compat.c) |

To build everything and compare it:

```sh
sudo apt install gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64 libz-mingw-w64-dev
sh plugins/compila.sh    # debug menu, map and HUD
sh launcher/compila.sh   # RogueOverhaul-Setup.exe
sh compila.sh /tmp/check # pointer and Templar outfit
```

All the settings: [docs/settings.md](settings.md).

### Why didn't it work for some people?

**The fault was in the mod, not in your game, your PC or the way you installed it.** It is fixed in 2.11.3.

- **The map, the HUD and the menus did not change.** The mod was made on a PC with ReShade installed, and there everything worked. Without ReShade or a similar overlay, Windows undid those changes while the game was drawing. The debug menu and the outfits did work, so it looked like a bad install. 2.11.2 was tested on a clean game, with nothing else installed.
- **The game closed when a game loaded.** There is more than one version of `ACC.exe`. The debug menu looks for each thing inside yours, but the weather, the weapons, the characters and the red blades of the menu were left out of that search and used the places of a single version. The weather starts on, so in the other versions it could close the game by itself. Fixed in 2.11.3. If yours still closes, [open an issue](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) with `AC-Rogue-Cheats.log` and `AC.Rogue.PatchFix.log`.
- **The antivirus warns, or Nexus doesn't let you download a file.** Some antivirus flag small unsigned plugins with generic names. Sharp Textures, since R36, and the menu pointer, since R37, are withdrawn while they are reviewed. [What each file does and how to check it](../ANTIVIRUS.md).
- **Your saves:** the mod does not delete them, and removing it leaves them where they are. The launcher copies them before each game.
