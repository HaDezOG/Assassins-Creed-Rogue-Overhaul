#!/usr/bin/env python3
"""Refuses a build that keeps addresses of a single version of the game: they crash the others. sinfijas.py plugin.asi"""
import sys,re,subprocess
d=subprocess.run(['x86_64-w64-mingw32-objdump','-d',sys.argv[1]],capture_output=True,text=True).stdout
m=sorted(set(x for x in re.findall(r'0x14[0-9a-f]{7}\b',d) if 0x140001000<=int(x,16)<0x146000000 and x not in('0x142350fff','0x142351000')))
print('fixed addresses:',m or 'none'); sys.exit(bool(m))
