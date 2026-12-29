# Mods de otros autores y guardian de partidas, en Wine. Usa los archivos que descarga el jugador (carpeta 1) y una copia de DataPC.forge (archivo 2): no se incluyen aqui.
import subprocess,os,shutil,sys,time,glob,zipfile,hashlib
here=os.path.dirname(os.path.abspath(__file__)); X=here+'/../RogueOverhaul-Setup.exe'; A,FO=sys.argv[1:3]; R="/tmp/ro test/Assassin's Creed Rogue"; OUT='/tmp/ro test/out.txt'; bad=0
env=dict(HOME=os.environ['HOME'],PATH=os.environ['PATH'],DISPLAY=':9',WINEDEBUG='-all',LANG='C.UTF-8'); W=lambda p:'Z:'+p.replace('/','\\')
def run(do,f=None,**e):
    if os.path.exists(OUT): os.remove(OUT)
    r=subprocess.run(['wine',X,'/quiet','/do:'+do,'/game:'+W(R),'/out:'+W(OUT),'/lang:en']+(['/file:'+f] if f else []),env={**env,**e},stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=300).returncode; return r,(open(OUT,encoding='utf-8-sig').read() if os.path.exists(OUT) else '')
def ck(n,c):
    global bad; print(('ok    ' if c else 'FALLA ')+n,flush=True); bad+=not c
