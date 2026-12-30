<p align="center"><img src="docs/logo.svg" alt="Rogue Overhaul" width="100%"></p>

<p align="center"><img src="docs/hero.jpg" alt="Rogue Overhaul 2.11.7 R34, release candidate. Promotional art made with AI, not an in-game capture" width="100%"></p>

<p align="center">
<a href="https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/latest"><img alt="Release" src="https://img.shields.io/github/v/release/HaDezOG/Assassins-Creed-Rogue-Overhaul?style=for-the-badge&labelColor=0b1219&color=9c1f22&label=version"></a>
<a href="https://www.nexusmods.com/assassinscreedrogue/mods/502"><img alt="Nexus Mods" src="https://img.shields.io/badge/Nexus-Mods-c9a35c?style=for-the-badge&labelColor=0b1219"></a>
<a href="LICENSE"><img alt="MIT" src="https://img.shields.io/badge/license-MIT-3d5a73?style=for-the-badge&labelColor=0b1219"></a>
</p>

<h3 align="center"><a href="#english">English</a> &nbsp;|&nbsp; <a href="#español">Español</a></h3>

## English

<p align="center"><b>Play as Haytham, walk out into the storm, call your allies and open the map of a sea captain. All in the game you already have.</b></p>

A free single-player mod for Assassin's Creed Rogue on PC. It does not change `ACC.exe`, and every part can be taken off again.

<p align="center"><a href="#en-born">How it was born</a> &nbsp;·&nbsp; <a href="#en-new">What's new</a> &nbsp;·&nbsp; <a href="#en-before">Before and after</a> &nbsp;·&nbsp; <a href="#en-see-it">See it</a> &nbsp;·&nbsp; <a href="#en-made">How it was made</a> &nbsp;·&nbsp; <a href="#en-care">What was taken into account</a> &nbsp;·&nbsp; <a href="#en-tested">How it was tested</a> &nbsp;·&nbsp; <a href="#en-trust">Why trust it</a> &nbsp;·&nbsp; <a href="#en-install">Install</a> &nbsp;·&nbsp; <a href="#en-why">Not working?</a></p>

<a name="en-born"></a>

### How it was born

Rogue is a great game that has deserved something at its level for years. This project began with something small: its menus did not fill an ultrawide screen. Fixing that led to the maps, the maps to the HUD, and the HUD to a menu that opens while you play.

The first version came out on 22 December 2026, and since then the people who play it have shaped it. The menu that works on any copy of the game, the mask that really protects from smoke, the weather, the tougher enemies, your own keys and playing as other characters all come from their comments.

**The goal:** give everyone the best experience of Rogue, free, without touching what already makes it great. The story, the characters and the progress stay yours.

<a name="en-new"></a>

### What's new: a launcher, and much more

<p align="center"><img src="docs/launcher.gif" alt="The launcher moving: install, see the mods and switch them on" width="860"></p>

One file, [`RogueOverhaul-Setup.exe`](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases). It installs on a clean copy, updates 2.11.3 and older keeping your settings, and you play from it.

| | |
| --- | --- |
| **Installs and repairs** | Finds the game of Steam or Ubisoft Connect, or you choose the folder. Every change can be undone |
| **Keeps what you chose** | Uninstall and install again, and your settings and mods are back. Before you play, it puts back any part that is missing or old |
| **Mods by other authors** | A switch for each one, with its picture, its author, its type, where you will notice it and what it still needs. It also recognises the ones you installed by hand |
| **Looks after your saves** | Copies them before you play and brings back the last one that worked |
| **Says what fails** | Reads the logs and explains a crash in plain words. There is also a "Test without the mod" |
| **Updates itself** | Tells you about each new version and checks its fingerprint before opening it |
| **12 languages** | The same as the game |

**[Install guide in 12 languages](docs/install.md)**

<p align="center"><img src="docs/launcher-card-en.jpg" alt="Launcher" width="1000"></p>

#### Your own menu background

<p align="center"><img src="docs/background-en.png" alt="The Menu background page of the launcher" width="860"></p>

Two new ones come with 2.11.6: a Templar frigate by an iceberg, and an expedition at dawn for the Story tile. In the launcher, **Menu background** lets you choose them, go back to the one of the game, or add your own PNG, JPG or BMP (you can also drop it on the window). See it first, and set the fit, the brightness, the movement and the snow. It is never stretched, and updating or repairing keeps yours. By hand, it is in `plugins/AC-Rogue-Menu-Background.ini`. *Both pictures were made with AI for this mod, under the direction of HaDezOG.*

