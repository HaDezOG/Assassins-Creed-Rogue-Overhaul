<p align="center"><img src="docs/logo.svg" alt="Rogue Overhaul" width="100%"></p>

<p align="center"><img src="docs/banner-r35.jpg" alt="Assassin’s Creed Rogue Overhaul, R35. A scene of the game" width="100%"></p>

<p align="center">
<a href="https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/latest"><img alt="Release" src="https://img.shields.io/github/v/release/HaDezOG/Assassins-Creed-Rogue-Overhaul?style=for-the-badge&labelColor=0b1219&color=9c1f22&label=version"></a>
<a href="https://www.nexusmods.com/assassinscreedrogue/mods/502"><img alt="Nexus Mods" src="https://img.shields.io/badge/Nexus-Mods-c9a35c?style=for-the-badge&labelColor=0b1219"></a>
<a href="LICENSE"><img alt="MIT" src="https://img.shields.io/badge/license-MIT-3d5a73?style=for-the-badge&labelColor=0b1219"></a>
</p>

<h3 align="center"><b>English</b> &nbsp;|&nbsp; <a href="README_ES.md">Español</a></h3>

<p align="center"><b>Play as Haytham, walk out into the storm, call your allies and open the map of a sea captain. All in the game you already have.</b></p>

A free single-player mod for Assassin's Creed Rogue on PC. It does not change `ACC.exe`, and every part can be taken off again.

<p align="center"><a href="#en-born">How it was born</a> &nbsp;·&nbsp; <a href="#en-new">What's new</a> &nbsp;·&nbsp; <a href="#en-before">Before and after</a> &nbsp;·&nbsp; <a href="#en-see-it">See it</a> &nbsp;·&nbsp; <a href="#en-made">How it was made</a> &nbsp;·&nbsp; <a href="#en-care">What was taken into account</a> &nbsp;·&nbsp; <a href="#en-tested">How it was tested</a> &nbsp;·&nbsp; <a href="#en-trust">Why trust it</a> &nbsp;·&nbsp; <a href="#en-install">Install</a> &nbsp;·&nbsp; <a href="#en-why">Not working?</a></p>

<p align="center"><a href="INSTALLATION.md">Installation</a> &nbsp;·&nbsp; <a href="CONTROLS.md">Controls</a> &nbsp;·&nbsp; <a href="COMPATIBILITY.md">Compatibility</a> &nbsp;·&nbsp; <a href="TROUBLESHOOTING.md">Troubleshooting</a> &nbsp;·&nbsp; <a href="CHANGELOG.md">Changelog</a> &nbsp;·&nbsp; <a href="BUILD.md">Build</a> &nbsp;·&nbsp; <a href="CONTRIBUTING.md">Contributing</a></p>

<a name="en-r35"></a>

### New in R35: stability and quality of life

