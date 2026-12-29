# Laminas propias de la pagina de Mods (dibujadas aqui; no son capturas de sus autores)
from PIL import Image,ImageDraw,ImageFilter,ImageChops
import math,random,os
D=os.path.dirname(os.path.abspath(__file__)); K=3; W,H=480*K,270*K; R=(214,28,38); I=(243,236,234); G=(176,138,69); S=(150,160,172)
def fondo(n,tono):
    random.seed(n); im=Image.new('RGB',(W,H),(12,9,11)); g=Image.new('RGB',(W,H),(0,0,0)); d=ImageDraw.Draw(g)
    d.ellipse((W*.18,-H*.35,W*.82,H*1.25),fill=tuple(int(c*.42) for c in tono)); g=g.filter(ImageFilter.GaussianBlur(W//9)); im=ImageChops.add(im,g); l=Image.new('RGB',(W,H),(0,0,0)); d=ImageDraw.Draw(l)
    for i in range(9):
        x=W*(.05+.13*i); d.line((x,H,x+H*.55,0),fill=(20,13,14),width=2*K)
    im=ImageChops.add(im,l); p=Image.new('RGB',(W,H),(0,0,0)); d=ImageDraw.Draw(p)
    for i in range(46):
        x,y,r=random.random()*W,random.random()*H,random.random()*1.6*K+K*.4; c=random.random(); d.ellipse((x-r,y-r,x+r,y+r),fill=tuple(int(v*c) for v in tono))
    return ImageChops.add(im,p.filter(ImageFilter.GaussianBlur(K*.6)))
def pega(im,dib,brillo=R):
    m=Image.new('RGBA',(W,H),(0,0,0,0)); dib(ImageDraw.Draw(m)); a=m.split()[3]; h=Image.new('RGB',(W,H),brillo); b=a.filter(ImageFilter.GaussianBlur(14*K)).point(lambda v:int(v*.55)); im=Image.composite(Image.blend(im,h,.55),im,b); im.paste(m,(0,0),m); return im
P=lambda *q:[(W/2+x*K,H/2+y*K) for x,y in q]
def rot(pts,a,c=(0,0)): a=math.radians(a); return [((x-c[0])*math.cos(a)-(y-c[1])*math.sin(a)+c[0],(x-c[0])*math.sin(a)+(y-c[1])*math.cos(a)+c[1]) for x,y in pts]
def poly(d,p,f): d.polygon(P(*p),fill=f)
def circ(d,x,y,r,**k): d.ellipse((*P((x-r,y-r))[0],*P((x+r,y+r))[0]),**k)
def reloj(d):
    circ(d,0,8,78,fill=(22,17,19,255),outline=I,width=9*K); poly(d,[(-12,-98),(12,-98),(12,-76),(-12,-76)],I); poly(d,rot([(-8,-90),(8,-90),(8,-74),(-8,-74)],38,(0,8)),I)
    for i in range(12): poly(d,rot([(-2.5,-60),(2.5,-60),(2.5,-49),(-2.5,-49)],i*30,(0,8)) ,S)
    poly(d,rot([(-4,8),(4,8),(2,-44),(-2,-44)],40,(0,8)),R); circ(d,0,8,8,fill=R); 
    for i in range(3): poly(d,[(98+i*22,-22),(118+i*22,8),(98+i*22,38),(108+i*22,38),(128+i*22,8),(108+i*22,-22)],tuple(R)+(255-i*70,))
def medalla(d):
    poly(d,[(-46,-104),(-10,-104),(18,-20),(-14,-20)],R); poly(d,[(46,-104),(10,-104),(-18,-20),(14,-20)],(150,18,28)); circ(d,0,34,64,fill=G,outline=(226,190,112),width=6*K); circ(d,0,34,48,outline=(120,88,36),width=3*K)
    s=[]; 
    for i in range(10): r=36 if i%2==0 else 15; a=math.radians(-90+i*36); s.append((r*math.cos(a),34+r*math.sin(a)))
    poly(d,s,(255,240,205))
def niebla(d):
    for k,(y,c) in enumerate(((-62,90),(-30,130),(2,180),(34,220),(66,255))):
        p=[(x,y+10*math.sin(x/34+k*1.3)) for x in range(-150,151,4)]; d.line(P(*p),fill=I[:3]+(c,),width=11*K,joint='curve')
        for q in (p[0],p[-1]): circ(d,q[0],q[1],5.5,fill=I[:3]+(c,))
    poly(d,rot([(-7,-120),(7,-120),(7,120),(-7,120)],52),R)
def espada(d):
    a=43; t=lambda p:rot(p,a); poly(d,t([(-10,-128),(0,-146),(10,-128),(10,48),(-10,48)]),(206,212,220)); poly(d,t([(0,-146),(10,-128),(10,48),(0,48)]),(150,160,172)); poly(d,t([(-46,46),(46,46),(38,62),(-38,62)]),G); poly(d,t([(-8,62),(8,62),(8,108),(-8,108)]),(92,30,32)); x,y=t([(0,118)])[0]; circ(d,x,y,14,fill=G); circ(d,x,y,6,fill=R)
def mosquete(d):
    t=lambda p:rot(p,-14); poly(d,t([(-40,-8),(196,-8),(196,2),(-40,2)]),(168,176,186)); poly(d,t([(-40,2),(150,2),(150,12),(-40,14)]),(120,66,38)); poly(d,t([(-40,-9),(-40,16),(-92,26),(-176,58),(-190,30),(-104,-6)]),(142,78,44)); poly(d,t([(-52,-12),(-30,-26),(-18,-26),(-26,-8)]),G); d.line(P(*t([(-60,18),(-48,34),(-26,32),(-24,14)])),fill=G,width=5*K,joint='curve'); poly(d,t([(196,-14),(252,-6),(196,-2)]),(214,220,228)); [poly(d,t([(x,-9),(x+7,-9),(x+7,13),(x,13)]),G) for x in (28,86,140)]
def hacha(d):
    t=lambda p:[(x*.86+6,y*.86+12) for x,y in rot(p,28)]; poly(d,t([(-7,-104),(7,-104),(8,122),(-8,122)]),(136,76,44)); poly(d,t([(-9,-94),(-9,-42),(-66,-20),(-86,-70),(-66,-116)]),(196,203,212)); poly(d,t([(-66,-20),(-86,-70),(-66,-116),(-74,-116),(-97,-70),(-76,-18)]),(240,244,248)); poly(d,t([(9,-92),(46,-68),(9,-46)]),(150,160,172)); poly(d,t([(-11,-98),(11,-98),(11,-40),(-11,-40)]),G); [poly(d,t([(-9,y),(9,y),(9,y+6),(-9,y+6)]),R) for y in (78,92,106)]
def mandos(d):
    for y,x in ((-58,42),(0,-52),(58,16)): d.rounded_rectangle((*P((-130,y-6))[0],*P((130,y+6))[0]),6*K,fill=(70,58,60)); d.rounded_rectangle((*P((-130,y-6))[0],*P((x,y+6))[0]),6*K,fill=R); circ(d,x,y,19,fill=I); circ(d,x,y,8,fill=(30,22,24))
def pieza(d):
    d.rounded_rectangle((*P((-62,-46))[0],*P((62,78))[0]),10*K,fill=R); circ(d,0,-54,22,fill=R); circ(d,72,16,22,fill=R); circ(d,-60,16,20,fill=(26,14,16)); circ(d,0,76,20,fill=(26,14,16))
for n,(f,t) in enumerate(((reloj,R),(medalla,(176,138,69)),(niebla,(96,120,150)),(espada,R),(mosquete,(150,96,50)),(hacha,(110,130,150)),(mandos,R),(pieza,R))):
    im=pega(fondo(n,t),f,t).resize((480,270),Image.LANCZOS); im.save(f'{D}/m{n}.jpg',quality=90)
o=Image.new('RGB',(4*480,2*270)); [o.paste(Image.open(f'{D}/m{n}.jpg'),(n%4*480,n//4*270)) for n in range(8)]; o.save('/tmp/tt/lam.png')
