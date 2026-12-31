[Rogue Overhaul](README.md) | [Every release](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/releases)

# Changelog

## 2.11.9 R36 (31 December 2026)

Only the launcher and the packages change. The plugins are the same files as in R35.

**Withdrawn for now**
- Sharp Textures (`AC-Rogue-Sharp-Textures.asi`), while it goes through an additional security review. No package carries it, and its source stays in [`nitidez.c`](nitidez.c). [Why, and what each download carries](ANTIVIRUS.md)

**Fixed**
- **Update**, **Repair** and the check before you play no longer put Sharp Textures back.
- If you have it installed, the launcher moves it to `_RogueOverhaul_backup`, tells you so, and **Undo last change** brings it back.

## 2.11.8 R35 (31 December 2026)

**Fixed**
- The game closed two seconds after starting with the HDR of Windows and Auto HDR on.
- After a start that failed for a reason that wasn't the mod, the debug menu stayed off.
- The launcher could put an older save back by itself after two crashes. It is off now, unless you ask for it.

**Added**
- Your own keys and buttons for the hood and the neckerchief. In the debug menu, **Buttons**: choose one and press the key, the button of the mouse or up to three buttons of the controller together. If it already had an owner it asks what to do, and one option puts everything back.
- The two pictures of the menu adapt to your screen by themselves: PNG, JPG, WEBP, BMP, TIFF, TGA, GIF, DDS, and AVIF or HEIC if Windows can open them. Drag, zoom, turn, five ways to fit it, and a full preview with the menu of the game drawn on top. If the resolution of the game changes, they are made again from your original.
- The launcher works with Xbox, PlayStation and Switch controllers, in a window or full screen.
- `AC-Rogue-Compatibility.asi`, the protection of the start.
- Packages: Universal, Manual and Update, with a manifest.

**Improved**
- The launcher uses its space better, and in a narrow window it leaves out the captures instead of making the text smaller. The animations can be turned off.
- The launcher does less while it is behind another window, and its own log no longer grows without end.
- The debug menu is ready sooner: 5.2 to 5.7 s at 4K, against about 6.5 s, on one PC.
- The log no longer lists the icons near you.

**Changed**
- AC5Tools no longer comes inside the launcher. The list has the link to its page, and the launcher still recognises it if you have it.
- Climbing anything and the Templar outfit stay in the experimental package of R34.

## Before

| Version | What came |
| --- | --- |
| **2.11.8** | The start with Windows Auto HDR, a launcher for the controller, and a debug menu that is ready sooner |
| **2.11.7** | Pistols that keep loading at the speed you chose until both are ready. The hood and the neckerchief go up together in a fight, on being seen, running or crouching, and each reason has its own switch. [Known problems](docs/problems.md) |
| **2.11.6** | The game no longer closes on starting with ReShade and the Ubisoft overlay. A debug menu where one press does one thing. Two new menu backgrounds, or your own, from the launcher. Whole health bars. The scenes of the story keep the original Shay. Clothes of Haytham and 29 others with his own face. [Known problems](docs/problems.md) |
| **2.11.5** | The whistle of the game itself, that calls the guards nearby and works while hanging. The crouch button gives way to missions, the helm, chests and points. Red blades that stay red. A start that protects itself. Three packages: Light, Standard and Experimental |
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
