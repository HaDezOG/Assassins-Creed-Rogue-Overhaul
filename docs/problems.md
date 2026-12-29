# Known problems and what has been tested

[English](#english) | [Español](#español) | [Rogue Overhaul](../README.md)

**Game**: seen while playing. **Simulated**: tests on Wine, without the game. **Pending**: written and tested apart, not seen in the game yet.

## English

| What | Status in revision 32 | Evidence |
| --- | --- | --- |
| Closes on starting with ReShade and the Ubisoft overlay | Corrected | Game. [Details](crash-reshade-ubisoft.md) |
| The health bars stay white from the seventh piece on (Shay with upgrades, and the Morrigan) | Corrected, pending | The mod only painted six. Not seen with every upgrade yet |
| "Always on" hood: his hands still go to it when going aboard | Corrected, pending | The mod took it down for a moment in short scenes. If the game itself plays the gesture, it can still be seen |
| The Templar outfit is not in Equipment | It is how it works | It takes the place of an outfit of the game instead of adding one. Only in Experimental, and off until `Enabled = 1` |
| `AC5_HoodToggle` or `ACRogue_CrouchToggle` together with this mod | The launcher warns | They do the same things. Not tried together in the game |
| Community Rewards Items Unlocked logs a fault while it starts | Not ours | The game goes on. The mod no longer counts it as a start that failed |
| A crash at `ACC.exe+55Exxx` while loading | Usually the save | It also happened without the mod. The launcher restores a copy that worked |
| 16:9, 16:10, 32:9, other cards, Windows 10, Switch Pro | Simulated or pending | Only played at 2560x1080 on Windows 11, with DualSense and Xbox controllers |
| Climbing anything, the Templar outfit | Experimental | |

## Español

| Qué | Estado en la revisión 32 | Prueba |
| --- | --- | --- |
| Se cierra al arrancar con ReShade y el overlay de Ubisoft | Corregido | En el juego. [Detalles](crash-reshade-ubisoft.md) |
| Las barras de salud quedan blancas desde el séptimo trozo (Shay con mejoras, y el Morrigan) | Corregido, por ver | El mod solo pintaba seis. Aún no visto con todas las mejoras |
| Capucha «siempre»: las manos van a ella al abordar | Corregido, por ver | El mod la bajaba un momento en escenas cortas. Si el gesto lo hace el propio juego, aún puede verse |
| El traje templario no sale en Equipamiento | Funciona así | Ocupa el lugar de un traje del juego en vez de añadir uno. Solo en Experimental, y apagado hasta `Enabled = 1` |
| `AC5_HoodToggle` o `ACRogue_CrouchToggle` junto a este mod | El launcher avisa | Hacen lo mismo. No probados juntos en el juego |
| Community Rewards Items Unlocked anota un fallo al arrancar | No es nuestro | El juego sigue. El mod ya no lo cuenta como arranque fallido |
| Cierre en `ACC.exe+55Exxx` al cargar | Suele ser la partida | También pasó sin el mod. El launcher repone una copia que funcionó |
| 16:9, 16:10, 32:9, otras gráficas, Windows 10, Switch Pro | Simulado o por ver | Solo jugado a 2560x1080 en Windows 11, con DualSense y mando de Xbox |
| Escalar cualquier cosa, traje templario | Experimental | |