#### Somebody else's clothes, your own Shay

<p align="center"><img src="docs/clothes.jpg" alt="In-game captures: Shay in the clothes of Haytham, Gist, Monro, Cook, Lee, Johnson, Washington and Le Chasseur" width="1000"></p>

In the menu, **Gear > Clothes of**: 30 outfits from the people of the game, hats included, and Shay keeps his face and his hair. **Character** still turns him into them completely. In the scenes of the story he is always himself, and what you chose comes back afterwards.

#### Crouching

<p align="center"><img src="docs/crouch-en.jpg" alt="Crouched on a roof, whistling: the waves of the whistle are on the screen" width="1000"></p>

<p align="center"><img src="docs/crouch-en.svg" alt="Crouch with one button, guards see him from nearer, and run crouched" width="1000"></p>

<p align="center"><img src="docs/one-button-en.gif" alt="A tap crouches, a tap whistles when he is still, and holding stands up" width="860"></p>

A tap crouches him, with the hood and the neckerchief. Crouched and still, a tap whistles and holding stands him up. With RT he runs crouched. It is Circle or B at first, and you can choose another one or a key. **[How it was done, step by step](docs/crouching.md)**

<p align="center"><img src="docs/whistle-en.jpg" alt="The whistle on the deck of a ship" width="1000"></p>

#### Mods by other authors, with a switch

<p align="center"><img src="docs/mods-en.png" alt="The Mods page of the launcher" width="860"></p>

