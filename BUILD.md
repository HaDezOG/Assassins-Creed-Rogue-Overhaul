[Rogue Overhaul](README.md)

# Building it

On Ubuntu 24.04, or WSL. The same source gives the same files, byte by byte.

```sh
sudo apt install gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64 libz-mingw-w64-dev
sh plugins/compila.sh      # debug menu, map and HUD -> payload/plugins
sh compila.sh /tmp/check   # protection of the start, pointer, textures and controller
sh launcher/compila.sh     # RogueOverhaul-Setup.exe, with everything in payload inside
```

Build the plugins first: the launcher carries them inside. The SHA-256 of each file of the release is in [ANTIVIRUS.md](ANTIVIRUS.md).

| File | What it does | Source |
| --- | --- | --- |
| `dinput8.dll` | Loads the plugins. [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), by ThirteenAG, as he publishes it | |
| `AC-Rogue-Compatibility.asi` | Protects the start when Direct3D refuses a picture | `compat.c` |
| `AC-Rogue-Cheats.asi` | Debug menu, crouching, whistle, hood, clothes | `plugins/gen/` |
| `AC-Rogue-Menu-Background.asi` | Map, HUD and menus | `plugins/fondo/` |
| `AC-Rogue-Menu-Pointer.asi` | Pointer of the menus. Withdrawn for now: it is in no package | `puntero.c` |
| `AC-Rogue-Sharp-Textures.asi` | 16x filtering. Withdrawn for now: it is in no package | `nitidez.c` |
| `AC-Rogue-Controller.asi` | DualSense and DualShock 4 read directly, buttons and sticks to taste, and a controller that reconnects | `mando.cpp`, `mando/` (until revision 36, `mando.c`) |
| `AC.Rogue.PatchFix.asi` | Widescreen and frame rate. [PatchFix](https://github.com/playday3008/PatchFix), by PlayDay | `menus-panoramicos.patch` |

The launcher carries the part of [libwebp](https://github.com/webmproject/libwebp) that opens pictures, in `launcher/webp`.

**Tests.** `launcher/prueba.py`, `prueba_partida.py`, `prueba_mando.py` and `prueba_imagen.py` run the launcher on Wine with a stand-in game. The `*_prueba.c` files of `plugins` test the logic without the game. They don't replace playing.

**Packages.** `python3 paquetes/oficiales.py out-folder`.
