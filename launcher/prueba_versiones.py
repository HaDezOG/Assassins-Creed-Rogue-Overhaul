# De cada version publicada a esta, con el launcher publicado de verdad. python3 launcher/prueba_versiones.py carpeta-con-vX-rN.exe
# Instala con el viejo, cambia ajustes como lo haria un jugador, actualiza con el nuevo y mira que lo suyo siga. Wine y un juego de mentira.
import sys,os,re,glob,types
src=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'prueba.py'),encoding='utf-8').read(); i=src.index("\nnew(); a=snap(); ck('vacio"); g={'__file__':os.path.abspath(__file__),'__name__':'x'}; exec(src[:i],g); new,run,put,snap,ck,states,pay,R=(g[k] for k in('new','run','put','snap','ck','states','pay','R')); NUEVO=g['X']
VID=['videos/acr_logo.bik','videos/ubi_logo.bik','videos/abstergo_logo.bik','videos/es/warning_disclaimer.bik']
def lee(t): # {(seccion,clave):valor}
    o={}; s=''
    for l in t.decode('utf-8-sig','replace').splitlines():
        m=re.match(r'\s*\[(.+?)\]',l); k=re.match(r'\s*([^;#\[=][^=]*?)\s*=\s*([^;]*)',l)
        if m: s=m[1].lower()
        elif k: o[(s,k[1].lower())]=k[2].strip()
    return o
def cambia(b,n): # cambia uno de cada n numeros, como quien ajusta cosas
    c=[0]
    def f(m):
        c[0]+=1; v=int(m[2]); return m[1]+str(v-1 if v else 1).encode() if c[0]%n==0 else m[0]
    return re.sub(rb'(?m)^(\s*[A-Za-z][\w ]*=\s*)(\d+)(?=\s*(?:;|\r?$))',f,b)
for x in sorted(glob.glob(sys.argv[1]+'/v*.exe'),key=lambda p:int(re.search(r'-r(\d+)',p)[1])):
    v=re.search(r'v([\d.]+-r\d+)',x)[1]; new(); [put(q,q) for q in VID]; g['X']=x; r,_=run('install'); a=snap(); hay=[k for k in a if k.endswith('.asi')]; ck(f'{v}: el launcher publicado la instala ({len(hay)} piezas)',r==0 and len(hay)>=4)
    for k in list(a):
        if k.endswith('.ini') and 'Sharp' not in k: put(k,cambia(a[k],3))
    put('plugins/OtroMod.asi',b'MZ de otro'); put('plugins/OtroMod.ini','x=1\n'); put('scripts/ajeno.asi','y'); put('plugins/AC-Rogue-Menu-Background.jpg','mia'); b=snap(); g['X']=NUEVO; s=run('status')[1]; r,m=run('install'); c=snap()
    ck(f'{v}: se actualiza',r==0 and all(c.get('plugins/%s.asi'%q)==pay('plugins/%s.asi'%q) for q in g['ASI']))
    per=[]
    for k in b:
        if k.endswith('.ini') and k in c and k.startswith('plugins/A'):
            p,q=lee(b[k]),lee(c[k]); per+=[(k.split('/')[-1],*z,p[z],q.get(z)) for z in p if z in q and p[z]!=q[z]]
    ck(f'{v}: conserva cada ajuste que existe en las dos',not per) or (per and print('      ',per[:6])); ck(f'{v}: lo de otros y la imagen propia, intactos',all(c.get(k)==b[k] for k in('plugins/OtroMod.asi','plugins/OtroMod.ini','scripts/ajeno.asi','plugins/AC-Rogue-Menu-Background.jpg','ACC.exe'))); ck(f'{v}: sin Sharp Textures ni el puntero, que estaba',not any('Sharp' in k or 'Menu-Pointer' in k for k in c) and 'plugins/AC-Rogue-Menu-Pointer.asi' in b and 'menu pointer is temporarily' in m and len(glob.glob(R+'/_RogueOverhaul_backup/*/plugins/AC-Rogue-Menu-Pointer.asi.bak'))==1)
    d=snap(); run('install'); ck(f'{v}: repetir no cambia nada',snap()==d); put('plugins/AC-Rogue-Cheats.asi','roto'); r,_=run('repair'); ck(f'{v}: reparar la arregla y guarda los ajustes',r==0 and snap()==d)
    for _ in range(6):
        if snap()==b: break
        run('undo')
    e=snap(); ck(f'{v}: deshacer vuelve a la de antes',{k:z for k,z in e.items() if k.endswith(('.asi','.dll'))}=={k:z for k,z in b.items() if k.endswith(('.asi','.dll'))} or e==b) ; run('install'); run('uninstall'); f=snap(); ck(f'{v}: desinstalar devuelve los videos del juego',all(f.get(q)==q.encode() for q in VID) and not any('.ro-off' in k for k in f)); ck(f'{v}: desinstalar deja lo ajeno y el juego',all(f.get(k)==b[k] for k in('plugins/OtroMod.asi','plugins/OtroMod.ini','scripts/ajeno.asi','ACC.exe')) and not any(k.endswith('.asi') and 'AC-Rogue' in k for k in f))
print('Fallos:',g['bad']); sys.exit(g['bad'])