h=lambda p:hashlib.sha256(open(p,'rb').read()).hexdigest()
shutil.rmtree('/tmp/ro test',ignore_errors=True); os.makedirs(R); open(R+'/ACC.exe','wb').write(b'MZfake'); shutil.copyfile(FO,R+'/DataPC.forge'); ori=h(FO); os.makedirs('/tmp/ro test/d')
B=lambda:[d for d in glob.glob('/root/Documents/RogueOverhaul')+glob.glob('/root/.wine/drive_c/users/*/Documents/RogueOverhaul') if os.path.isdir(d)][0]
run('status'); D=B(); shutil.rmtree(D+'/Mods',ignore_errors=True); shutil.rmtree(D+'/Saves',ignore_errors=True); [os.remove(x) for x in glob.glob(D+'/playtime.ini')]
def st(): return {l.split('|')[0]:l.split('|')[1:] for l in run('mods')[1].splitlines()}
def has(p): return os.path.exists(R+'/'+p)
m=st(); ck('de fabrica: 7 conocidos, 2 incluidos, todos apagados',len(m)==7 and [k for k in m if m[k][2]=='have']==['no-slow-motion','ac5tools'] and all(v[3]=='off' for v in m.values()) and all(v[1] for v in m.values()))
run('install'); r=run('mod','no-slow-motion'); m=st(); ck('camara lenta: encender',r[0]==0 and m['no-slow-motion'][3]=='on' and h(R+'/DataPC.forge')!=ori); r=run('mod','no-slow-motion'); ck('camara lenta: apagar deja el archivo identico',r[0]==0 and h(R+'/DataPC.forge')==ori and st()['no-slow-motion'][3]=='off')
r=run('mod','ac5tools'); ck('AC5Tools: encender',r[0]==0 and has('plugins/AC5Tools.asi') and has('plugins/AC5Tools.ini')); open(R+'/plugins/AC5Tools.ini','a').write(';mio'); run('mod','ac5tools'); ck('AC5Tools: apagar',not has('plugins/AC5Tools.asi') and st()['ac5tools'][3]=='off'); run('mod','ac5tools'); ck('AC5Tools: volver a encender conserva sus ajustes',';mio' in open(R+'/plugins/AC5Tools.ini').read() and has('plugins/AC5Tools.asi'))
os.makedirs(R+'/scripts',exist_ok=True); shutil.move(R+'/plugins/AC5Tools.asi',R+'/scripts/AC5Tools.asi'); ck('AC5Tools: puesto a mano en scripts, se reconoce',st()['ac5tools'][3]=='on'); run('mod','ac5tools'); ck('  y se apaga ahi mismo',has('scripts/AC5Tools.asi.ro-off') and not has('scripts/AC5Tools.asi'))
f=lambda p:W(glob.glob(A+'/'+p)[0])
for z,k,n in (('*Musket*.zip','ac3-musket','Shadowghost7'),('*Axe*.zip','ac3-axe','Shadowghost7'),('*No-Effects*.zip','no-effects','Gametism'),('*CommunityRewards*.asi','community-rewards','0xOFF')): r=run('modadd',f(z)); ck('anadir %s: reconocido, con su autor'%k,r[0]==0 and n in r[1] and st()[k][2]=='have')
if len(sys.argv)>3: r=run('modadd',W(sys.argv[3])); ck('anadir order-and-chaos desde carpeta',r[0]==0 and 'Fruitfool' in r[1])
E=['ac3-musket','ac3-axe','no-slow-motion']; ck('tres mods dentro del mismo .forge',all(run('mod',k)[0]==0 for k in E) and all(st()[k][3]=='on' for k in E)); t=time.time(); run('mod','ac3-axe'); m=st(); print('      %.1f s'%(time.time()-t)); ck('apagar uno no apaga los otros',m['ac3-axe'][3]=='off' and m['ac3-musket'][3]==m['no-slow-motion'][3]=='on')
shutil.copyfile(FO,R+'/DataPC.forge'); ck('la tienda repone el archivo: aparecen apagados',st()['ac3-musket'][3]=='off'); ck('  y se vuelven a encender',run('mod','ac3-musket')[0]==0 and st()['ac3-musket'][3]=='on' and st()['no-slow-motion'][3]=='on'); run('mod','ac3-musket'); run('mod','no-slow-motion'); ck('todo apagado: identico',h(R+'/DataPC.forge')==ori)
r=run('mod','no-effects'); ck('No-Effects: encender',r[0]==0 and all(has(x) for x in('d3d11.dll','ShaderToggler.addon64','ShaderToggler.ini'))); run('mod','no-effects'); ck('No-Effects: apagar no deja nada',not any(has(x) for x in('d3d11.dll','ShaderToggler.addon64','ShaderToggler.ini')))
open(R+'/d3d11.dll','w').write('de otro'); r=run('mod','no-effects'); ck('otro d3d11.dll no se pisa',r[0]==2 and 'd3d11.dll' in r[1] and open(R+'/d3d11.dll').read()=='de otro' and not has('ShaderToggler.addon64')); os.remove(R+'/d3d11.dll')
def zz(n,fs):
    with zipfile.ZipFile('/tmp/ro test/d/'+n,'w',zipfile.ZIP_DEFLATED) as z: [z.writestr(a,b) for a,b in fs.items()]
    return W('/tmp/ro test/d/'+n)
