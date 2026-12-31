"""python3 art/src/readme_art.py captures-folder   Draws the sponsor banner, the separator and the captions of the captures. Everything here is ours but the captures, that are of the game."""
import sys,glob,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from wings import *
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','docs'); FD,FT=[os.path.join(os.environ.get('FUENTES','/tmp/fu'),x) for x in('fell.ttf','aleg.ttf')]  # IM Fell DW Pica SC and Alegreya Sans, both OFL
def corazon(im,cx,cy,r):
    t=np.linspace(0,2*np.pi,300); x=16*np.sin(t)**3; y=13*np.cos(t)-5*np.cos(2*t)-2*np.cos(3*t)-np.cos(4*t); p=[(cx+a*r/16,cy-b*r/16) for a,b in zip(x,y)]
    m=Image.new('L',im.size,0); ImageDraw.Draw(m).polygon(p,fill=255); g=np.asarray(m.filter(ImageFilter.GaussianBlur(r*.55))).astype(float)[...,None]/255; a=np.asarray(im).astype(float)+g*np.array([210,16,28])*.8
    yy=np.linspace(1,.55,im.size[1])[:,None,None]; M=np.asarray(m)[...,None]/255.; a=a*(1-M)+M*np.array([238,34,46])*yy*1.15; im=Image.fromarray(a.clip(0,255).astype('uint8')); ImageDraw.Draw(im).line(p+[p[0]],fill=(255,176,168),width=max(2,int(r*.05)),joint='curve'); return im
def patrocinio(W=1600,H=460,k=2):
    w,h=W*k,H*k; s=int(H*1.02*k); im=ton(escena(w,h,w/2,h*.50,s,sep=.262,esx=w*.235*1.04/s,part=220,seed=8)); im=corazon(im,w/2,h*.23,int(h*.105))
    im,_=tex(im,w/2,h*.565,'SUPPORT THE DEVELOPMENT',int(50*k),800,50*k*.03,(255,246,240),(206,196,192),.5); im,_=tex(im,w/2,h*.70,'Help bring new life to the games we love.',int(27*k),500,.4*k,(232,220,214),(240,230,224)); im,_=tex(im,w/2,h*.865,'HaDezOG',int(30*k),700,30*k*.10,(255,92,84),(240,44,46),.2)
    im.resize((W,H),Image.LANCZOS).save(R+'/sponsor-banner.jpg',quality=93)
def comunidad(W=1600,H=460,k=2):
    w,h=W*k,H*k; s=int(H*1.02*k); im=ton(escena(w,h,w/2,h*.50,s,sep=.262,esx=w*.235*1.04/s,part=220,seed=14)); im,_=tex(im,w/2,h*.215,'OFFICIAL DISCORD',int(27*k),700,27*k*.16,(255,92,84),(240,44,46),.2)
    im,_=tex(im,w/2,h*.45,'JOIN THE COMMUNITY',int(60*k),800,60*k*.03,(255,246,240),(206,196,192),.5); im,_=tex(im,w/2,h*.64,'News, help, ideas and good company.',int(28*k),500,.4*k,(232,220,214),(240,230,224)); im,_=tex(im,w/2,h*.85,'HaDezOG | Overhaul Community',int(27*k),700,27*k*.06,(255,92,84),(240,44,46),.2)
    im.resize((W,H),Image.LANCZOS).save(R+'/discord-banner.jpg',quality=93)
def separador():
    open(R+'/separator.svg','w').write('<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1200 28" width="1200" height="28"><defs><linearGradient id="g"><stop offset="0" stop-color="#b3151b" stop-opacity="0"/><stop offset=".5" stop-color="#d3202a"/><stop offset="1" stop-color="#b3151b" stop-opacity="0"/></linearGradient></defs><path d="M40 14H572M628 14H1160" stroke="url(#g)" stroke-width="2" style="stroke:#c01a22"/><path d="M600 3l3.4 7.6L611 14l-7.6 3.4L600 25l-3.4-7.6L589 14l7.6-3.4z" fill="#d3202a"/></svg>\n')
def pie(src,out,en,es):
    im=Image.open(src).convert('RGB').resize((1600,675),Image.LANCZOS); o=Image.new('RGB',(1600,760),(9,9,12)); o.paste(im,(0,0)); d=ImageDraw.Draw(o); d.rectangle((0,675,1600,680),fill=(192,26,34)); f=ImageFont.truetype(FD,42); g=ImageFont.truetype(FT,29); d.text((36,720),en,font=f,fill=(241,232,220),anchor='lm'); d.text((60+f.getlength(en),722),es,font=g,fill=(176,170,166),anchor='lm'); d.text((1564,722),'Rogue Overhaul, HaDezOG',font=ImageFont.truetype(FT,25),fill=(150,144,140),anchor='rm'); o.save(R+'/captures/'+out,quality=88)
if __name__=='__main__':
    patrocinio(); comunidad(); separador()
    if len(sys.argv)>1:
        for n,o,a,b in(('06','night.jpg','Night in the woods','Noche en el bosque'),('10','redcoats.jpg','Lead a company','Dirige una compañía'),('12','story.jpg','The story, in full 21:9','La historia, en 21:9 completo'),('17','deck.jpg','On the deck of the Morrigan','En la cubierta del Morrigan'),('43','assassin.jpg','Clothes of an Assassin','Ropa de un Asesino'),('48','soldier.jpg','Clothes of a British soldier','Ropa de un soldado británico'),('66','sea.jpg','Open sea','Mar abierto'),('71','helm.jpg','At the helm','Al timón')): pie(f'{sys.argv[1]}/{n}.jpg',o,a,b)
