# Lo que puede salir mal al actualizar: archivo bloqueado, disco lleno, corte a la mitad, instalacion danada, ajustes viejos. python3 launcher/prueba_fallos.py (Wine, root para el disco pequeno)
import os,sys,subprocess,time,shutil,signal
src=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'prueba.py'),encoding='utf-8').read(); i=src.index("\nnew(); a=snap(); ck('vacio"); g={'__file__':os.path.abspath(__file__),'__name__':'x'}; exec(src[:i],g)
new,run,put,snap,ck,states,pay,R,W,env,TODO,X,ASI=(g[k] for k in('new','run','put','snap','ck','states','pay','R','W','env','TODO','X','ASI'))
T='/tmp/ro fallos'; os.makedirs(T,exist_ok=True)
open(T+'/b.c','w').write('#include <windows.h>\nint main(int c,char**v){HANDLE h=CreateFileA(v[1],GENERIC_READ|GENERIC_WRITE,0,0,OPEN_EXISTING,0,0);if(h==INVALID_HANDLE_VALUE)return 1;CloseHandle(CreateFileA(v[2],GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0));Sleep(atoi(v[3]));return 0;}\n')
subprocess.run(['x86_64-w64-mingw32-gcc','-w','-O1',T+'/b.c','-o',T+'/b.exe'],check=True)
vieja=lambda:([put('plugins/%s.asi'%q,'MZ vieja '+q) for q in ASI],put('plugins/AC-Rogue-Cheats.ini','[Menu]\nKey=120\n'),put('plugins/OtroMod.asi','ajeno'))
limpio=lambda s:{k:v for k,v in s.items() if not k.endswith('.ro-new')}
# bloqueado por otro programa
new(); vieja(); a=snap(); M=T+'/listo'; os.path.exists(M) and os.remove(M); p=subprocess.Popen(['wine',T+'/b.exe',W(R+'/plugins/AC-Rogue-Menu-Background.asi'),W(M),'25000'],env=env)
for _ in range(60):
    if os.path.exists(M): break
    time.sleep(.25)
r,m=run('install'); b=snap(); ck('bloqueado: no deja el mod a medias',os.path.exists(M) and (b==a if r else states()==TODO)); print('      codigo',r,m[:110].replace('\n',' ')); p.wait(); r,_=run('install'); ck('bloqueado: al soltarlo, se actualiza',r==0 and states()==TODO and snap()['plugins/OtroMod.asi']==b'ajeno')
# disco lleno
new(); D=os.path.dirname(R); D2=T+'/disco'; os.makedirs(D2,exist_ok=True)
if subprocess.run(['mount','-t','tmpfs','-o','size=9m','tmpfs',R]).returncode==0:
    try:
        put('ACC.exe',b'MZfake'); put('DataPC_RiverValley.forge',b'x'); vieja(); a=snap(); r,m=run('install'); ck('disco lleno: lo dice y todo sigue como estaba',r!=0 and snap()==a); print('      codigo',r,m[:110].replace('\n',' '))
        subprocess.run(['mount','-o','remount,size=200m',R],check=True); r,_=run('install'); ck('disco lleno: con sitio, se actualiza',r==0 and states()==TODO)
    finally: subprocess.run(['umount',R])
else: print('      disco lleno: aqui no se puede montar')
# corte a la mitad: se mata el launcher en varios momentos
malos=[]; cortes=[]
def espera(p,n): # hasta que ha tocado n archivos
    t=time.time()
    while time.time()-t<20 and p.poll() is None:
        try:
            if sum(os.path.exists(R+'/'+q) and open(R+'/'+q,'rb').read(12)!=a.get(q,b'')[:12] for q in PZ)>=n: return
        except OSError: return # se esta cambiando justo ahora: buen momento
PZ=['dinput8.dll']+['plugins/%s.asi'%q for q in ASI]+['plugins/Backgrounds/Templar-Crimson.jpg']
for ms in (1,1,2,3,4,5,6,7):
    new(); vieja(); a=snap(); p=subprocess.Popen(['wine',X,'/quiet','/do:install','/game:'+W(R),'/lang:en'],env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL); espera(p,ms); subprocess.run(['pkill','-9','-f','RogueOverhaul-Setup.exe']); p.wait(); time.sleep(.5); medio=snap()
    cortes.append('sin empezar' if medio==a else 'a medias' if states()!=TODO else 'ya acabado')
    r,m=run('install'); s=snap(); ok=r==0 and states()==TODO and s['plugins/OtroMod.asi']==b'ajeno' and b'Key=120' in s['plugins/AC-Rogue-Cheats.ini'].replace(b' ',b'') and not any(k.endswith('.ro-new') for k in s); ok or malos.append((ms,r,m[:80],[k for k in s if '.ro-' in k]))
ck('corte a la mitad: volver a actualizar lo deja entero, 8 momentos',not malos); print('      ',', '.join(cortes)); malos and print('      ',malos)
# instalacion danada
new(); run('install'); ok=snap(); put('plugins/AC-Rogue-Cheats.asi',ok['plugins/AC-Rogue-Cheats.asi'][:5000]); put('dinput8.dll',b''); os.remove(R+'/plugins/AC-Rogue-Controller.asi'); ck('danada: la ve',states()!=TODO); r,_=run('repair'); ck('danada: truncada, vacia y borrada vuelven',r==0 and snap()==ok); s=snap(); print('      ',[(k,len(s.get(k,b'')),len(ok.get(k,b''))) for k in {*s,*ok} if s.get(k)!=ok.get(k)])
put('dinput8.dll',ok['dinput8.dll'][:400000]); run('repair'); ck('danada: el cargador cortado tambien, sin guardarlo como ajeno',snap()==ok); put('plugins/AC-Rogue-Cheats.ini','[Menu\nKey==\n\x00\xff basura'); r,_=run('install'); ck('ajustes ilegibles: no impiden actualizar',r==0 and states()==TODO)
print('Fallos:',g['bad']); sys.exit(g['bad'])
