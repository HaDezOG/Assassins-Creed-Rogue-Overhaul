[English](#trojanwin32wacatacbml-what-it-is-and-how-to-check-the-files) | [Español](#español) | [Rogue Overhaul](README.md)

# "Trojan:Win32/Wacatac.B!ml": what it is and how to check the files

Windows Defender can flag some plugins of Rogue Overhaul, most often `AC-Rogue-Red-Blades.asi` and `AC-Rogue-Menu-Background.asi`. The `!ml` at the end means that no known virus was matched: it is the guess of an automatic model. These files look unusual to it because they are small, not signed, new, and they do what every mod of this kind does: load inside the game and change what it draws.

What the plugins do **not** do: connect to the internet, run commands, start with Windows, or touch anything outside the game. The two above only use `KERNEL32`, `USER32` and `msvcrt`; none of the plugins loads a network library. The debug menu listens on a pipe of your own PC, closed to other computers, so that the Rogue Overhaul app can switch the cheats. You don't have to take our word for it.

## Check it yourself

**1. Read the source.** Each plugin is one or a few files of C:

| File | Source |
| --- | --- |
| `RogueOverhaul-Setup.exe` | [`launcher/`](launcher) |
| `AC-Rogue-Menu-Background.asi` | [`plugins/fondo/`](plugins/fondo) |
| `AC-Rogue-Menu-Pointer.asi` | [`puntero.c`](puntero.c) |
| `AC-Rogue-Templar-Outfit.asi` | [`traje/`](traje) |
| `AC-Rogue-Sharp-Textures.asi` | [`nitidez.c`](nitidez.c) |
| `AC-Rogue-Cheats.asi` | [`plugins/gen/`](plugins/gen) |

**2. Build it and compare.** Since 2.11.0 the same source gives the same file, byte by byte. On Ubuntu 24.04:

```
sudo apt install gcc-mingw-w64-x86-64 libz-mingw-w64-dev
sh compila.sh /tmp/check
```

The debug menu and the map are built with `sh plugins/compila.sh`, and the launcher with `sh launcher/compila.sh`. They have to give these (2.11.6, revision 32):

```
a161cc6d91e50f244a550c38cb327ed4d09999134003311e90f77e4ee038bccc  RogueOverhaul-Setup.exe
5a714015face7c50aeb9a59c1b89da23cbc9f13eec0c87f376488adc068b6d0f  AC-Rogue-Cheats.asi
871ff02775556536704ada2e56f6f404591a2d4007933f355e633a5f04e365ac  AC-Rogue-Menu-Background.asi
4ecd9de7d1098ca99a7fc3ac80597c32bdf0a09660898ce00705a775b746ea8f  AC-Rogue-Menu-Pointer.asi
0091d635d4bdbf60f0cefe92c1615e61e164008fff78a99d1165d179b05c4a60  AC-Rogue-Sharp-Textures.asi
```

The launcher connects to GitHub, to ask whether there is a new version, and checks the SHA-256 that GitHub gives before opening it. It also asks Nexus Mods for the main picture of the mods in the list, and sends only their numbers. It also carries AC5Tools, by 45hgv43whgf, as its author published it: `3e75be8eda15252a6dd2328faa2c5b5637cc811b87b1ff3c18f391c66d9e943b`. It is off until you switch it on.

The last two come out of `sh compila.sh /tmp/check`.

**What VirusTotal said on 29 December 2026.** Revision 28 of the installer was flagged by [6 of 70 engines](https://www.virustotal.com/gui/file/c30d39756b05e41d563cf5cb7c2354b2888e2d8c043fd7361f53295a9db5eff7). Looking at each part on its own, the warnings came from two small old plugins. Revision 29 builds them again, cleaner, from the source you can read here:

| Plugin | Before | Now | What changed |
| --- | --- | --- | --- |
| Sharp textures | [10 of 70](https://www.virustotal.com/gui/file/90a927772f5ae39edfd7c0929dd32700fca86d88e7d8cd4888075aa0f1641549) | [3 of 69](https://www.virustotal.com/gui/file/0091d635d4bdbf60f0cefe92c1615e61e164008fff78a99d1165d179b05c4a60) | It exported 20 KB of Direct3D names by mistake, and did not say who made it or its version |
| Menu pointer | [5 of 70](https://www.virustotal.com/gui/file/bac634fdea348df1fb1550575321b1a2c8f5f0d6121684a7b5612593171edc1f) | [1 of 70](https://www.virustotal.com/gui/file/4ecd9de7d1098ca99a7fc3ac80597c32bdf0a09660898ce00705a775b746ea8f) | Test code of ours taken out, and its memory is no longer writable once it runs |
| Controller, PatchFix, `dinput8.dll` | 0 | 0 | The same files |
| Debug menu (`AC-Rogue-Cheats.asi`) | - | [1 of 70](https://www.virustotal.com/gui/file/8e86c6feaf409740527fac17a2cefb80d99c376aee94c3038f9179d45d2b56ac) | New in this revision; only DeepInstinct, an automatic model |
| Templar outfit | - | [0 of 69](https://www.virustotal.com/gui/file/acfba77b43b5f366f67aa8d8d775a8e7d0a971602d47590dbfd24c7937dcbd9f) | The same file |

AC5Tools, by its own author, has [3 of 65](https://www.virustotal.com/gui/file/3e75be8eda15252a6dd2328faa2c5b5637cc811b87b1ff3c18f391c66d9e943b). Some warnings are left, from ESET, Microsoft and Symantec among others, with generic names. Nothing is hidden or packed to avoid them: the way to clear them is to send the file to each of them for review.

**The download to copy by hand.** `Rogue-Overhaul-All-in-One` carries the same plugins without the installer, AC5Tools or the sharp textures, which have their own file. Nexus Mods scanned it on 29 December 2026 and lets it be downloaded. The installer is still waiting for its review.

**3. The 2.9.0 and 2.10.0 files.** They carry the date they were built, so they can't come out identical. Built again from [the source of `v2.10.0`](https://github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul/tree/v2.10.0), only 9 bytes change in each: the date (twice) and the checksum that depends on it. All the code is the same.

| File | SHA-256 | VirusTotal, 25 December 2026 |
| --- | --- | --- |
| `AC-Rogue-Red-Blades.asi` | `ffea97dc…20fb374` | [1 of 70](https://www.virustotal.com/gui/file/ffea97dcec2466283d76d4944f36a4d567345484938ec165d9d90699720fb374), only Microsoft |
| `AC-Rogue-Menu-Background.asi` | `c484d688…7f610ee` | [1 of 66](https://www.virustotal.com/gui/file/c484d68895a53e7be71007387aeae75ab32d7bd281d65e72778256eaf7f610ee), only Microsoft |

**4. The files of 2.11.0 and 2.11.1.** On VirusTotal, 25 December 2026, no engine flags the [Menu background](https://www.virustotal.com/gui/file/b0775785cd6b35f14ddaa263bea7aeba61e74b4c590483d9af93ade074587947), and only Microsoft flags the [Red blades](https://www.virustotal.com/gui/file/47917279dba28d30edbcd062538c66fb5616e6e216ce77f4bee2c4fabb4a9826), with the same guess. In 2.11.2 the Menu background and the debug menu are new builds; Microsoft Defender found nothing in them on 26 December 2026.

![VirusTotal: only Microsoft flags the red blades](docs/virustotal.jpg)

The files were sent to Microsoft for review on 25 December 2026, as a wrong detection.

## If Windows Defender takes a file away

1. Open **Windows Security > Virus & threat protection > Protection history**. The launcher offers to open it when it sees that a file is gone.
2. Compare the SHA-256 with the list above. If it is the same, choose **Actions > Restore**. If it is not, delete it and download it again from here.
3. [Send the file to Microsoft](https://www.microsoft.com/wdsi/filesubmission) as a wrong detection: it is what clears it for everybody.

The launcher never adds exclusions or changes your antivirus. That is your decision.

If you are not comfortable with a file, don't run it: every part works without the others.

---

## Español

Windows Defender puede marcar algunos complementos de Rogue Overhaul, sobre todo `AC-Rogue-Red-Blades.asi` y `AC-Rogue-Menu-Background.asi`. El `!ml` del final significa que no coinciden con ningún virus conocido: es la suposición de un modelo automático. Le parecen raros porque son pequeños, nuevos, no están firmados y se cargan dentro de un juego, como todos los mods de este tipo.

Los complementos **no** se conectan a internet, no ejecutan comandos, no arrancan con Windows y no tocan nada fuera del juego. No hace falta que te fíes de mi palabra:

1. **Lee el código.** La tabla de arriba dice qué carpeta corresponde a cada archivo.
2. **Compílalo y compara.** `sh plugins/compila.sh` y `sh launcher/compila.sh` dan los mismos archivos, byte a byte. Los SHA-256 están arriba. Los de texturas nítidas y puntero salen de `sh compila.sh`. El de texturas nítidas de versiones anteriores se compilaba aparte, con la orden de arriba: solo cambian la fecha y su suma, 8 bytes. El 26 de diciembre de 2026 lo marcan 5 de 66 antivirus con nombres genéricos, y Nexus retiene las dos descargas que lo llevan hasta revisarlas.
3. **Míralo en VirusTotal.** El 29 de diciembre de 2026, 6 de 70 motores marcaban el instalador de la revisión 28. Los avisos venían de dos plugins pequeños y antiguos; la 29 los compila de nuevo, más limpios: texturas nítidas baja de 10 a 3 y el puntero de 5 a 1 (tabla de arriba). Los que quedan son nombres genéricos, y no se oculta nada para evitarlos. El 25 de diciembre de 2026, el [mapa y menús](https://www.virustotal.com/gui/file/b0775785cd6b35f14ddaa263bea7aeba61e74b4c590483d9af93ade074587947) de la 2.11.1 no lo marcaba ningún antivirus, y las [espadas rojas](https://www.virustotal.com/gui/file/47917279dba28d30edbcd062538c66fb5616e6e216ce77f4bee2c4fabb4a9826) solo Microsoft. En la 2.11.2 el mapa y el menú de trucos son nuevos: Microsoft Defender no encontró nada en ellos el 26 de diciembre de 2026. Los archivos están enviados a Microsoft para que los revise.

**Si Defender se lleva un archivo:** abre **Seguridad de Windows > Protección contra virus y amenazas > Historial de protección**; el launcher se ofrece a abrirlo cuando ve que falta. Compara su SHA-256 con la lista de arriba: si es el mismo, **Acciones > Restaurar**; si no, bórralo y descárgalo otra vez de aquí. Y [envíalo a Microsoft](https://www.microsoft.com/wdsi/filesubmission) como detección equivocada. El launcher no añade exclusiones ni cambia tu antivirus: eso lo decides tú.

Si no te quedas tranquilo con un archivo, no lo uses: las demás partes funcionan sin él.
