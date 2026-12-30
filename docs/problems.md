# Known problems and what has been tested

[English](#english) | [Español](#español) | [Rogue Overhaul](../README.md)

**Game**: seen while playing. **Simulated**: tests on Wine, without the game. **Pending**: written and tested apart, not seen in the game yet.

## English

| What | Status in revision 33 | Evidence |
| --- | --- | --- |
| The neckerchief stayed over his face in scenes | Corrected | Game: a scene played with it on before. The game leaves the order for when he moves again, so now the mod takes it off at once |
| No ponytail, in scenes and after being somebody else | Corrected | Game: after changing looks and clothes. In a scene, simulated: pending |
| Red blades missing after a scene | Corrected, pending | They waited 8 to 18 s, until he walked. Now one second. Simulated with the times of a real session |
| Shay with the clothes of Haytham and others | New | Game: 30 outfits, with his own face and hair. The women's are narrow on him. Liam's hood, the Assassin's coat and the soldiers' hats were corrected afterwards: simulated, and Jack Weeks's hat in the game. In a scene: pending |
| Closes on starting with ReShade and the Ubisoft overlay | Corrected | Game. [Details](crash-reshade-ubisoft.md) |
| The health bars stay white from the seventh piece on (Shay with upgrades, and the Morrigan) | Corrected, pending | The mod only painted six. Not seen with every upgrade yet |
| The debug menu changed another option, or lost presses | Corrected | Simulated: 292 diagonals, every setting and switch. The menu itself, in the game |
| Your own menu background | New | Simulated in 16:9, 21:9 and 32:9. The new default one, in the game at 21:9 |
| Steam | This build has not been played there yet | It has the same parts. The place where it draws was found in both known `ACC.exe` |
| "Always on" hood: his hands still go to it when going aboard | Corrected, pending | The mod took it down for a moment in short scenes. If the game itself plays the gesture, it can still be seen |
| The Templar outfit is not in Equipment | It is how it works | It takes the place of Shay's Assassin outfit, the one he starts the game with: wear that one. Only in Experimental and in its own package, off until `Enabled = 1` in `AC-Rogue-Templar-Outfit.ini` |
| `AC5_HoodToggle` or `ACRogue_CrouchToggle` together with this mod | The launcher warns | They do the same things. Not tried together in the game |
| Community Rewards Items Unlocked logs a fault while it starts | Not ours | The game goes on. The mod no longer counts it as a start that failed |
| A crash at `ACC.exe+55Exxx` while loading | Usually the save | It also happened without the mod. The launcher restores a copy that worked |
| 16:9, 16:10, 32:9, other cards, Windows 10, Switch Pro | Simulated or pending | Only played at 2560x1080 on Windows 11, with DualSense and Xbox controllers |
| Climbing anything, the Templar outfit | Experimental | |

## Español

| Qué | Estado en la revisión 33 | Prueba |
| --- | --- | --- |
| La pañoleta seguía en la cara durante las escenas | Corregido | En el juego: una escena, con la pañoleta puesta antes. El juego deja la orden para cuando vuelva a moverse, así que ahora el mod la quita al instante |
| Sin coleta, en escenas y tras llevar otro aspecto | Corregido | En el juego: tras cambiar de aspecto y de ropa. En una escena, simulado: por ver |
| Espadas rojas que faltan tras una escena | Corregido, por ver | Esperaban de 8 a 18 s, hasta que caminaba. Ahora, un segundo. Simulado con los tiempos de una sesión real |
| Shay con la ropa de Haytham y otros | Nuevo | En el juego: 30 ropas, con su rostro y su pelo. Las de mujer le quedan estrechas. La capucha de Liam, el abrigo del Asesino y los sombreros de soldado se corrigieron después: simulado, y el de Jack Weeks en el juego. En una escena: por ver |
| Se cierra al arrancar con ReShade y el overlay de Ubisoft | Corregido | En el juego. [Detalles](crash-reshade-ubisoft.md) |
| Las barras de salud quedan blancas desde el séptimo trozo (Shay con mejoras, y el Morrigan) | Corregido, por ver | El mod solo pintaba seis. Aún no visto con todas las mejoras |
| El menú debug cambiaba otra opción o perdía pulsaciones | Corregido | Simulado: 292 diagonales, cada ajuste y cada interruptor. El menú en sí, en el juego |
| Tu propio fondo del menú | Nuevo | Simulado en 16:9, 21:9 y 32:9. El nuevo predeterminado, en el juego a 21:9 |
| Steam | Esta compilación aún no se ha jugado ahí | Lleva las mismas partes. El sitio donde dibuja se encontró en los dos `ACC.exe` conocidos |
| Capucha «siempre»: las manos van a ella al abordar | Corregido, por ver | El mod la bajaba un momento en escenas cortas. Si el gesto lo hace el propio juego, aún puede verse |
| El traje templario no sale en Equipamiento | Funciona así | Ocupa el lugar del traje de Asesino de Shay, el que lleva al empezar: ponte ese. Solo en Experimental y en su propio paquete, apagado hasta `Enabled = 1` en `AC-Rogue-Templar-Outfit.ini` |
| `AC5_HoodToggle` o `ACRogue_CrouchToggle` junto a este mod | El launcher avisa | Hacen lo mismo. No probados juntos en el juego |
| Community Rewards Items Unlocked anota un fallo al arrancar | No es nuestro | El juego sigue. El mod ya no lo cuenta como arranque fallido |
| Cierre en `ACC.exe+55Exxx` al cargar | Suele ser la partida | También pasó sin el mod. El launcher repone una copia que funcionó |
| 16:9, 16:10, 32:9, otras gráficas, Windows 10, Switch Pro | Simulado o por ver | Solo jugado a 2560x1080 en Windows 11, con DualSense y mando de Xbox |
| Escalar cualquier cosa, traje templario | Experimental | |
