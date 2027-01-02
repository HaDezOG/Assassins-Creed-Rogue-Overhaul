#!/bin/sh
# Builds the small plugins from their source. Same compiler, same bytes: the files have no date inside, so anybody can check them.
# These two are withdrawn for now, while they are reviewed: they are in no package. Built only to check them against their source.
# They have not changed since revision 29, so they keep its version and the same bytes. The version of each file is in MANIFEST.json, inside the packages.
# Compiler of the published files: x86_64-w64-mingw32-gcc 13-win32 (Ubuntu 24.04, package gcc-mingw-w64-x86-64). The debug menu, the map and the launcher have their own: plugins/compila.sh and launcher/compila.sh
set -e; cd "$(dirname "$0")"; S=${1:-.}; V="2.11.4 Revision 29"; N=2,11,4,29
hace() { # source name description extra
  t=$(mktemp -d); printf '1 VERSIONINFO\nFILEVERSION %s\nPRODUCTVERSION %s\nFILEOS 0x4\nFILETYPE 0x2\nBEGIN\nBLOCK "StringFileInfo"\nBEGIN\nBLOCK "040904b0"\nBEGIN\nVALUE "CompanyName","HaDezOG"\nVALUE "FileDescription","%s"\nVALUE "FileVersion","%s"\nVALUE "ProductName","Rogue Overhaul"\nVALUE "LegalCopyright","MIT - github.com/HaDezOG/Assassins-Creed-Rogue-Overhaul"\nVALUE "OriginalFilename","%s"\nEND\nEND\nBLOCK "VarFileInfo"\nBEGIN\nVALUE "Translation",0x409,1200\nEND\nEND\n' $N $N "$3" "$V" "$(basename "$2")" > $t/v.rc
  x86_64-w64-mingw32-windres $t/v.rc -O coff -o $t/v.o; mkdir -p "$S/$(dirname "$2")"; x86_64-w64-mingw32-gcc -O2 -s -shared -static -mwindows -Wl,--exclude-all-symbols,--no-insert-timestamp,--image-base,$5 "$1" $t/v.o $4 -o "$S/$2"; }
hace puntero.c AC-Rogue-Menu-Pointer.asi "Menu pointer for Assassin's Creed Rogue" "" 0x2d0000000
hace nitidez.c AC-Rogue-Sharp-Textures.asi "Sharper textures for Assassin's Creed Rogue" "" 0x2e0000000
V="2.11.8 Revision 35"; N=2,11,8,35
hace compat.c AC-Rogue-Compatibility.asi "Compatibility for Assassin's Creed Rogue" "" 0x2f0000000
(cd traje && x86_64-w64-mingw32-windres traje.rc -O coff -o /tmp/traje-r.o); mkdir -p "$S/traje"; x86_64-w64-mingw32-gcc -O2 -s -shared -static -Wl,--no-insert-timestamp,--image-base,0x2b0000000 traje/traje.c /tmp/traje-r.o -o "$S/traje/AC-Rogue-Templar-Outfit.asi" -lz -lgdi32
cd "$S"; sha256sum AC-Rogue-Compatibility.asi traje/*.asi AC-Rogue-Menu-Pointer.asi AC-Rogue-Sharp-Textures.asi
