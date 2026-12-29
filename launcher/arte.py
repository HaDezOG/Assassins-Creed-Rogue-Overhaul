from PIL import Image, ImageFilter, ImageEnhance, ImageDraw, ImageChops
import sys
im=Image.open(sys.argv[1]).convert('RGB')
W,H=im.size
# panel izquierdo: el simbolo se funde con el color del panel
BG=(9,7,8)
s=im.crop((int(W*.06),int(H*.05),int(W*.94),int(H*.93))).resize((720,720),Image.LANCZOS)
m=Image.new('L',(720,720),0); d=ImageDraw.Draw(m); d.rounded_rectangle((60,60,660,660),200,fill=255); m=m.filter(ImageFilter.GaussianBlur(38))
o=Image.new('RGB',(720,720),BG); o.paste(ImageChops.lighter(s,Image.new('RGB',s.size,BG)),(0,0),m); o.save('simbolo.png')
c=im.crop((int(W*.15),int(H*.07),int(W*.85),int(H*.93)))
q=max(c.size); sq=Image.new('RGB',(q,q),(6,4,5)); sq.paste(c,((q-c.width)//2,(q-c.height)//2))
def ico(n):
    t=sq
    if n<=48: t=sq.filter(ImageFilter.MaxFilter(9)); t=ImageEnhance.Brightness(t).enhance(1.35)
    t=t.resize((n,n),Image.LANCZOS).convert('RGBA')
    k=n*4; a=Image.new('L',(k,k),0); ImageDraw.Draw(a).rounded_rectangle((0,0,k-1,k-1),k*.18,fill=255); t.putalpha(a.resize((n,n),Image.LANCZOS)); return t
N=[256,128,64,48,32,24,16]; L=[ico(n) for n in N]
L[0].save('icono.ico',sizes=[(n,n) for n in N],append_images=L[1:])
w=Image.new('RGB',(520,260),(40,40,40)); x=0
for t in L[:]: 
    if t.width>128: continue
    w.paste(t,(x,20),t); x+=t.width+12
w.save('/tmp/ico.png')
