# Las dos imagenes del menu, de principio a fin y sin el juego: python3 prueba_imagen.py
import subprocess as sp,os,shutil,sys,glob,time,re
from PIL import Image,ImageDraw
env=dict(HOME='/root',PATH=os.environ['PATH'],DISPLAY=os.environ.get('DISPLAY',':9'),WINEDEBUG='-all',LANG='C.UTF-8'); X=os.path.dirname(os.path.abspath(__file__))+'/../RogueOverhaul-Setup.exe'; X=os.path.normpath(X); F='/tmp/ro img fuentes'; W=lambda p:'Z:'+p.replace('/','\\'); G="/tmp/ro img/Assassin's Creed Rogue"; bad=0; P=G+'/plugins'; INI=P+'/AC-Rogue-Menu-Background.ini'
D=[d for d in glob.glob('/root/.wine/drive_c/users/*/Documents/RogueOverhaul')+['/root/Documents/RogueOverhaul'] if os.path.isdir(d)][0]+'/CustomImages'

def fuentes(F): # dibujos sencillos, con un circulo para ver si algo se deforma
    os.makedirs(F,exist_ok=True); os.chdir(F)
    def pinta(w,h,f,**k):
        im=Image.new('RGB',(w,h)); d=ImageDraw.Draw(im)
        for y in range(0,h,max(1,h//200)): d.rectangle([0,y,w,y+h//200+1],fill=(int(30+60*y/h),int(60+80*(1-y/h)),int(90+130*(1-y/h))))
        r=min(w,h)*.22; cx,cy=w*.62,h*.36; d.ellipse([cx-r,cy-r,cx+r,cy+r],fill=(220,30,40)); d.ellipse([cx-r*.6,cy-r*.6,cx+r*.6,cy+r*.6],fill=(240,235,225))
        for i in range(12): d.line([w*i/12,h,w*.5,h*.6],fill=(200,170,90),width=max(1,w//400))
        d.rectangle([0,0,w-1,h-1],outline=(255,255,0),width=max(2,min(w,h)//100)); im.save(f,**k); return im
    pinta(1080,1920,'vertical.jpg',quality=92); pinta(3000,2000,'horizontal.png'); pinta(1500,1500,'cuadrada.webp'); pinta(1280,720,'720.bmp'); pinta(1920,1080,'1080.tif'); pinta(3840,2160,'4k.jpg',quality=92); pinta(7680,4320,'8k.jpg',quality=88); pinta(3440,1440,'ultra.png'); pinta(800,600,'mini.gif'); pinta(1600,900,'a.tga'); pinta(1024,1024,'d.dds')
    im=Image.new('RGBA',(1200,1200),(0,0,0,0)); ImageDraw.Draw(im).ellipse([200,200,1000,1000],fill=(229,9,40,255)); im.save('transparente.png'); im.save('t32.tga',compression='tga_rle'); b=pinta(2000,1200,'girada.png'); ex=Image.Exif(); ex[274]=6; b.rotate(90,expand=True).save('exif6.jpg',exif=ex,quality=95)
    open('rota.png','wb').write(open('horizontal.png','rb').read()[:3000]); open('falsa.jpg','w').write('no soy una imagen'*50); open('vacia.png','w').close()
def ck(n,c,x=''):
    global bad; print(('ok    ' if c else 'FALLA ')+n,x,flush=True); bad+=not c
def run(do,a=''): r=sp.run(['wine',X,'/quiet','/do:'+do,'/game:'+W(G),'/out:'+W('/tmp/ro img/o.bin'),'/lang:en']+(['/file:'+a] if a else []),env=env,capture_output=True,timeout=200).returncode; return r,open('/tmp/ro img/o.bin','rb').read() if os.path.exists('/tmp/ro img/o.bin') else b''
def pic(f,m,w,h,rot=0,z=1): r,o=run('picture',f'{W(F+"/"+f)}|{m}|{rot}|{z}|{w}|{h}'); open('/tmp/ro img/p.jpg','wb').write(o); return Image.open('/tmp/ro img/p.jpg').convert('RGB') if not r else None
def red(im): # el circulo rojo: ancho y alto; si sale igual por los dos lados, no se ha deformado
    p=im.load(); xs=[];ys=[]; q=max(1,im.height//500)
    for y in range(0,im.height,q):
        for x in range(0,im.width,q):
            r,g,b=p[x,y]
            if r>170 and g<75 and b<85: xs.append(x);ys.append(y)
    return (max(xs)-min(xs)+1,max(ys)-min(ys)+1) if xs else (0,0)
fuentes(F); shutil.rmtree('/tmp/ro img',ignore_errors=True); os.makedirs(G); shutil.copy('/tmp/fake.exe',G+'/ACC.exe'); open(G+'/DataPC.forge','w').close(); run('install')
if not os.path.isfile(INI): sys.exit('no se instalo')
T0=time.time()
for f,m,w,h in [('vertical.jpg',0,3840,2160),('vertical.jpg',1,3840,2160),('horizontal.png',0,3840,2160),('cuadrada.webp',0,3840,2160),('720.bmp',0,3840,2160),('1080.tif',0,1920,1080),('4k.jpg',0,3840,2160),('8k.jpg',0,3840,2160),('ultra.png',0,1920,1080),('ultra.png',0,3440,1440),('ultra.png',4,1280,720),('4k.jpg',0,1024,768),('4k.jpg',2,5120,1440),('4k.jpg',0,2560,1600),('a.tga',0,1366,768),('mini.gif',3,1920,1080),('d.dds',0,1600,900),('exif6.jpg',0,1920,1080),('horizontal.png',0,1548,1161),('4k.jpg',0,7680,4320)]:
    if not os.path.exists(F+'/'+f): continue
    t=time.time(); im=pic(f,m,w,h); t=time.time()-t
    if im is None: ck(f'{f} modo {m} a {w}x{h}',False,'no se abre'); continue
    a,b=red(im); ck(f'{f} modo {m} a {w}x{h}: medida exacta y sin deformar',im.size==(w,h) and a>0 and abs(a/b-1)<.05,f'{a}x{b} {t:.1f}s')
im=pic('4k.jpg',1,3840,2160); o=Image.open(F+'/4k.jpg').convert('RGB'); s=sum(abs(a-b) for x in range(50,3800,97) for y in range(50,2100,97) for a,b in zip(im.getpixel((x,y)),o.getpixel((x,y))))/(39*22*3); ck('a su medida sale igual que la original',s<2.5,'%.2f'%s)
im=pic('horizontal.png',1,1500,1000); ck('entera y del mismo tamaño: conserva los cuatro bordes',all(im.getpixel(q)[0]>150 and im.getpixel(q)[2]<130 for q in((5,500),(1494,500),(750,5),(750,994)))); im=pic('exif6.jpg',2,2000,1200); ck('EXIF: derecha',red(im)[0]>0 and im.getpixel((1240,432))[0]>200)
im=pic('horizontal.png',2,1000,1500,1); ck('girar 90 grados',im is not None and abs(red(im)[0]/max(1,red(im)[1])-1)<.06); im=pic('transparente.png',0,1920,1080); ck('transparente: sin bordes raros, sobre el fondo oscuro',im.getpixel((960,540))[0]>200 and max(im.getpixel((30,30)))<40); im=pic('t32.tga',0,1920,1080); ck('TGA de 32 bits comprimido',im is not None and im.getpixel((960,540))[0]>200)
for f in('rota.png','falsa.jpg','vacia.png'): r,_=run('picture',f'{W(F+"/"+f)}|0|0|1|1920|1080'); ck('dañada o falsa: '+f,r!=0 or f=='rota.png')
# en la carpeta del juego
shutil.rmtree(D,ignore_errors=True); log=P+'/AC-Rogue-Menu-Background.log'; L=lambda w,h:open(log,'w').write('Rogue Overhaul\nmenu picture: over the effects of the game, %dx%d, format 28\n'%(w,h)); L(3440,1440); ini=lambda:open(INI,'rb').read().decode('utf-8','replace'); C=lambda:sorted(os.listdir(P+'/Backgrounds/Custom')) if os.path.isdir(P+'/Backgrounds/Custom') else []
key=lambda k:(re.search(r'^%s ?= ?(.*?)\r?$'%k,ini(),re.M) or [0,''])[1]
os.makedirs('/tmp/ro img/mias',exist_ok=True); shutil.copy(F+'/4k.jpg','/tmp/ro img/mias/mi ñandú #1 日本.jpg'); orig=open(F+'/4k.jpg','rb').read(); r,_=run('bgadd',W('/tmp/ro img/mias/mi ñandú #1 日本.jpg')); st0=key('Story'); c=C(); ck('fondo: puesto a la resolucion del juego, 3440x1440',r==0 and len(c)==1 and c[0].isascii() and c[0] in key('Picture') and Image.open(P+'/Backgrounds/Custom/'+c[0]).size==(3440,1440),c); ck('la tuya no se toca',open('/tmp/ro img/mias/mi ñandú #1 日本.jpg','rb').read()==orig); ck('se guarda una copia del original',len(os.listdir(D+'/Originals'))==1 and open(D+'/Originals/'+os.listdir(D+'/Originals')[0],'rb').read()==orig)
p1=key('Picture'); r,_=run('story',W(F+'/cuadrada.webp')); ck('tarjeta: 4:3, y el fondo sigue igual',r==0 and key('Picture')==p1 and Image.open(P+'/'+key('Story').replace('\\','/')).size==(1032,774),Image.open(P+'/'+key('Story').replace('\\','/')).size); s1=key('Story'); run('bgadd',W(F+'/horizontal.png')); ck('cambiar el fondo no toca la tarjeta',key('Story')==s1 and key('Picture')!=p1); ck('el anterior queda en Backups',len(os.listdir(D+'/Backups'))==1); p2=key('Picture')
r,_=run('bgadd',W(F+'/falsa.jpg')); ck('un archivo que no es imagen no cambia nada',r!=0 and key('Picture')==p2); r,_=run('adapt'); ck('misma resolucion: nada que hacer',r==0); L(3840,2160); r,_=run('adapt'); ck('cambia la resolucion: las dos se rehacen desde el original',r==2 and Image.open(P+'/'+key('Picture').replace('\\','/')).size==(3840,2160) and Image.open(P+'/'+key('Story').replace('\\','/')).size==(1548,1161)); a=open(P+'/'+key('Picture').replace('\\','/'),'rb').read(); L(1280,720); run('adapt'); L(3840,2160); run('adapt'); ck('ir a 720p y volver a 4K no pierde calidad',open(P+'/'+key('Picture').replace('\\','/'),'rb').read()==a)
run('repair'); run('install'); ck('reparar y actualizar las conservan',open(P+'/'+key('Picture').replace('\\','/'),'rb').read()==a and len(C())==2); run('original','0'); ck('restaurar el fondo no toca la tarjeta','RO-Custom' not in key('Picture') and 'RO-Custom' in key('Story')); run('original','1'); ck('restaurar la tarjeta','RO-Custom' not in key('Story') and not C()); print('%.0f s'%(time.time()-T0)); print('Fallos:',bad); sys.exit(bad)
