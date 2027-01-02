#!/bin/sh
# Ubuntu: apt install g++-mingw-w64-x86-64. Mismo codigo, mismo archivo.
set -e; cd "$(dirname "$0")"; export SOURCE_DATE_EPOCH=1798484400
O=../RogueOverhaul-Setup.exe
x86_64-w64-mingw32-windres -c 65001 app.rc -O coff -o app.res
x86_64-w64-mingw32-gcc -O2 -DNDEBUG -DWEBP_REDUCE_CSP -Iwebp -c webp/src/dec/*.c webp/src/dsp/*.c webp/src/utils/*.c # libwebp 1.5.0, only what opens a picture
x86_64-w64-mingw32-g++-win32 -std=c++17 -O2 -s -static -municode -mwindows -Wall -Wno-misleading-indentation -Wno-unknown-pragmas instalador.cpp app.res *.o -o $O -lgdiplus -lwindowscodecs -lcomctl32 -lshlwapi -lole32 -luuid -lbcrypt -lwinhttp -lgdi32 -lshell32 -lhid -lcfgmgr32 -Wl,--no-insert-timestamp,--dynamicbase,--nxcompat,--high-entropy-va
rm app.res *.o; sha256sum $O
