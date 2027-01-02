# Rogue Overhaul settings

[Español](ajustes.md) | [Back](../README.md#english)

## In the debug menu

| Page | What you can change |
| --- | --- |
| Shay | Invulnerable, endless ammo, endless breath, enemies ignore you, heal, refill, Templar coat (off) |
| Gear | Outfit, sword and dagger, pistols, red blades (only Shay's), character, and **Clothes of**: somebody else's clothes with Shay's own face and hair. Each one is remembered |
| Hood | Auto, always up, always down, by hand or as the game. Each reason to put it on has its own switch: a fight, being seen, running, hiding, crouching, smoke, enemies near (off). Hood for more outfits |
| Neckerchief | The same modes and reasons, together with the hood or on its own, and how long both wait before going down |
| Morrigan | Can't sink, invisible ship, no headwind |
| Ship look | Sails, figurehead and wheel of the Morrigan |
| People | Bring allies (up to 6) or enemies (up to 8), their class, weapons, how many and how far, enemy strength x1, x2 or x4, enemies nearby join you |
| Groups | Eight squads, which side they are on, orders for allies, whether allies can fall |
| Eagle Vision, Map, Controller, Protection | [With pictures, in the guide](guide-r37.md) |
| World | Weather, time of day, game speed, skip cutscenes, end the fight, lose the wanted level |
| Travel | To the objective, your marker, your ship or back |
| Resources | Money and materials, also with the pause menu open |
| Settings | Language, map, button prompts, menu key and controller buttons. Left goes back to F1 and Back + Start |

## `AC-Rogue-Menu-Background.ini`

The changes apply while the game is running, except `RedBlades`.

| Setting | Values |
| --- | --- |
| `ChartMinimap` | 0 the one of the game, 1 sea chart, 2 dark Templar, 3 classic |
| `Buttons` | 0 Xbox, 1 DualSense, 2 PlayStation with colours, 3 Nintendo |
| `Colours` | 0 original icons and bars |
| `RedBlades` | 1 red swords and daggers for everybody. With the debug menu, use Gear > Red blades |
| `BlackNeckerchief` | 0 the cloth of the game |

Your own background: a picture called `AC-Rogue-Menu-Background.jpg` or `.png` in `plugins`.

## `AC-Rogue-Templar-Outfit.ini`

| Setting | Values |
| --- | --- |
| `Enabled` | 1 puts the outfit on, 0 takes it off and leaves the game file exactly as it was |
| `Style` | 1 white, 2 black and red |
| `Name` | Your name on the black and red one, up to 23 letters |

Before deleting this plugin, start the game once with `Enabled = 0`, or use option 3 of `INSTALL.bat`.

## Crouching

In `plugins\AC-Rogue-Cheats.ini`, section `[Stance]`, or in the menu, in Settings and Hood.

- A tap of the button (Circle or B at first) crouches. Crouched and still, a tap whistles and holding stands up; walking, a tap stands up. In a fight the button is the game's: it defends. [How it works](crouching.md).
- `Hold = 1` goes back to holding the button to crouch. `Whistle = 0` takes off the whistle.
- `Crouch`: 0 Circle/B, 1 Cross/A, 2 Square/X, 3 a tap of L2/LT, 4 R2+R3, 5 none. `ScanCode` is the key, 29 is left Ctrl.
- `Sight`: how hard it is to see you crouched. 0 as the game, 1 35% less, 2 60% less.
- `Label = 0` takes off the name next to the button. `HoodCrouch` decides whether the hood goes up when you crouch.

## Hood, neckerchief and loading

In `plugins\AC-Rogue-Cheats.ini`, section `[Menu]`. All of it is also in the menu, except the key.

| Setting | Values |
| --- | --- |
| `Hood`, `Neckerchief` | 0 as the game, 1 automatic, 2 always on, 3 always off, 4 by hand |
| `NeckerchiefWithHood` | 1 it goes with the hood, 0 it follows its own reasons |
| `HoodDetected`, `HoodSmoke` | 1 up when he is seen, and in smoke or gas |
| `HoodEnemyNear` | 0. With 1, it also goes up when there are enemies near |
| `RestoreDelay` | 1500: how long, in thousandths of a second, before they go down once nothing asks for them |
| `FastLoading` | 0 the game's own, 1 (x1.5), 2 (x2, as it comes) or 3 (x3) |
| `LoadKey` | The key that loads the pistols, if you changed it in the game, as a Windows key code: 82 is R |

Except in "as the game" and "always off", the neckerchief still goes up by itself in smoke and gas.

## Scenes of the story

In `plugins\AC-Rogue-Cheats.ini`, section `[Cinematics]`. Both are on if they are not written.

- `PreserveOriginalCutscenes`: in a scene Shay looks as the game has him. Somebody else's looks and clothes, the Templar coat, the neckerchief, the red blades and a game speed other than 1x step back, and return when it ends. If you chose "Always on" or "In cutscenes" for the hood, that stays.
- `PreserveOriginalHair`: his hair and ponytail as the game has them.

## How long it takes to start

`plugins\AC-Rogue-Startup.log` says when each part was ready, in milliseconds.

## Launcher

- Your saves are copied to `Documents\RogueOverhaul\Saves`. The ones with `-OK` loaded and let you play. None is ever deleted.
- Mods by other authors are kept in `Documents\RogueOverhaul\Mods`. A picture called `preview.jpg` inside the folder of a mod shows in its row.
- "Bring back a good save by itself" is switched off in Options.
