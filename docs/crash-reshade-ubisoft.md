# The game closed on starting: ReShade and the Ubisoft overlay

[English](#english) | [Español](#español) | [Rogue Overhaul](../README.md)

## English

**Seen in the game, 29 December 2026.** `ACC.exe` of 54ed8f46 (67,873,496 bytes, SHA-256 `77e778d7…eecc80`), Ubisoft Connect, ReShade as `d3d11.dll`, revision 31.

| | |
| --- | --- |
| What the player sees | The icon shows for an instant and the game is gone. No message |
| What Windows writes | `0xC0000005`, module `unknown`, offset `0` |
| What the dump says | A call to address 0 from `overlay64.dll+30d0c`, inside a `CreateSwapChain` that came from our menu, on a factory that carried a table of functions copied by our menu |
| Status | Reproduced on our PC, and corrected in revision 32 |

**Why.** To draw the menu, the mod changed the table of functions of the DXGI factory of the game. With ReShade and the Ubisoft overlay both in between, the overlay got that object and called an empty address. What the overlay does inside is not public, so the last step (why it finds nothing there) is a deduction. That our change was in the way is not: without it, the game starts.

**What revision 32 does.** It no longer touches the factory. It waits for the game to make its picture and takes it from where the game keeps it. While the game shows each picture, that object gets its own table back, so other tools find it as they left it.

**Checked**

| Test | Where | Result |
| --- | --- | --- |
| Start with ReShade, the Ubisoft overlay, AC5Tools and Community Rewards on | In the game | Starts, the menu opens, closes normally |
| The same without ReShade, revision 31 | In the game | Worked before too |
| The place is found in both known versions of `ACC.exe` | On the files | Yes, once in each |
| An overlay that only accepts its own objects, and a menu that comes later | Simulated, Wine | 100 of 100 pictures |

**Not known.** Other players reported a close on starting. One of them, with this same `ACC.exe`, has the same marks: `unknown`, offset `0`, seven seconds, and a `dxgi.dll` that is not of the game. That points to the same cause, but it is not proved until they try revision 32. An earlier close of theirs, at `ACC.exe+6DECB2` with 2.11.3, was in another place.

**Three `ACC.exe`?** Ubisoft Connect opens the game, the game closes itself in two or three seconds with code `0x2A`, and Ubisoft opens it again. It is normal. The launcher now lists each one apart.

---

## Español

**Visto en el juego, 29 de diciembre de 2026.** `ACC.exe` del 54ed8f46 (67.873.496 bytes, SHA-256 `77e778d7…eecc80`), Ubisoft Connect, ReShade como `d3d11.dll`, revisión 31.

| | |
| --- | --- |
| Lo que ve el jugador | El icono aparece un instante y el juego desaparece. Sin mensaje |
| Lo que anota Windows | `0xC0000005`, módulo `unknown`, offset `0` |
| Lo que dice el volcado | Una llamada a la dirección 0 desde `overlay64.dll+30d0c`, dentro de un `CreateSwapChain` que venía de nuestro menú, sobre una fábrica que llevaba una tabla de funciones copiada por nuestro menú |
| Estado | Reproducido en nuestro PC y corregido en la revisión 32 |

**Por qué.** Para dibujar el menú, el mod cambiaba la tabla de funciones de la fábrica DXGI del juego. Con ReShade y el overlay de Ubisoft en medio, el overlay recibía ese objeto y llamaba a una dirección vacía. Lo que hace el overlay por dentro no es público, así que el último paso (por qué no encuentra nada ahí) es una deducción. Que nuestro cambio estorbaba no lo es: sin él, el juego arranca.

**Qué hace la revisión 32.** Ya no toca la fábrica. Espera a que el juego cree su imagen y la toma de donde el juego la guarda. Mientras el juego muestra cada imagen, ese objeto recupera su propia tabla, y las demás herramientas lo encuentran como lo dejaron.

**Comprobado**

| Prueba | Dónde | Resultado |
| --- | --- | --- |
| Arrancar con ReShade, el overlay de Ubisoft, AC5Tools y Community Rewards | En el juego | Arranca, el menú se abre y cierra normal |
| Lo mismo sin ReShade, revisión 31 | En el juego | Ya funcionaba |
| El sitio se encuentra en las dos versiones conocidas de `ACC.exe` | Sobre los archivos | Sí, una vez en cada una |
| Un overlay que solo acepta sus objetos, y un menú que llega después | Simulado, Wine | 100 de 100 imágenes |

**Lo que no se sabe.** Otros jugadores contaron un cierre al arrancar. Uno, con este mismo `ACC.exe`, tiene las mismas señales: `unknown`, offset `0`, siete segundos y un `dxgi.dll` que no es del juego. Apunta a la misma causa, pero no queda probado hasta que use la revisión 32. Un cierre suyo anterior, en `ACC.exe+6DECB2` con la 2.11.3, era en otro sitio.

**¿Tres `ACC.exe`?** Ubisoft Connect abre el juego, el juego se cierra solo a los dos o tres segundos con código `0x2A`, y Ubisoft lo abre otra vez. Es normal. El launcher ahora los anota por separado.
