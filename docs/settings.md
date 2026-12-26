# Rogue Overhaul settings

[Español](ajustes.md) | [Back](../README.md#english)

## In the debug menu

| Page | What you can change |
| --- | --- |
| Shay | Invulnerable, endless ammo, endless breath, enemies ignore you, heal, refill, Templar coat (off) |
| Gear | Outfit, sword and dagger, pistols, red blades (only Shay's) and character. Each one is remembered |
| Hood | Auto, always up, always down or as the game. Each reason to put it on has its own switch. Hood for more outfits, and the neckerchief |
| Morrigan | Can't sink, invisible ship, no headwind |
| People | Bring allies (up to 6) or enemies (up to 8), enemy strength x1, x2 or x4, enemies nearby join you |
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
