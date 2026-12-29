# Partidas simuladas con un ACC.exe falso, en Wine. No es una prueba dentro del juego.
import subprocess,os,shutil,time,glob,sys
from PIL import Image
here=os.path.dirname(os.path.abspath(__file__)); X=here+'/../RogueOverhaul-Setup.exe'; G="/tmp/ro play/Assassin's Creed Rogue"; bad=0
env=dict(HOME=os.environ['HOME'],PATH=os.environ['PATH'],DISPLAY=':9',WINEDEBUG='-all',LANG='C.UTF-8'); wp=lambda p:'Z:'+p.replace('/','\\')
def ck(n,c):
    global bad; print(('ok    ' if c else 'FALLA ')+n,flush=True); bad+=not c
shutil.rmtree('/tmp/ro play',ignore_errors=True); os.makedirs(G); shutil.copy('/tmp/fake.exe',G+'/ACC.exe'); open(G+'/DataPC.forge','w').close()
subprocess.run(['wine',X,'/quiet','/do:install','/game:'+wp(G)],env=env,capture_output=True)
B=[d for d in glob.glob('/root/Documents/RogueOverhaul')+glob.glob('/root/.wine/drive_c/users/*/Documents/RogueOverhaul')]; [shutil.rmtree(os.path.realpath(b),ignore_errors=True) for b in B]
p=subprocess.Popen(['wine',X,'/game:'+wp(G),'/lang:es'],env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL); time.sleep(6)
def x(*a): return subprocess.run(['xdotool',*a],env=env,capture_output=True,text=True).stdout
w=x('search','--name','Rogue Overhaul').split()[-1]; g=dict(l.split('=') for l in x('getwindowgeometry','--shell',w).split() if '=' in l); x0,y0,W,H=[int(g[k]) for k in('X','Y','WIDTH','HEIGHT')]; print('ventana',W,H)
z=min(W/1240,H/680)
def click(cx,cy): x('mousemove',str(int(x0+cx*z)),str(int(y0+cy*z))); time.sleep(.3); x('click','1')
def shot(n): subprocess.run(['import','-window','root',n],env=env); i=Image.open(n); i.crop((x0,y0,x0+W,y0+H)).save(n)
def base(): return [d for d in glob.glob('/root/Documents/RogueOverhaul')+glob.glob('/root/.wine/drive_c/users/*/Documents/RogueOverhaul') if os.path.isdir(d)][0]
def play(sec,code,safe=False):
    open(G+'/fake.txt','w').write('%d %x'%(sec,code)); click(324+276+12+100 if safe else 324+130,644); time.sleep(sec/2+1); mid=os.path.exists(G+'/dinput8.dll'); shot('/tmp/p_en.png'); time.sleep(sec/2+19); n=sorted(glob.glob(base()+'/Logs/Session-*'),key=os.path.getmtime); return mid,(n[-1] if n else ''),(open(n[-1],encoding='utf-8-sig').read() if n else '')
shot('/tmp/p_0.png'); mid,f,t=play(8,0); ck('partida normal: registro y tiempo','Mod: on' in t and 'Played: 00:00:0' in t and 'CRASH' not in f); print('--    icono en la ventana del juego: Wine no lo permite, comprobar en Windows'); shot('/tmp/p_1.png')
mid,f,t=play(6,0xC0000005); ck('cierre con error: marcado',f.endswith('-CRASH.txt') and '0xC0000005' in t); shot('/tmp/p_2.png')
mid,f,t=play(6,0xC0000005,True); ck('prueba sin mod: el cargador se aparta y vuelve',not mid and os.path.exists(G+'/dinput8.dll') and not os.path.exists(G+'/dinput8.dll.ro-safe') and 'NOMOD-CRASH' in f and 'OFF' in t); shot('/tmp/p_3.png')
ini=open(base()+'/playtime.ini',encoding='utf-16' if open(base()+'/playtime.ini','rb').read(2)==b'\xff\xfe' else 'latin1').read(); print(ini.replace('\n',' ')); ck('suma las tres partidas','Sessions=3' in ini and 15<=int(ini.split('Total=')[1].split()[0])<=30); print(open(base()+'/Logs/sessions.csv').read()); print(open(base()+'/Logs/Setup.log').read())
click(600,500); x('key','F11'); time.sleep(3); subprocess.run(['import','-window','root','/tmp/p_full.png'],env=env)
open('/tmp/sesion.txt','w').write(t); subprocess.run(['wine','taskkill','/f','/im','RogueOverhaul-Setup.exe'],env=env,capture_output=True); print('Fallos:',bad); sys.exit(bad)