- **The game no longer closes on starting with Windows Auto HDR.** With the HDR of Windows on, Direct3D could refuse one picture the game asks for. The game did not expect that and closed two seconds in. The mod now gives it a picture it can use.
- **The debug menu is ready sooner.** At 4K, on the PC it is made on, it was ready 5.2 to 5.7 s after starting, against about 6.5 s in R34.
- **The launcher works with a controller**, in a window or full screen, with the buttons of yours drawn at the bottom. [Controls](CONTROLS.md#the-launcher)
- **The launcher never puts an old save back by itself.** It still copies them before you play; bringing one back is up to you.
- **A start that failed for another reason no longer leaves the debug menu off.**

<p align="center"><img src="docs/launcher-controller.gif" alt="The launcher moved with a controller: home, options and the other pages" width="860"></p>

[Everything in R35, what was tested and what is still open](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/tag/v2.11.8-r35)

<a name="en-born"></a>

### How it was born

Rogue is a great game that has deserved something at its level for years. This project began with something small: its menus did not fill an ultrawide screen. Fixing that led to the maps, the maps to the HUD, and the HUD to a menu that opens while you play.

The first version came out on 22 December 2026, and since then the people who play it have shaped it. The menu that works on any copy of the game, the mask that really protects from smoke, the weather, the tougher enemies, your own keys and playing as other characters all come from their comments.

**The goal:** give everyone the best experience of Rogue, free, without touching what already makes it great. The story, the characters and the progress stay yours.

<a name="en-new"></a>

### The launcher, and much more

<p align="center"><img src="docs/launcher.gif" alt="The launcher moving: install, see the mods and switch them on" width="860"></p>

One file, [`RogueOverhaul-Setup.exe`](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases). It installs on a clean copy, updates 2.11.3 and older keeping your settings, and you play from it.

| | |
| --- | --- |
| **Installs and repairs** | Finds the game of Steam or Ubisoft Connect, or you choose the folder. Every change can be undone |
| **Keeps what you chose** | Uninstall and install again, and your settings and mods are back. Before you play, it puts back any part that is missing or old |
| **Mods by other authors** | A switch for each one, with its picture, its author, its type, where you will notice it and what it still needs. It also recognises the ones you installed by hand |
| **Looks after your saves** | Copies them before you play, and marks the ones that worked. You decide if one comes back |
| **Says what fails** | Reads the logs and explains a crash in plain words. There is also a "Test without the mod" |
| **Updates itself** | Tells you about each new version and checks its fingerprint before opening it |
| **12 languages** | The same as the game |

**[Install guide in 12 languages](docs/install.md)**

<p align="center"><img src="docs/launcher-card-en.jpg" alt="Launcher" width="1000"></p>

#### Your own menu background

<p align="center"><img src="docs/background-en.png" alt="The Menu background page of the launcher" width="860"></p>

Any picture will do. In the launcher, open **Menu pictures** and drop yours on the main menu or on the Story tile: it is fitted to the resolution of your game without stretching it, and what you see is what the game will show. Move it, zoom it, turn it, or let it fill the sides with a blurred copy. It takes PNG, JPG, WEBP, BMP, TIFF, TGA, GIF and DDS.

Your file is never changed: a copy is kept in `Documents\RogueOverhaul\CustomImages`, and if you change the resolution both are made again from it. **Restore original** puts back the one of the mod. Brightness, movement and snow are set apart. *The pictures that come with the mod were made with AI, under the direction of HaDezOG.*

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
| [AC5Tools](https://www.nexusmods.com/assassinscreedrogue/mods/437) (B) | 45hgv43whgf | Link to its page |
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

<p align="center"><img src="docs/saves-en.svg" alt="How the launcher copies saves and remembers the last good one" width="1000"></p>

Since R35, bringing it back without asking is off as it comes: switch it on in Options, or choose the copy yourself.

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

**Tested on** Windows 11 at 2560x1080 and 3840x2160 (HDR on), with an RTX 5060 Ti and a DualSense. Other resolutions and cards have not been tried here: if something looks wrong on yours, open an issue.

**Tried in the game, and not yet:** revision 30 was played on the PC above on 29 December 2026. Crouching, the whistle standing and hanging, and climbing bare walls worked. Seen only in simulated tests: the line that reminds you to put the weapon away, the last corrections to climbing (that is why it is in the Experimental package) and the safe start on a PC where the game closed.

**Not in:** changing ships, combat stances and emotes. There is no way found yet to do them that works.

<details><summary><b>How it grew</b></summary>

| Version | What came |
| --- | --- |
| **2.11.5** | The whistle of the game itself, that calls the guards nearby and works while hanging. The crouch button gives way to missions, the helm, chests and points. Red blades that stay red. A start that protects itself. Three packages: Light, Standard and Experimental |
| **2.11.8** | The start with Windows Auto HDR, a launcher for the controller, and a debug menu that is ready sooner |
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

**Which file**

| File | For whom |
| --- | --- |
| **RogueOverhaul-Setup.exe** | The launcher on its own. It installs, updates, repairs and removes |
| **Rogue-Overhaul-R35-Universal-Complete.zip** | The launcher, the files to copy by hand and the guides, all in one |
| **Rogue-Overhaul-R35-Manual.zip** | No installer: extract it and copy what is inside next to `ACC.exe` |
| **Rogue-Overhaul-R35-Update.zip** | You already have R30 or later installed by hand. It has no settings files, so yours stay |

Climbing anything and the Templar outfit are still being tested. They stay in the [experimental package of R34](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases/tag/v2.11.7-r34) and are not part of R35.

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
| Protection of the start (HDR) | `AC-Rogue-Compatibility.asi` | [`compat.c`](compat.c) |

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
   - If it is removed again, [send it to Microsoft](https://www.microsoft.com/wdsi/filesubmission) as a wrong detection, and tell us.
6. If something still fails, **Find problems** says what it is, and **Create report** writes a file you can send. It stays on your PC until you send it.

Tested on Windows 11.

### The game closes on loading

The launcher never changes your save by itself, unless you switch that on in Options. Try in this order:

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
- **BigJubs**: the log that showed why the game closed in other versions of `ACC.exe` (2.11.3), and his report on the maps and colours on Steam.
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
- The authors of each mod: [the table above](#en-new). Their mods are theirs, and cannot be sold.
- The menu backgrounds and the picture of the story tile were made with AI, and the code and this page were written with the help of AI. The pictures of the game are real captures of the mod.
