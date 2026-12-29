# Compone el fondo del menu en 16:9, 21:9 y 32:9: escena limpia x4, simbolo del avatar original y textos redibujados.
import sys
from PIL import Image,ImageDraw,ImageFont,ImageFilter,ImageChops,ImageEnhance
esc,ava,F7,F6,out=sys.argv[1:6]
E=Image.open(esc).convert('RGB'); A=Image.open(ava).convert('RGB'); w,h=A.size
A=A.crop((int(w*.10),int(h*.07),int(w*.90),int(h*.92)))
A=A.point([max(0,min(255,int((i-26)*255/229))) for i in range(256)]*3) # el negro del avatar, fuera
m=Image.new('L',A.size,0); ImageDraw.Draw(m).ellipse((A.width*.02,A.height*.0,A.width*.98,A.height*1.0),fill=255); m=m.filter(ImageFilter.GaussianBlur(26)); A=ImageChops.multiply(A,Image.merge('RGB',(m,)*3))
def haz(n,W,H,y0,y1,top,alto,t1,t2,t3):
    k=E.width/1344; B=E.crop((0,int(y0*k),E.width,int(y1*k))).resize((W,H),Image.LANCZOS); B=ImageEnhance.Brightness(B).enhance(1.08)
    s=int(H*alto); a=A.resize((int(s*A.width/A.height),s),Image.LANCZOS); x=(W-a.width)//2; y=int(H*top)
    o=Image.new('L',(W,H),0); d=ImageDraw.Draw(o); d.ellipse((W/2-s*.85,y-s*.15,W/2+s*.85,int(H*.80)),fill=120); B=Image.composite(ImageEnhance.Brightness(B).enhance(.45),B,o.filter(ImageFilter.GaussianBlur(H//11)))
    c=Image.new('RGB',(W,H)); c.paste(a,(x,y)); B=ImageChops.screen(B,c); B=ImageChops.screen(B,ImageEnhance.Brightness(c.filter(ImageFilter.GaussianBlur(H//36))).enhance(.55))
    def txt(s_,cy,px,f,col,tr):
        global B_
        f=ImageFont.truetype(f,int(H*px)); ws=[f.getlength(q)+H*tr for q in s_]; X=W/2-(sum(ws)-H*tr)/2; L=Image.new('L',(W,H),0); d=ImageDraw.Draw(L)
        for q,wd in zip(s_,ws): d.text((X,H*cy),q,font=f,fill=255,anchor='lm'); X+=wd
        return L,col
    for L,col in (txt('ROGUE',t1,.092,F7,(243,238,236),.004),txt('OVERHAUL',t2,.082,F7,(222,30,38),.003),txt('HaDezOG',t3,.036,F6,(236,230,228),.001)):
        B=Image.composite(Image.new('RGB',(W,H),(4,3,4)),B,L.filter(ImageFilter.GaussianBlur(H//150)).point(lambda i:min(255,int(i*.9)))); B=Image.composite(Image.new('RGB',(W,H),col),B,L)
    B.save(f'{out}/fondo-{n}.jpg',quality=91,subsampling=0,optimize=True); print(n,B.size)
haz('16x9',3840,2160,0,756,.06,.42,.545,.625,.685)
haz('21x9',3840,1608,120,682,.055,.44,.555,.645,.712)
haz('32x9',5120,1440,232,610,.05,.45,.560,.650,.718)
