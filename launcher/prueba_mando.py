# El launcher solo con un mando, simulado con RO_PAD. En Wine; un mando de verdad hay que probarlo en Windows.
import subprocess,os,shutil,time,sys,glob
from PIL import Image,ImageChops
here=os.path.dirname(os.path.abspath(__file__)); X=here+'/../RogueOverhaul-Setup.exe'; G="/tmp/ro mando/Assassin's Creed Rogue"; PAD='/tmp/pad.txt'; bad=0
env=dict(HOME=os.environ['HOME'],PATH=os.environ['PATH'],DISPLAY=':9',WINEDEBUG='-all',LANG='C.UTF-8',RO_PAD='Z:\\tmp\\pad.txt'); wp=lambda p:'Z:'+p.replace('/','\\')
def ck(n,c):
    global bad; print(('ok    ' if c else 'FALLA ')+n,flush=True); bad+=not c
A,B,XX,Y,L,R,MENU,VIEW,UP,DOWN,LEFT,RIGHT=[1<<i for i in range(12)]; tipo=1
def pon(v): open(PAD+'.n','w').write(str(v|tipo<<16)); os.replace(PAD+'.n',PAD)
def da(v,t=.09): pon(v); time.sleep(t); pon(0); time.sleep(.45)
shutil.rmtree('/tmp/ro mando',ignore_errors=True); os.makedirs(G); shutil.copy('/tmp/fake.exe',G+'/ACC.exe'); open(G+'/DataPC.forge','w').close(); pon(0)
for f in glob.glob('/root/.wine/drive_c/users/*/Documents/RogueOverhaul/playtime.ini')+glob.glob('/root/Documents/RogueOverhaul/playtime.ini'): os.remove(f)
subprocess.run(['wine',X,'/quiet','/do:install','/game:'+wp(G)],env=env,capture_output=True)
def x(*a): return subprocess.run(['xdotool',*a],env=env,capture_output=True,text=True).stdout
def abre(l='es'): subprocess.Popen(['wine',X,'/game:'+wp(G),'/lang:'+l],env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL); time.sleep(6)
def geo(): w=x('search','--name','Rogue Overhaul').split()[-1]; g=dict(l.split('=') for l in x('getwindowgeometry','--shell',w).split() if '=' in l); return [int(g[k]) for k in('X','Y','WIDTH','HEIGHT')]
def foto(n): subprocess.run(['import','-window','root','/tmp/m_%s.png'%n],env=env); i=Image.open('/tmp/m_%s.png'%n).convert('RGB'); a,b,w,h=geo(); i=i.crop((a,b,a+w,b+h)); i.save('/tmp/m_%s.png'%n); return i
def cierra(): subprocess.run(['wine','taskkill','/f','/im','RogueOverhaul-Setup.exe'],env=env,capture_output=True); time.sleep(1)
dif=lambda a,b:a.size!=b.size or ImageChops.difference(a,b).getbbox() is not None
abre(); a=foto('0'); da(DOWN); b=foto('1'); ck('primera pulsacion: salen los botones del mando',dif(a,b)); da(RIGHT); c=foto('2'); ck('derecha: mueve el foco',dif(b,c)); 
da(Y); o=foto('opciones'); ck('Y: opciones',dif(c,o)); da(DOWN); o2=foto('opciones2'); fr=lambda i:i.crop((324,650,470,680)); ck('abajo: se mueve dentro de opciones, y la franja lo dice',dif(o,o2) and dif(fr(o),fr(o2))); da(B); h=foto('vuelve'); ck('B: vuelve a la portada',dif(o2,h))
da(XX); time.sleep(1); d=foto('diag'); ck('X: detectar problemas',dif(h,d)); da(B); v=[]
for i in range(7): da(R); v.append(foto('rb%d'%i))
ck('RB: recorre las seis paginas y vuelve',len({i.tobytes() for i in v})==7)
I=G+'/plugins/AC-Rogue-Controller.ini'; ini=lambda:open(I).read(); ck('el ajuste del mando se instala, y con PlayStation encendido y la vibracion Bluetooth apagada','PlayStation=1' in ini() and 'BluetoothVibration=0' in ini())
for i in range(4): da(R)
k0=foto('mando0'); [da(DOWN) for i in range(5)]; da(A); k1=foto('mando1'); ck('pagina del mando: la zona muerta se escribe en su seccion','[Xbox]' in ini() and 'LeftDeadzone=3' in ini() and dif(k0,k1))
da(UP); da(A); ck('y un boton cambia de sitio','\nA=B' in ini()); [da(DOWN) for i in range(9)]; da(RIGHT); da(A); foto('mando2'); ck('como venia: lo suyo se borra y lo general se queda','LeftDeadzone=3' not in ini() and '\nA=B' not in ini() and 'PlayStation=1' in ini()); da(R); p0=foto('prot0'); cini=lambda:open(G+'/plugins/AC-Rogue-Cheats.ini').read(); da(A); p1=foto('prot1'); ck('pagina de proteccion: misiones se apaga, y se escribe','Missions=0' in cini() and 'Scenes=0' not in cini() and dif(p0,p1)); da(A); ck('y se vuelve a encender','Missions=1' in cini()); [da(DOWN) for i in range(8)]; da(A); foto('prot2'); ck('el mapa, tambien desde aqui','MapProfile=3' in open(G+'/plugins/AC-Rogue-Menu-Background.ini').read().replace(' ','')); da(L); da(B); ck('B: vuelve a la portada desde el mando',(lambda t:not dif(t(foto('vuelve2')),t(h)) and dif(t(k1),t(h)))(lambda i:i.crop((324,16,690,50)))); da(MENU); da(VIEW); time.sleep(1); f=foto('consola'); ck('View: pantalla completa',f.size[0]>a.size[0] and f.size[1]>a.size[1]); cierra()
abre(); da(DOWN); g=foto('consola2'); ck('recuerda el modo consola al volver a abrir',g.size==f.size); tipo=2; da(DOWN); u=foto('ps'); tipo=3; da(DOWN); w_=foto('switch'); z=lambda i:i.crop((740,1030,780,1075)); ck('los dibujos cambian con el mando: Xbox, PlayStation, Switch',len({z(i).tobytes() for i in(g,u,w_)})==3); tipo=1; da(VIEW); cierra()
abre(); da(DOWN); da(MENU); open(G+'/fake.txt','w').write('6 0'); da(A); time.sleep(4); ck('A sobre Iniciar partida: abre el juego','ACC.exe' in subprocess.run(['wine','tasklist'],env=env,capture_output=True,text=True,errors='replace').stdout or bool(x('search','--name','fake'))); p=foto('jugando'); da(Y); q=foto('jugando2'); time.sleep(12); cierra(); pon(0)
print('Fallos:',bad); sys.exit(bad)