| Mod | Author | How it gets there |
| --- | --- | --- |
| [No slow motion](https://www.nexusmods.com/assassinscreedrogue/mods/365) | ForkNuke | Included, off |
| [AC5Tools](https://www.nexusmods.com/assassinscreedrogue/mods/437) (B) | 45hgv43whgf | Included, off |
| [Community Rewards Items Unlocked](https://www.nexusmods.com/assassinscreedrogue/mods/385) | 0xOFF, hfdhre243wgr, translu | You download it from its page and drop the file on the launcher |
| [No-Effects - Toggle Fog - Outlines and MORE](https://www.nexusmods.com/assassinscreedrogue/mods/371) | Gametism, Frans Bouma, crosire | You download it from its page and drop the file on the launcher |
| [Order and Chaos Sir Gunn Sword](https://www.nexusmods.com/assassinscreedrogue/mods/200) | Fruitfool | You download it from its page and drop the file on the launcher |
| [AC3 NPC Musket And Axe](https://www.nexusmods.com/assassinscreedrogue/mods/484) | Shadowghost7 | You download it from its page and drop the file on the launcher |

Each mod belongs to its author, and only the ones whose author allows sharing with credit are included. The others are downloaded from their page, and the launcher recognises them, installs them and takes them off. It accepts `.zip`, `.rar`, `.7z`, `.asi` and folders, also of mods that are not in the list. The launcher shows the main picture of each mod as its author put it on Nexus: it downloads it from there, and nothing of it is included here. Without internet you see drawings of ours.

<a name="en-before"></a>

### Before and after

<p align="center"><img src="docs/ba-shay.jpg" alt="Shay and the HUD, before and with the mod" width="1000"></p>

<p align="center"><img src="docs/ba-map.jpg" alt="The map, before and with the mod" width="1000"></p>

<table><tr><td width="50%" valign="top"><img src="docs/ba-title.jpg" alt="The title screen"></td><td width="50%" valign="top"><img src="docs/ba-pause.jpg" alt="The pause menu"></td></tr></table>

<p align="center"><img src="docs/ba-menu.jpg" alt="The main menu" width="1000"></p>

Left, the game with only the ultrawide part, so that both fill the same screen. Right, with the mod and the settings it brings; the hood and the neckerchief are switched on in the debug menu.

<a name="en-see-it"></a>

### See it

#### Latest screenshots

Taken while playing on 29 December 2026.

<table>
<tr><td width="50%"><img src="docs/captures/whistle-deck.jpg" alt="Whistle on the deck"></td><td width="50%"><img src="docs/captures/whistle-roof.jpg" alt="Whistle from a roof"></td></tr>
<tr><td width="50%"><img src="docs/captures/crouch-pier.jpg" alt="Crouched on the pier"></td><td width="50%"><img src="docs/captures/skeleton.jpg" alt="Play as the skeleton"></td></tr>
<tr><td width="50%"><img src="docs/captures/hat-allies.jpg" alt="Allies at your back"></td><td width="50%"><img src="docs/captures/allies-dock.jpg" alt="Your men at the dock"></td></tr>
<tr><td width="50%"><img src="docs/captures/menu-gear.jpg" alt="Outfits, blades and characters"></td><td width="50%"><img src="docs/captures/menu-world.jpg" alt="Weather and time of day"></td></tr>
<tr><td width="50%"><img src="docs/captures/menu-travel.jpg" alt="Travel to the objective"></td><td width="50%"><img src="docs/captures/menu-resources.jpg" alt="Money and materials"></td></tr>
<tr><td colspan="2"><img src="docs/captures/menu-settings.jpg" alt="Your buttons, your language"></td></tr>
</table>


#### 35 characters

<p align="center"><img src="docs/company-en.jpg" alt="A skeleton with allies on a roof" width="1000"></p>

<p align="center"><img src="docs/characters.gif" alt="Shay with the looks of other characters, front and back" width="820"></p>

Shay takes the looks of other people of his own game, with their capes, scarves and coat tails moving. He keeps his moves, his weapons and his story.

#### The debug menu

<p align="center"><img src="docs/menu.gif" alt="The pages of the debug menu" width="820"></p>

It opens while you play, with controller, keyboard or mouse, in 12 languages.

<details><summary><b>Every page of the menu</b></summary>

| Page | What is in it |
| --- | --- |
| **Shay** | Invulnerable, endless ammo and breath, enemies ignore you, heal, refill, Templar coat |
| **Gear** | 24 outfits, 24 swords, 12 pairs of pistols, red blades and 35 characters |
| **Hood** | Automatic, by hand, always up or always down, with a switch for each reason |
| **Neckerchief** | The same choices, together with the hood or on its own. It still protects him from smoke and gas |
| **Morrigan** | Can't sink, invisible, no headwind |
| **People** | Bring allies or enemies, their strength, and enemies nearby who join you |
| **World** | Weather, time of day, game speed, cutscenes, end the fight |
| **Travel** | To the objective, your marker, your ship or back |
| **Resources** | Money and materials, also in the pause menu |
| **Statistics** | Time, distance, enemies, money |
| **Settings** | Language, map, button prompts, your own key and controller buttons |

</details>

#### Outfits, weather and time of day

<table><tr><td width="34%" valign="top"><img src="docs/outfits.gif" alt="24 outfits"><br>24 outfits, 24 swords and 12 pairs of pistols, the ones of the DLC too. They change at once and are remembered.</td><td valign="top"><img src="docs/weather.gif" alt="Fog, clear, overcast and storm"><br>The weather follows the clock of the game: fog before dawn, clear mornings, clouds in the afternoon and storms at dusk. You can also pick it yourself.</td></tr></table>

<p align="center"><img src="docs/time.gif" alt="Morning, midday, afternoon and night" width="700"></p>

#### Allies and enemies

<p align="center"><img src="docs/fight.gif" alt="Allies fighting beside Shay" width="820"></p>

Allies run, climb and fight at your pace, and come back to you after a fight. Every enemy has its own health, and you can make them two or four times tougher.

#### Maps and HUD

<p align="center"><img src="docs/maps.gif" alt="Sea chart, dark Templar and classic" width="820"></p>

Three maps, or the one of the game. You change them from the menu, and the minimap goes with them: compass ring and coloured icons.

<p align="center"><img src="docs/minimap.jpg" alt="The minimap of the game and the three of the mod" width="1000"></p>

#### Templar outfits

<table><tr><td width="38%" valign="top"><img src="docs/turn.gif" alt="The black and red outfit all around"></td><td valign="top"><img src="docs/templar-white.jpg" alt="The white outfit"><br>White and crimson, or black and red with your own name on the back. While you play and in cutscenes. Off until you turn them on.</td></tr></table>

<details><summary><b>More pictures</b></summary>

<table><tr><td width="50%" valign="top"><img src="docs/ultrawide.jpg" alt="21:9 on the Morrigan"><br>Real 21:9 and 32:9, menus too, with no FPS cap</td><td width="50%" valign="top"><img src="docs/weapons.jpg" alt="Katana and Indian flintlocks"><br>Any weapon with any outfit</td></tr>
<tr><td width="50%" valign="top"><img src="docs/neckerchief.jpg" alt="The neckerchief"><br>A neckerchief that protects him from smoke and gas</td><td width="50%" valign="top"><img src="docs/hood.jpg" alt="The automatic hood"><br>The hood goes up by itself when he needs it</td></tr>
<tr><td width="50%" valign="top"><img src="docs/allies-follow.jpg" alt="Allies on a roof"><br>They follow him over the roofs</td><td width="50%" valign="top"><img src="docs/red-blades.jpg" alt="Red blades"><br>Red blades, only his</td></tr>
<tr><td width="50%" valign="top"><img src="docs/capes.jpg" alt="Capes"><br>Capes that move with him</td><td width="50%" valign="top"><img src="docs/keys.jpg" alt="Key and buttons"><br>Your own key and buttons</td></tr></table>

</details>

<a name="en-made"></a>

### How it was made

The mod is a set of small plugins in C. `dinput8.dll` loads them when the game starts, and almost everything happens in memory: when you close the game, only your settings and the logs are left. Only the Templar outfits and the mods of `.forge` type write in a game file, and they undo it exactly.

<p align="center"><img src="docs/how-en.svg" alt="How the parts work" width="1000"></p>

#### A menu for every copy of the game

Steam and Ubisoft Connect copies have things in different places. Instead of fixed addresses, the menu carries a description of each function it needs and looks for it when the game starts. There are 125 things and 420 descriptions of them.

#### Dressing as somebody else

1. The game builds the other person from its own files, out of sight.
2. Each piece goes to Shay's skeleton, bone by bone. Coats and capes have bones he doesn't have: those follow his nearest one.
3. The cape is copied so that the cloth of the game moves it.
4. The change is made between two pictures, never while one is being drawn, and the pieces he no longer wears are used again: the game cannot count more than 255.

#### Sewing an outfit

<table><tr><td width="45%"><img src="docs/making-outfit.gif" alt="From the pattern to the finished outfit"></td><td valign="top">First, every cloth of Shay's coat was painted in one colour and numbered, inside the game, to know what is what.<br><br>Then each one got its colour, its wear, its trims and its crosses. The design is ours, and the folds and the light come from the cloth of your own game. That is why your PC draws it the first time, in about two seconds, and no picture of the game is shared here.<br><br>The original stays in the file. Turning the outfit off points back to it, and the file ends up identical.</td></tr></table>

#### Redrawing the HUD

The blue frames, the bars and more than 100 icons were recoloured one by one. The maps are repainted while the game draws them, so your progress and your markers are always right.

#### A mod inside a .forge

<p align="center"><img src="docs/forge-en.svg" alt="The new data goes at the end of the file and the index points to it" width="1000"></p>

The game keeps its things in `.forge` files, and until now changing one meant unpacking it with AnvilToolkit and packing it again. The launcher reads the container, the compressed blocks and the list of files inside, builds the changed block again with its own LZO compressor, and writes it at the end. Then it points the index there.

- Several mods in the same file work together, and switching one off leaves the others on.
- If Steam or Ubisoft puts the original file back, the launcher sees it and shows the mod as off.
- A mod made for another version of the game is refused before anything is written.

#### The save that works

<p align="center"><img src="docs/saves-en.svg" alt="How the launcher copies saves and brings back the last good one" width="1000"></p>

A session can end well and still leave a save that will not load. That is why the one marked as good is the one the game **loaded**, not the one it left on closing. If a save that did work closes the game, it is left alone, because then the cause is another.

#### Running crouched

The animation of the game goes at 1.4 m/s whatever speed it is told. So he is moved a little further along the way he has just walked by himself. Against a wall he does not move by himself, so there is nothing to add, and the ground is checked before each step so that he does not run off a roof.

<a name="en-care"></a>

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

<a name="en-tested"></a>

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
| **Antivirus** | Scanned with Windows Defender and looked up on [VirusTotal](ANTIVIRUS.md) |

**Tested on** Windows 11 at 2560x1080, with an RTX 5060 Ti and a DualSense. Other resolutions and cards have not been tried here: if something looks wrong on yours, open an issue.

**Tried in the game, and not yet:** revision 30 was played on the PC above on 29 December 2026. Crouching, the whistle standing and hanging, and climbing bare walls worked. Seen only in simulated tests: the line that reminds you to put the weapon away, the last corrections to climbing (that is why it is in the Experimental package) and the safe start on a PC where the game closed.

**Not in:** changing ships, combat stances and emotes. There is no way found yet to do them that works.

<details><summary><b>How it grew</b></summary>

| Version | What came |
| --- | --- |
| **2.11.5** | The whistle of the game itself, that calls the guards nearby and works while hanging. The crouch button gives way to missions, the helm, chests and points. Red blades that stay red. A start that protects itself. Three packages: Light, Standard and Experimental |
| **2.11.7** | Pistols that keep loading at the speed you chose until both are ready. The hood and the neckerchief go up together in a fight, on being seen, running or crouching, and each reason has its own switch. [Known problems](docs/problems.md) |
| **2.11.6** | The game no longer closes on starting with ReShade and the Ubisoft overlay. A debug menu where one press does one thing. Two new menu backgrounds, or your own, from the launcher. Whole health bars. The scenes of the story keep the original Shay. Clothes of Haytham and 29 others with his own face. [Known problems](docs/problems.md) |
| **2.11.4** | The launcher, mods by other authors with a switch, saves that come back by themselves, crouching, the game language and exit from the menu |
| **2.11.3** | The debug menu no longer closes the game in versions of it other than the one it was made with |
| **2.11.2** | The map, the HUD and the menus work again on a clean game |
| **2.11** | 35 characters, your own key and buttons, parts that come off one by one |
| **2.10** | Dynamic weather, enemy strength, statistics |
| **2.9** | 24 outfits and all the weapons, with pictures. Allies who climb |
| **2.8** | Black and red outfit with your name, two new maps, the neckerchief |
| **2.7** | Allies and enemies, time of day |
| **2.4** | The menu works on any copy of the game |
| **2.2** | The debug menu and the white Templar outfit |
| **1.x** | Sea chart HUD, red and black menus, ultrawide |

</details>

### Help testing it

This revision was corrected with what happened while playing it: crashes, missions that would not start, blades that changed colour, walls that let go. The same can be done with your game. If you have a moment, please try:

1. **A new game**, up to the first time you walk freely.
2. **The save you already have**, above all if it closed with an earlier version. Keep a copy first; the launcher makes one before you play.
3. Crouching, whistling, opening a chest, starting a mission and taking the helm.

If it closes, open an [issue](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) with your Windows, your graphics card, where you bought the game, whether it was a new or an old save, and these files from `plugins`: `AC-Rogue-Session.log`, `AC-Rogue-Cheats.log` and `AC.Rogue.PatchFix.log`. "It works for me" helps too.

### More projects on the way

Rogue Overhaul is the first of several. I am trying the same with other games, and I will share them here when they work. If you like this kind of project, you can [support me](docs/support.md). The mods stay free for everyone, with or without it.

<a name="en-trust"></a>

### Why trust it

- **All the code is here.** You can read every line, and build the plugins yourself. Since 2.11.0 most come out identical, byte by byte; the sharp textures one only differs in its date. [How to check each file](ANTIVIRUS.md).
- **It stays inside the game.** The plugins do not connect to the internet. The launcher asks GitHub whether there is a new version and Nexus Mods for the picture of each mod, and nothing else. Nothing starts with Windows or collects anything about you.
- **It is free.** No ads, no payments, no accounts.
- **It tells you what went wrong.** Each plugin writes a log in plain text, and only on your PC.
- **It says what it does not know.** What has not been tested or could not be done is written on this page.

<a name="en-install"></a>

### Install

1. Download `RogueOverhaul-Setup.exe` from [Releases](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases).
2. Close the game, open it and press **Install**. If it does not find your game, press **Change** and choose the folder with `ACC.exe`.
3. Press **Play**. **F1**, or **Back + Start** on the controller, opens the menu.

For Windows 10 (64-bit) and 11. For Linux and Steam Deck, see [docs/linux.md](docs/linux.md).

**Prefer to copy and replace?** Three packages for the same thing: close the game, copy `dinput8.dll` and `plugins` next to `ACC.exe`, and play.

| Package | What it has | Where |
| --- | --- | --- |
| **Light** | Frame rate, widescreen and ultrawide, maps, HUD, menus and the debug menu | [Latest release](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/latest) |
| **Standard** | Light, plus controller buttons, sharper textures, red blades, characters, crouching and the whistle | [Latest release](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/latest) |
| **Experimental** | Standard, plus climbing anything and the Templar outfit. Still being tested | [Pre-release](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/tag/v2.11.7-r34) |

**You already have the mod?** The same button updates it, whatever your version. Your settings, your picture and the parts you had switched off stay as they were, and the old files are kept in `_RogueOverhaul_backup`.

Windows may say that it does not know the file, because it is not signed. Compare its SHA-256 with the one of the release page before going on.

### The parts and their source

| Part | File in `plugins` | Source |
| --- | --- | --- |
| Launcher and installer | `RogueOverhaul-Setup.exe` | [`launcher/`](launcher) |
| Debug menu | `AC-Rogue-Cheats.asi` | [`plugins/gen/`](plugins/gen) |
| Map, HUD and menus | `AC-Rogue-Menu-Background.asi`<br>`AC-Rogue-Menu-Pointer.asi` | [`plugins/fondo/`](plugins/fondo), [`puntero.c`](puntero.c) |
| Templar outfits | `AC-Rogue-Templar-Outfit.asi` | [`traje/`](traje) |
| Ultrawide and FPS | `AC.Rogue.PatchFix.asi` | [PatchFix](https://github.com/playday3008/PatchFix) + [our change](menus-panoramicos.patch) |
| Sharp textures | `AC-Rogue-Sharp-Textures.asi` | [`nitidez.c`](nitidez.c) |
| Controller that reconnects | `AC-Rogue-Controller.asi` | [`mando.c`](mando.c) |

To build everything and compare it:

```sh
sudo apt install gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64 libz-mingw-w64-dev
sh plugins/compila.sh    # debug menu, map and HUD
sh launcher/compila.sh   # RogueOverhaul-Setup.exe
sh compila.sh /tmp/check # pointer and Templar outfit
```

All the settings: [docs/settings.md](docs/settings.md).

<a name="en-why"></a>

### Why didn't it work for some people?

**The fault was in the mod, not in your game, your PC or the way you installed it.** It is fixed in 2.11.3.

- **The map, the HUD and the menus did not change.** The mod was made on a PC with ReShade installed, and there everything worked. Without ReShade or a similar overlay, Windows undid those changes while the game was drawing. The debug menu and the outfits did work, so it looked like a bad install. 2.11.2 was tested on a clean game, with nothing else installed.
- **The game closed when a game loaded.** There is more than one version of `ACC.exe`. The debug menu looks for each thing inside yours, but the weather, the weapons, the characters and the red blades of the menu were left out of that search and used the places of a single version. The weather starts on, so in the other versions it could close the game by itself. Fixed in 2.11.3. If yours still closes, [open an issue](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) with `AC-Rogue-Cheats.log` and `AC.Rogue.PatchFix.log`.
- **The antivirus warns, or Nexus doesn't let you download a file.** Some antivirus flag small unsigned plugins with generic names. Since 26 December 2026 Nexus is reviewing the All in one and the Sharp textures files for that reason. [What each file does and how to check it](ANTIVIRUS.md).
- **Your saves:** the mod does not delete them, and removing it leaves them where they are. The launcher copies them before each game.

### How to make it work on Windows

1. Close the game and open `RogueOverhaul-Setup.exe`.
2. Press **Install**, or **Repair** if it was already there: it puts back every file that is missing or changed.
3. Use the `dinput8.dll` of this download. One from another site may be for 32-bit games, and then nothing loads.
4. You don't need ReShade. If you already use it, you can keep it.
5. If a file disappears from `plugins`, Windows Defender may have removed it. Don't turn your antivirus off:
   - [Check the file](ANTIVIRUS.md) first. If you don't trust it, play without that part, the others work the same.
   - If you trust it, restore only that file: Windows Security > Protection history > the file > Actions.
   - If it is removed again, you can exclude the game folder: Windows Security > Virus & threat protection > Manage settings > Add or remove exclusions > Add an exclusion > Folder. Windows stops scanning everything in that folder, so do it only with files from this page or from our Nexus page, choose only the game folder, and take the exclusion off if you remove the mod.
6. If something still fails, **Find problems** says what it is, and **Create report** writes a file you can send. It stays on your PC until you send it.

Tested on Windows 11.

### The game closes on loading

The launcher tries first: when a save that never worked closes the game twice, it brings back the last good one and tells you. If that is not enough:

1. **Test without the mod**, in the launcher. If it works that way, press **Repair**.
2. **Verify the files of the game.**
   - Steam: Library > right click the game > Properties > Installed files > Verify integrity. In the launcher: **Change** > **Verify the game files**.
   - Ubisoft Connect: the game > Properties > Local files > Verify files.
3. **Your save is in the cloud?** In the launcher: **Back up saves** > **Use the cloud save**. The one on your PC is set aside, never deleted, and Ubisoft Connect downloads the other one the next time you play.
4. **Choose another copy** in **Back up saves**: the good ones have a tick.

After verifying the files, open the launcher again: it shows whether anything has to be installed again.

### If something fails

- **Windows Defender, `Wacatac.B!ml`:** it is a false positive. [What it is and how to check every file](ANTIVIRUS.md).
- **Other mods with `.asi` files:** one `dinput8.dll` is enough for all. Use the one of this download.
- **A menu looks wrong in ultrawide:** `WidescreenMenus=false` in `plugins\AC.Rogue.PatchFix.ini`.
- **Anything else:** [open an issue](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) with the `.log` files of `plugins`.

### Made better by the community

This mod gets better because people try it, say what fails and send their logs. In alphabetical order:

- **Agent471965**: asked for a key of your own to open the menu.
- **ARTABANUSS** and **Chr0m8**: their support in the comments.
- **BigJubs**: the log that showed why the game closed in other versions of `ACC.exe` (2.11.3).
- **brianMoser1989**: the logs of the Ubisoft Connect version, the idea of playing as other characters, and telling people about the mod.
- **CristianZ**: found the conflict with other `.asi` mods and how the outfit was taken off badly.
- **DerAlteFuchs**: the first log of the Steam version, Shay's hair through the hood, and the antivirus warning.
- **Igor4Gunner** and **sam12212**: warned about the game closing.
- **renisdue**: the log that showed why the map did not change (2.11.2).
- **Tyugf1999**: the idea of the mask that protects from smoke.

And everybody who downloads it, endorses it and comments on [Nexus Mods](https://www.nexusmods.com/assassinscreedrogue/mods/502).

### Credits

- [PatchFix](https://github.com/playday3008/PatchFix), PlayDay (MIT): ultrawide.
- [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), ThirteenAG (MIT): loads the plugins.
- Pirata One (OFL): the letters of your name on the outfit.
- [AnvilToolkit](https://www.nexusmods.com/site/mods/455), Kamzik123: the tool most mods of this game are made with. It is not included.
- [Dear ImGui](https://github.com/ocornut/imgui) and [MinHook](https://github.com/TsudaKageyu/minhook), inside AC5Tools.
- The authors of each mod: [the table above](#en-new). Their mods are theirs, and cannot be sold.
- The picture of the story tile was made with AI, and the code and this page were written with the help of AI. The pictures of the game are real captures of the mod.

---

## Español

<p align="center"><img src="docs/hero-es.jpg" alt="Rogue Overhaul 2.11.7 R34, versión candidata. Arte promocional hecho con IA, no es una captura del juego" width="100%"></p>

<p align="center"><b>Juega como Haytham, sal a la tormenta, llama a tus aliados y abre el mapa de un capitán. Todo en el juego que ya tienes.</b></p>

Un mod gratuito para un jugador de Assassin's Creed Rogue en PC. No modifica `ACC.exe` y cada parte se puede quitar.

<p align="center"><a href="#es-born">Cómo nació</a> &nbsp;·&nbsp; <a href="#es-new">Lo nuevo</a> &nbsp;·&nbsp; <a href="#es-before">Antes y después</a> &nbsp;·&nbsp; <a href="#es-see-it">Míralo</a> &nbsp;·&nbsp; <a href="#es-made">Cómo se hizo</a> &nbsp;·&nbsp; <a href="#es-care">Qué se tuvo en cuenta</a> &nbsp;·&nbsp; <a href="#es-tested">Cómo se probó</a> &nbsp;·&nbsp; <a href="#es-trust">Por qué fiarte</a> &nbsp;·&nbsp; <a href="#es-install">Instalar</a> &nbsp;·&nbsp; <a href="#es-why">¿No te funciona?</a></p>

<a name="es-born"></a>

### Cómo nació

Rogue es un gran juego que llevaba años mereciendo algo a su altura. Este proyecto empezó por algo pequeño: sus menús no llenaban una pantalla ancha. Arreglar eso llevó a los mapas, los mapas al HUD y el HUD a un menú que se abre mientras juegas.

La primera versión salió el 22 de diciembre de 2026, y desde entonces le ha dado forma la gente que lo juega. El menú que funciona en cualquier copia, la máscara que de verdad protege del humo, el clima, los enemigos más duros, tus propias teclas y jugar como otros personajes salieron de sus comentarios.

**El objetivo:** que cualquiera disfrute Rogue como se merece, gratis y sin tocar lo que ya lo hace grande. La historia, los personajes y tu progreso siguen siendo tuyos.

<a name="es-new"></a>

### Lo nuevo: un launcher y mucho más

<p align="center"><img src="docs/launcher.gif" alt="El launcher en movimiento: instalar, ver los mods y encenderlos" width="860"></p>

Un solo archivo, [`RogueOverhaul-Setup.exe`](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases). Instala en una copia limpia, pone al día la 2.11.3 y anteriores conservando tus ajustes, y desde él se juega.

| | |
| --- | --- |
| **Instala y repara** | Encuentra el juego de Steam o de Ubisoft Connect, o eliges tú la carpeta. Cada cambio se puede deshacer |
| **Conserva lo que elegiste** | Desinstala y vuelve a instalar: tus ajustes y tus mods siguen ahí. Antes de jugar repone lo que falte o sea viejo |
| **Mods de otros autores** | Un interruptor para cada uno, con su imagen, su autor, su tipo, dónde se nota y lo que le falta. También reconoce los que instalaste a mano |
| **Cuida tus partidas** | Copia antes de jugar y repone sola la última que funcionó |
| **Dice qué falla** | Lee los registros y explica el cierre en claro. También hay «Probar sin mod» |
| **Se actualiza** | Avisa de cada versión nueva y comprueba su huella antes de abrirla |
| **12 idiomas** | Los mismos que el juego |

**[Guía de instalación en 12 idiomas](docs/install.md)**

<p align="center"><img src="docs/launcher-card-es.jpg" alt="Launcher" width="1000"></p>

#### Tu propio fondo del menú

<p align="center"><img src="docs/background-es.png" alt="La página Fondo del menú del launcher" width="860"></p>

La 2.11.6 trae dos nuevos: una fragata templaria junto a un iceberg, y una expedición al amanecer para la tarjeta de Historia. En el launcher, **Fondo del menú** te deja elegirlos, volver al del juego o añadir tu PNG, JPG o BMP (también puedes soltarlo en la ventana). Míralo antes y ajusta el encaje, el brillo, el movimiento y la nieve. Nunca se deforma, y actualizar o reparar conserva el tuyo. A mano, está en `plugins/AC-Rogue-Menu-Background.ini`. *Las dos imágenes se hicieron con IA para este mod, bajo la dirección de HaDezOG.*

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
| [AC5Tools](https://www.nexusmods.com/assassinscreedrogue/mods/437) (B) | 45hgv43whgf | Viene incluido, apagado |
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

<p align="center"><img src="docs/saves-es.svg" alt="Cómo copia las partidas el launcher y repone la última buena" width="1000"></p>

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

**¿Prefieres copiar y reemplazar?** Tres paquetes para lo mismo: cierra el juego, copia `dinput8.dll` y `plugins` junto a `ACC.exe`, y juega.

| Paquete | Qué trae | Dónde |
| --- | --- | --- |
| **Light** | FPS, pantalla ancha y ultrawide, mapas, HUD, menús y el menú debug | [Última versión](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/latest) |
| **Standard** | Light, más botones del mando, texturas más nítidas, espadas rojas, personajes, agacharse y silbar | [Última versión](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/latest) |
| **Experimental** | Standard, más escalar cualquier cosa y el traje templario. Sigue en pruebas | [Pre-release](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/tag/v2.11.7-r34) |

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
   - Si lo vuelve a quitar, puedes excluir la carpeta del juego: Seguridad de Windows > Protección contra virus y amenazas > Administrar la configuración > Agregar o quitar exclusiones > Agregar una exclusión > Carpeta. Windows deja de analizar todo lo que haya en esa carpeta, así que hazlo solo con archivos de esta página o de la nuestra en Nexus, elige solo la carpeta del juego y quita la exclusión si quitas el mod.
6. Si algo sigue fallando, **Detectar problemas** dice qué es, y **Crear informe** escribe un archivo que puedes mandar. No sale de tu PC hasta que lo envías.

Probado en Windows 11.

### El juego se cierra al cargar

El launcher lo intenta primero: cuando una partida que nunca funcionó cierra el juego dos veces, repone la última buena y te lo dice. Si no basta:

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
- [Dear ImGui](https://github.com/ocornut/imgui) y [MinHook](https://github.com/TsudaKageyu/minhook), dentro de AC5Tools.
- Los autores de cada mod: [la tabla de arriba](#es-new). Sus mods son suyos y no se pueden vender.
- La imagen del recuadro de la historia se hizo con IA, y el código y esta página se escribieron con ayuda de IA. Las imágenes del juego son capturas reales del mod.

---

<p align="center"><sub>MIT. Not affiliated with Ubisoft. Assassin's Creed is a trademark of Ubisoft Entertainment.<br>Sin relación con Ubisoft. Assassin's Creed es una marca de Ubisoft Entertainment.</sub></p>