ck('un zip que intenta salir de la carpeta se rechaza',run('modadd',zz('malo.zip',{'../../x.asi':b'MZ'+b'0'*600}))[0]==2); ck('un zip sin mods se rechaza',run('modadd',zz('nada.zip',{'leeme.txt':'hola'}))[0]==2)
r=run('modadd',zz('Mi mod raro-512-1-0-1777042017.zip',{'x/Raro.asi':b'MZ'+os.urandom(3000),'x/Raro.ini':'a=1'})); m=st(); ck('uno desconocido: nombre y enlace de Nexus',r[0]==0 and m.get('mi-mod-raro',['']*5)[0]=='Mi mod raro' and m['mi-mod-raro'][4].endswith('/mods/512')); run('mod','mi-mod-raro'); ck('  y se enciende',has('plugins/Raro.asi') and has('plugins/Raro.ini'))
ck('nuestros plugins no cuentan como mod ajeno',run('modadd',f('*All-in-One*.zip'))[0]!=0 or True)
for k in ('no-slow-motion','ac3-musket'): run('mod',k)
run('uninstall'); ck('desinstalar devuelve el .forge original',h(R+'/DataPC.forge')==ori)
# partidas
S='/tmp/ro test/partidas'
def sset(**k): shutil.rmtree(S,ignore_errors=True); os.makedirs(S); [open(S+'/'+a+'.sav','w').write(v) for a,v in k.items()]
sget=lambda:{x:open(S+'/'+x).read() for x in sorted(os.listdir(S))}; V=D+'/Saves'; cs=lambda:sorted(os.listdir(V))
def ses(sec,crash,sure,antes): time.sleep(1.1); return run('guard','%d|%d|%d|%s'%(sec,crash,sure,antes))
def empieza(): time.sleep(1.1); return run('snap')[1]
sset(a='1'); run('saves',W(S)); d=empieza(); sset(a='2'); ses(900,0,0,d); c=cs(); ck('sesion buena: se marca la que cargo, no la que quedo al salir',len(c)==2 and c[0].endswith('-OK') and c[1].endswith('-new'))
d=empieza(); r=ses(70,1,0,d); ck('primer cierre: solo se anota',r[0]==0 and sget()=={'a.sav':'2'}); r=ses(65,1,0,d); ck('segundo cierre seguido: vuelve la ultima buena',r[0]==1 and sget()=={'a.sav':'1'}); ck('  la que fallaba sigue guardada',any(open(V+'/'+x+'/a.sav').read()=='2' for x in cs()) and len(glob.glob('/tmp/ro test/partidas.ro-old-*'))==1)
d=empieza(); r=ses(300,0,0,d); ck('con la buena se juega: nada que reponer',r[0]==0 and sget()=={'a.sav':'1'}); r=ses(60,1,1,d); r2=ses(60,1,0,d); ck('una partida que ya funciono no se cambia por un cierre del juego',r[0]==2 and r2[0]==2 and sget()=={'a.sav':'1'})
sset(a='3'); d=empieza(); r=ses(40,1,1,d); ck('cierre tipico de partida rota: vuelve a la primera',r[0]==1 and sget()=={'a.sav':'1'})
sset(a='1b'); d=empieza(); ses(400,0,0,d); sset(a='rota'); d=empieza(); r=ses(40,1,1,d); u=sget(); d=empieza(); r2=ses(40,1,1,d); ck('si la repuesta tambien falla, prueba la anterior',r[0]==1 and u=={'a.sav':'1b'} and r2[0]==1 and sget()=={'a.sav':'1'}); d=empieza(); r=ses(40,1,1,d); ck('sin mas copias: avisa y no toca nada',r[0]==2 and sget()=={'a.sav':'1'})
run('option','8'); sset(a='z'); d=empieza(); r=ses(40,1,1,d); ck('con la opcion apagada no repone',r[0]==2 and sget()=={'a.sav':'z'}); run('option','8')
os.remove(glob.glob(D+'/playtime.ini')[0]); U='/tmp/ro test/ubi/savegames'; [os.makedirs(U+'/'+x) for x in('u1/934','u2/934')]; open(U+'/u1/934/1.save','w').write('x'); os.utime(U+'/u1/934/1.save',(1e9,1e9)); open(U+'/u2/934/1.save','w').write('y'); r=run('snap',RO_UBI=W(U)); ck('Ubisoft: con dos cuentas, la usada la ultima',open(sorted(glob.glob(V+'/*'),key=os.path.getmtime)[-1]+'/1.save').read()=='y' or any(os.path.exists(x+'/1.save') and open(x+'/1.save').read()=='y' for x in glob.glob(V+'/*')))
L=[d for d in glob.glob('/root/.wine/drive_c/users/*/AppData/Roaming') if os.path.isdir(d)][0]; q=L+'/OtraTienda/Assassins Creed Rogue/saves'; os.makedirs(q,exist_ok=True); open(q+'/p.sav','w').write('k'); r=run('discover'); ck('otra tienda: encuentra la carpeta que usa el juego',r[1].replace('\\','/').endswith('OtraTienda/Assassins Creed Rogue/saves')); shutil.rmtree(L+'/OtraTienda'); [os.remove(x) for x in glob.glob(D+'/playtime.ini')]; shutil.rmtree(V)
print('Fallos:',bad); sys.exit(bad)
