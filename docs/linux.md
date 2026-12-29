[Español](#español) | [Back](../README.md)

# Linux and Steam Deck

The mod is made for Windows, and it is tested on Linux only through Wine with a stand-in game folder. **It has not been played there yet**: if you try it, tell us how it went.

1. In Steam, choose Proton for the game and open it once, then close it.
2. Install [protontricks](https://github.com/Matoking/protontricks) and run the installer inside the same Proton folder. Press **Install**, choosing the folder with `ACC.exe`:

```sh
protontricks-launch --appid 311560 RogueOverhaul-Setup.exe
```

3. The installer tells Wine to use the `dinput8.dll` of the mod, only for `ACC.exe`. If the menu does not open in the game, put this in the launch options of Steam:

```
WINEDLLOVERRIDES="dinput8=n,b" %command%
```

`.rar` and `.7z` mods need the `tar.exe` of Windows 10 or 11. On Linux, add the `.zip` or the unpacked folder.

## Español

El mod está hecho para Windows, y en Linux solo se ha probado con Wine y una carpeta de juego de mentira. **Todavía no se ha jugado ahí**: si lo pruebas, cuéntanos cómo fue.

1. En Steam, elige Proton para el juego, ábrelo una vez y ciérralo.
2. Instala [protontricks](https://github.com/Matoking/protontricks) y abre el instalador dentro de la misma carpeta de Proton, con la primera orden de arriba. Pulsa **Instalar** y elige la carpeta de `ACC.exe`.
3. El instalador le dice a Wine que use el `dinput8.dll` del mod, solo para `ACC.exe`. Si el menú no abre en el juego, pon la segunda línea de arriba en las opciones de lanzamiento de Steam.

Los mods en `.rar` y `.7z` necesitan el `tar.exe` de Windows 10 u 11. En Linux, añade el `.zip` o la carpeta descomprimida.
