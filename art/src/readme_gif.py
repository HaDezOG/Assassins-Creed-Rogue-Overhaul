"""python3 art/src/readme_gif.py folder   Hood and crouch, out of captures of the game taken one after the other. Only cropped, labelled and joined."""
import sys,os
from PIL import Image,ImageDraw,ImageFont
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','docs'); FD,FT=[os.path.join(os.environ.get('FUENTES','/tmp/fu'),x) for x in('fell.ttf','aleg.ttf')]; F=sys.argv[1]
def cuadro(n,c,a,b,W=640):
    i=Image.open(f'{F}/{n}.jpg').convert('RGB').crop(c); h=round(W*i.height/i.width); o=Image.new('RGB',(W,h+58),(9,9,12)); o.paste(i.resize((W,h),Image.LANCZOS),(0,0)); d=ImageDraw.Draw(o); d.rectangle((0,h,W,h+3),fill=(192,26,34)); f=ImageFont.truetype(FD,30); d.text((22,h+31),a,font=f,fill=(241,232,220),anchor='lm'); d.text((W-22,h+32),b,font=ImageFont.truetype(FT,22),fill=(188,180,174),anchor='rm'); return o
def gif(out,q,T=1500):
    fr=[];du=[]
    for k,i in enumerate(q):
        fr.append(i); du.append(T); n=q[(k+1)%len(q)]
        for t in(.5,): fr.append(Image.blend(i,n,t)); du.append(70)
    p=Image.new('RGB',(q[0].width,q[0].height*len(q))); [p.paste(i,(0,k*i.height)) for k,i in enumerate(q)]; p=p.quantize(256,kmeans=6)
    fr=[i.quantize(palette=p,dither=Image.Dither.NONE) for i in fr]; fr[0].save(f'{R}/{out}',save_all=True,append_images=fr[1:],duration=du,loop=0,optimize=False); print(out,os.path.getsize(f'{R}/{out}'))
for l,(a,b,c,d,t,m) in dict(en=('Hood down','Hood up','Standing','Crouched','H, or hold up on the D-pad','Ctrl, or a tap of Circle / B'),es=('Capucha bajada','Capucha puesta','De pie','Agachado','H, o mantén arriba en la cruceta','Ctrl, o un toque de Círculo / B')).items():
    g=(935,264,1835,1032); gif(f'hood-{l}.gif',[cuadro('h01',g,a,t),cuadro('h02',g,b,t)]); g=(660,292,1620,1080); gif(f'crouch-real-{l}.gif',[cuadro('h06',g,c,m),cuadro('h07',g,d,m)])
