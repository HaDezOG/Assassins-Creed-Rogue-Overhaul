# foto.sh idioma salida
G="/tmp/ro shot/Assassin's Creed Rogue"
env -i HOME=/root PATH=$PATH DISPLAY=:9 LANG=C.UTF-8 WINEDEBUG=-all wine ../RogueOverhaul-Setup.exe "/game:Z:$(echo "$G"|tr / '\\')" /lang:$1 /do:install >/dev/null 2>&1 &
sleep 8; w=$(DISPLAY=:9 xdotool search --name "Rogue Overhaul" | tail -1); [ -n "$3" ] && eval "$3"; DISPLAY=:9 import -window root "$2"; env -i HOME=/root PATH=$PATH DISPLAY=:9 WINEDEBUG=-all wine taskkill /f /im RogueOverhaul-Setup.exe >/dev/null 2>&1
