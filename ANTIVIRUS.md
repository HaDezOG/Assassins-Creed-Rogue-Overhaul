[English](#security) | [Español](#español) | [Rogue Overhaul](README.md)

# Security

What each download carries, what the antivirus engines say about it today, and how to check it yourself. For **2.12.0 R37**. The engines were read on 31 December 2026.

**In short**
- Nexus Mods is for copying by hand: no installer, no program to run. The launcher is only here, on GitHub.
- **`AC-Rogue-Sharp-Textures.asi` is withdrawn for now.** 16 of 65 engines flag it on VirusTotal, and Nexus Mods put its file in quarantine. We have asked them for a manual review. From R36 on, nothing we publish carries it, and the launcher neither installs it nor puts it back. It only made the textures sharper: everything else works the same.
- Don't turn your antivirus off, and don't add exclusions for whole folders.

## What each download carries

| Download | Launcher | Sharp textures | Where |
| --- | --- | --- | --- |
| Standard, Light, Update, Debug menu, Visual only, Ultrawide and FPS, Red swords, Custom backgrounds | No | No | Nexus Mods |
| `Rogue-Overhaul-R37-Manual.zip`, `Rogue-Overhaul-R37-Update.zip` | No | No | GitHub |
| `Rogue-Overhaul-R37-Universal.zip`, `RogueOverhaul-Setup.exe` | Yes | No | GitHub |
| R35 and earlier releases | | **Yes** | GitHub, kept as history. Use R37 |

**Do you already have it?** With the launcher of R36, press **Update**: your copy moves to `_RogueOverhaul_backup`, the launcher tells you, and **Undo last change** brings it back. By hand, delete `AC-Rogue-Sharp-Textures.asi` and its `.ini` from `plugins`. Don't open the launcher of R35 afterwards: that one still installs it.

## What VirusTotal says about each file

| File | Engines that flag it | Which |
| --- | --- | --- |
| `dinput8.dll` | [0 of 68](https://www.virustotal.com/gui/file/c4248c3cf49f2647d15a32d546cd30bfb5f572e5c95c80e62b0389baf8920d68) | |
| `AC-Rogue-Compatibility.asi` | [0 of 70](https://www.virustotal.com/gui/file/b9dd849bd5a1ac01a70f9ab6009c9ae14667101ad462af7b68d45f5ef1c010e2) | |
| `AC-Rogue-Controller.asi`, new in R37 | Not analysed there yet | The one of R36 had [0 of 70](https://www.virustotal.com/gui/file/dcf4b91d2d53ddc9e21ffb6eb854966c5e36dc4a99b367c9d211d990e2362463) |
| `AC.Rogue.PatchFix.asi` | [0 of 69](https://www.virustotal.com/gui/file/805b30615d38486461cc2f7ecee873df91bafa099d2e1b6da4dcb200b226d87f) | |
| `AC-Rogue-Red-Blades.asi` | [0 of 57](https://www.virustotal.com/gui/file/47917279dba28d30edbcd062538c66fb5616e6e216ce77f4bee2c4fabb4a9826) | |
| `AC-Rogue-Templar-Outfit.asi` | [0 of 69](https://www.virustotal.com/gui/file/acfba77b43b5f366f67aa8d8d775a8e7d0a971602d47590dbfd24c7937dcbd9f) | |
| `AC-Rogue-Cheats.asi`, new in R37 | Not analysed there yet | The one of R36 had [1 of 70](https://www.virustotal.com/gui/file/d3374fef9589559701688dfee1b8a22a46dc6f86fd918687a3d4f0986e9038f5), DeepInstinct |
| `AC-Rogue-Menu-Background.asi`, new in R37 | Not analysed there yet | The one of R36 had [1 of 69](https://www.virustotal.com/gui/file/08e7b21666b385b9559e4d386d07a720e289241534afd6af82848e7762cee81d), Microsoft `Wacatac.C!ml` |
| `AC-Rogue-Menu-Pointer.asi` | [1 of 70](https://www.virustotal.com/gui/file/4ecd9de7d1098ca99a7fc3ac80597c32bdf0a09660898ce00705a775b746ea8f) | Bkav Pro |
| **`AC-Rogue-Sharp-Textures.asi`** | **[16 of 65](https://www.virustotal.com/gui/file/0091d635d4bdbf60f0cefe92c1615e61e164008fff78a99d1165d179b05c4a60)** | BitDefender, ESET, Microsoft, Sophos, Symantec and others |
| `RogueOverhaul-Setup.exe`, R37 | Not analysed there yet | It carries no sharp textures |

These numbers change: the same Sharp textures file had 3 of 69 on 29 December. The links show the ones of today. The `!ml` at the end of a Microsoft name means that an automatic model made the decision.

We don't say that these warnings are wrong. That is for each company to answer. What we can give is the source and a way to prove that the files come from it.

## The one withdrawn

`AC-Rogue-Sharp-Textures.asi` comes from one short file, [`nitidez.c`](nitidez.c). When the game starts it waits for Direct3D, changes one entry in its table of functions, and from then on asks for 16x filtering in the textures of the world. It reads its `.ini`, writes its `.log`, and uses only `KERNEL32` and `msvcrt`. It has nothing to connect to the internet with.

Changing a function while a game runs is also what some harmful programs do, and that may be why it is flagged. We don't know it for certain, and we won't disguise the file to make the warnings go away. If the review asks for a change, it will be made in the source, where you can read it. The source stays here so that anybody can review it.

It has not changed since revision 29. The file built from today's source is the same, byte by byte.

## Check the files yourself

**1. That you have ours.** In PowerShell, `Get-FileHash .\plugins\AC-Rogue-Cheats.asi`. The packages of Nexus Mods bring a `SHA256SUMS.txt`, and so does each release of GitHub. Those of R37:

```
3be5e409e18f2936d24bc765f474394467ae771550bad884059ac4e2754d3033  RogueOverhaul-Setup.exe
c4248c3cf49f2647d15a32d546cd30bfb5f572e5c95c80e62b0389baf8920d68  dinput8.dll
1a05726e9b931c3982f6f011901e0b0e5539477ce04fafdcc4004cc16102ee93  AC-Rogue-Cheats.asi
bc1615ff16ea65aba8850e947020b4636fd974ef2487befb7cfa1b25d04ac93a  AC-Rogue-Menu-Background.asi
4ecd9de7d1098ca99a7fc3ac80597c32bdf0a09660898ce00705a775b746ea8f  AC-Rogue-Menu-Pointer.asi
b9dd849bd5a1ac01a70f9ab6009c9ae14667101ad462af7b68d45f5ef1c010e2  AC-Rogue-Compatibility.asi
8a1ad77e1830e7ec247673ad13c497c3fb8f1296f45c9b1f21bbe7fd9887c474  AC-Rogue-Controller.asi
805b30615d38486461cc2f7ecee873df91bafa099d2e1b6da4dcb200b226d87f  AC.Rogue.PatchFix.asi
```

The same fingerprint means that it is the file we published. It doesn't mean, by itself, that a file is safe.

**2. That ours comes from the source.** On Ubuntu 24.04, or WSL:

```sh
sudo apt install gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64 libz-mingw-w64-dev
sh plugins/compila.sh      # debug menu, map and HUD
sh compila.sh /tmp/check   # compatibility, pointer, sharp textures and Templar outfit
sh launcher/compila.sh     # the launcher
```

| File | Source | Gives the same bytes |
| --- | --- | --- |
| `RogueOverhaul-Setup.exe` | [`launcher/`](launcher) | Yes, checked by the [Release](.github/workflows/release.yml) action |
| `AC-Rogue-Cheats.asi` | [`plugins/gen/`](plugins/gen) | Yes |
| `AC-Rogue-Menu-Background.asi` | [`plugins/fondo/`](plugins/fondo) | Yes |
| `AC-Rogue-Compatibility.asi` | [`compat.c`](compat.c) | Yes |
| `AC-Rogue-Menu-Pointer.asi` | [`puntero.c`](puntero.c) | Yes |
| `AC-Rogue-Sharp-Textures.asi`, withdrawn | [`nitidez.c`](nitidez.c) | Yes |
| `AC-Rogue-Templar-Outfit.asi` | [`traje/`](traje) | Yes |
| `AC-Rogue-Controller.asi` | [`mando.c`](mando.c) | Not compared |
| `AC-Rogue-Red-Blades.asi`, only in its own file | [`hojas/hojas.c`](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/blob/v2.11.2/hojas/hojas.c), of 2.11 | Not compared |
| `AC.Rogue.PatchFix.asi` | [PatchFix](https://github.com/playday3008/PatchFix), by PlayDay, with [our change](menus-panoramicos.patch) | Not compared |
| `dinput8.dll` | [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), by ThirteenAG | It is his file, unchanged |

**3. What they do.** None of our plugins connects to the internet, runs commands or starts with Windows. The debug menu listens on a pipe of your own PC, closed to other computers, so that the Rogue Overhaul app can switch its options. The launcher does connect: to GitHub, for new versions, whose SHA-256 it checks before opening them, and to Nexus Mods, for the main picture of the mods in its list.

## If your antivirus takes a file away

1. Leave it there while you look. The game and the other parts work without it.
2. See which file it was, in the history of your antivirus. If it is `AC-Rogue-Sharp-Textures.asi`, leave it out: it is withdrawn.
3. If it is another one, compare its fingerprint with the list. If it is different, delete it and download it again from Nexus Mods or from here.
4. If it is the same and you want the maker of your antivirus to look at it, send it to them: [Microsoft](https://www.microsoft.com/wdsi/filesubmission) and the others have a page for it. Then [tell us](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) which antivirus and which name it gave.

Whether to use a file is always your decision. The launcher never adds exclusions or changes your antivirus.

---

## Español

Qué lleva cada descarga, qué dicen hoy los antivirus y cómo comprobarlo por tu cuenta. Para la **2.12.0 R37**. Los motores se consultaron el 31 de diciembre de 2026.

**En corto**
- Nexus Mods es para copiar a mano: sin instalador ni programas que abrir. El launcher está solo aquí, en GitHub.
- **`AC-Rogue-Sharp-Textures.asi` está retirado por ahora.** En VirusTotal lo marcan 16 de 65 motores, y Nexus Mods puso su archivo en cuarentena. Les hemos pedido una revisión manual. Desde la R36, nada de lo que publicamos lo lleva, y el launcher ni lo instala ni lo repone. Solo hacía más nítidas las texturas: lo demás funciona igual.
- No apagues tu antivirus ni añadas exclusiones de carpetas enteras.

### Qué lleva cada descarga

| Descarga | Launcher | Texturas nítidas | Dónde |
| --- | --- | --- | --- |
| Standard, Light, Update, Debug menu, Visual only, Ultrawide and FPS, Red swords, Custom backgrounds | No | No | Nexus Mods |
| `Rogue-Overhaul-R37-Manual.zip`, `Rogue-Overhaul-R37-Update.zip` | No | No | GitHub |
| `Rogue-Overhaul-R37-Universal.zip`, `RogueOverhaul-Setup.exe` | Sí | No | GitHub |
| R35 y anteriores | | **Sí** | GitHub, como historial. Usa la R37 |

**¿Ya lo tienes?** Con el launcher de la R36, pulsa **Actualizar**: tu copia pasa a `_RogueOverhaul_backup`, el launcher te lo dice y **Deshacer último cambio** la devuelve. A mano, borra `AC-Rogue-Sharp-Textures.asi` y su `.ini` de `plugins`. Después no abras el launcher de la R35: ese todavía lo instala.

Lo que dice VirusTotal de cada archivo está en [la tabla de arriba](#what-virustotal-says-about-each-file). Los números cambian: las texturas nítidas tenían 3 de 69 el 29 de diciembre. No decimos que esos avisos sean un error: eso le toca responderlo a cada empresa. Lo que damos es el código y la forma de comprobar que los archivos salen de él.

### El que está retirado

`AC-Rogue-Sharp-Textures.asi` sale de un solo archivo corto, [`nitidez.c`](nitidez.c). Al abrir el juego espera a Direct3D, cambia una entrada de su tabla de funciones y desde entonces pide filtrado 16x en las texturas del mundo. Lee su `.ini`, escribe su `.log` y solo usa `KERNEL32` y `msvcrt`. No tiene con qué conectarse a internet.

Cambiar una función con el juego abierto también lo hacen algunos programas dañinos, y puede que lo marquen por eso. No lo sabemos con certeza, y no vamos a disfrazar el archivo para que se callen los avisos. Si la revisión pide un cambio, se hará en el código, donde puedes leerlo. El código sigue aquí para que cualquiera pueda revisarlo. No ha cambiado desde la revisión 29, y lo que se compila hoy es igual byte a byte.

### Compruébalo tú

1. **Que tienes el nuestro.** En PowerShell, `Get-FileHash .\plugins\AC-Rogue-Cheats.asi`, y compara con [la lista](#check-the-files-yourself) o con el `SHA256SUMS.txt` de tu descarga. Que coincida significa que es el archivo que publicamos. Por sí solo no significa que sea seguro.
2. **Que el nuestro sale del código.** Las órdenes y la tabla de arriba dicen de dónde sale cada archivo y cuáles se han comparado.
3. **Qué hacen.** Ninguno de nuestros complementos se conecta a internet, ejecuta comandos ni arranca con Windows. El launcher sí se conecta: a GitHub, para las versiones nuevas, y a Nexus Mods, para la imagen de los mods de su lista.

### Si tu antivirus se lleva un archivo

1. Déjalo donde está mientras miras. El juego y las demás partes funcionan sin él.
2. Mira cuál fue, en el historial de tu antivirus. Si es `AC-Rogue-Sharp-Textures.asi`, déjalo fuera: está retirado.
3. Si es otro, compara su huella con la lista. Si es distinta, bórralo y descárgalo otra vez de Nexus Mods o de aquí.
4. Si es la misma y quieres que lo mire la empresa de tu antivirus, envíaselo: [Microsoft](https://www.microsoft.com/wdsi/filesubmission) y las demás tienen una página para eso. Y [cuéntanos](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/issues) qué antivirus fue y qué nombre le dio.

Usar o no un archivo lo decides siempre tú. El launcher nunca añade exclusiones ni cambia tu antivirus.
