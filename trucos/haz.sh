#!/bin/sh
# Portable rebuild of the debug menu from its checked-in fingerprints.
# No game executable is required. Use O=/absolute/path/name.asi to select output.
set -eu
SRC=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(dirname "$SRC")
BUILD="$ROOT/.build-cheats"
mkdir -p "$BUILD"
python3 "$SRC/tools/prepare_existing.py" "$SRC" "$BUILD"
(cd "$SRC" && x86_64-w64-mingw32-windres -I "$SRC" recursos.rc -O coff -o "$BUILD/r.o")
OUT=${O:-"$SRC/AC-Rogue-Cheats.asi"}
x86_64-w64-mingw32-gcc -O2 -s -shared -static -Wl,--no-insert-timestamp,--image-base,0x2c0000000 -I "$SRC" "-DLABDIR=\"${LABDIR:-.}\"" "$@" "$BUILD/trucos.c" "$BUILD/r.o" -o "$OUT" -lgdi32 -ldxguid
case " $* " in *" -DLAB"*) ;; *) python3 "$SRC/tools/sinfijas.py" "$OUT";; esac
