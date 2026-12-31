import numpy as np, sys
from PIL import Image,ImageDraw,ImageFilter,ImageFont
rng=np.random.default_rng(35)
def bez(p,n=60): t=np.linspace(0,1,n)[:,None]; a,b,c,d=map(np.array,p); return (1-t)**3*a+3*(1-t)**2*t*b+3*(1-t)*t*t*c+t**3*d
def ala(S):
    """Un ala derecha en un lienzo de S x S; raiz cerca de (0.04,0.62). Devuelve luz (h,w,3) aditiva y tapa (h,w)."""
    luz=np.zeros((S,S,3)); tapa=np.zeros((S,S)); brazo=bez([(.03,.70),(.08,.40),(.24,.16),(.50,.10)],200)
    capas=[(20,.64,.021,1.0,(.012,.060,.20),(.02,.34,1.0)),(16,.42,.018,.80,(.020,.10,.32),(.05,.52,1.0)),(13,.24,.014,.62,(.05,.20,.50),(.30,.82,1.0))]
    for ci_,(n,larg,anc,hasta,c0,c1) in enumerate(capas):
        for i in range(n):
            u=i/(n-1); b=brazo[int((.06+.93*u*(.86+.14*hasta))*199)]; ang=np.deg2rad(96-92*u**.80+rng.normal(0,1.0)); L=larg*(.34+.66*u**.75)*(1+rng.normal(0,.03)); d=np.array([np.cos(ang),np.sin(ang)]); nrm=np.array([-d[1],d[0]]); cur=.13*L*(1-u*.5)
            e=bez([b,b+d*L*.33+nrm*(-cur*.6),b+d*L*.72+nrm*(-cur*.5),b+d*L+nrm*cur*.35],46); T=np.gradient(e,axis=0); T/=np.linalg.norm(T,axis=1)[:,None]; N=np.stack([-T[:,1],T[:,0]],1); s=np.linspace(0,1,46); w=anc*(np.clip(s*7,0,1)**.7)*np.clip((1-s)*3.2,0,1)**.75*(1-.25*s)
            A=e+N*w[:,None]*.55; B=e-N*w[:,None]; pol=[tuple(q*S) for q in np.concatenate([A,B[::-1]])]
            x0,y0=np.floor(np.min(pol,0)).astype(int)-2; x1,y1=np.ceil(np.max(pol,0)).astype(int)+3; x0=max(0,x0);y0=max(0,y0);x1=min(S,x1);y1=min(S,y1)
            if x1<=x0 or y1<=y0: continue
            m=Image.new('L',(x1-x0,y1-y0),0); ImageDraw.Draw(m).polygon([(p[0]-x0,p[1]-y0) for p in pol],fill=255); m=np.asarray(m)/255.
            yy,xx=np.mgrid[y0:y1,x0:x1]; pr=((xx/S-b[0])*d[0]+(yy/S-b[1])*d[1])/L; pr=np.clip(pr,0,1); lat=((xx/S-b[0])*nrm[0]+(yy/S-b[1])*nrm[1])/anc
            g=(.25+.95*pr**1.6)[...,None]; col=np.array(c0)*(.7+.5*(1-pr))[...,None]+np.array(c1)*g*.34*(.55+.45*np.clip(-lat+.3,0,1))[...,None]
            barb=.93+.07*np.sin(pr*L*S*.30-np.abs(lat)*3.2); col=col*barb[...,None]; col=col+np.array([.16,.52,.95])*(np.exp(-pr*5.5)*.55)[...,None]+np.array([.0,.20,.55])*(np.exp(-((lat+.45)/.33)**2)*.40*(1-pr*.6))[...,None]; op=(1-.55*np.clip((pr-.62)/.38,0,1))
            sub=luz[y0:y1,x0:x1]; sub[:]=sub*(1-(m*op)[...,None]*.96)+col*(m*op)[...,None]; tapa[y0:y1,x0:x1]=np.maximum(tapa[y0:y1,x0:x1],m*op)
            r=Image.new('L',(x1-x0,y1-y0),0); dr=ImageDraw.Draw(r); Lb=[(p[0]*S-x0,p[1]*S-y0) for p in B[3:]]; dr.line(Lb,fill=235,width=max(1,S//520)); dr.line([(p[0]*S-x0,p[1]*S-y0) for p in e[4:-3]],fill=90,width=max(1,S//900)); r=np.asarray(r)/255.; sub+=r[...,None]*np.array([.42,.86,1.0])*(.55+.75*np.sin(np.pi*np.clip(pr,0,1)**.8))[...,None]
    im=Image.new('L',(S,S),0); ImageDraw.Draw(im).line([tuple(p*S) for p in brazo],fill=255,width=S//130,joint='curve'); a=np.asarray(im.filter(ImageFilter.GaussianBlur(S/520)))/255.; luz+=a[...,None]*np.array([.50,.86,1.0])*.9; tapa=np.maximum(tapa,a); return luz,tapa
import scipy.ndimage as nd
def blur(a,r):
    k=max(1,int(r/3)); h,w=a.shape[:2]; o=[]
    for c in range(a.shape[2]): i=np.asarray(Image.fromarray(a[...,c].astype('float32')).resize((max(2,w//k),max(2,h//k)),Image.BOX)); i=nd.gaussian_filter(i,r/k,mode='nearest'); o.append(np.asarray(Image.fromarray(i.astype('float32')).resize((w,h),Image.BICUBIC)))
    return np.stack(o,2)
def ruido(W,H,seed,oct=5):
    r=np.random.default_rng(seed); o=np.zeros((H,W))
    for k in range(oct): n=3*2**k; g=r.random((max(2,int(n*H/W)+2),n+2)).astype('float32'); o+=np.asarray(Image.fromarray(g).resize((W,H),Image.BICUBIC))*.55**k
    return (o-o.min())/(o.max()-o.min())
def escena(W,H,cx,cy,S,sep=.0,esx=1.,part=260,seed=3):
    Y,X=np.mgrid[0:H,0:W]; u=X/W; v=Y/H; bg=np.array([9,11,16])/255*np.ones((H,W,3)); R=np.sqrt(((X-cx)/(.62*W))**2+((Y-cy)/(.80*H))**2); f=np.clip(1-R,0,1)**1.7; n=ruido(W,H,seed); n2=ruido(W,H,seed+9)
    bg=bg+(np.array([16,28,53])/255*1.35)*(f*(.45+.75*n))[...,None]; ang=np.arctan2(Y-(cy-.95*H),X-cx); ray=np.clip(ruido(1024,2,seed+4,6)[0],0,1); rr=np.interp((ang+np.pi)/(2*np.pi)*1023,np.arange(1024),ray)
    bg+=np.array([.05,.24,.56])*(np.clip(rr-.38,0,1)*2.6*f*np.clip(1.05-v,0,1))[...,None]; bg+=np.array([.03,.12,.26])*(np.clip(n2-.35,0,1)*np.clip(v-.35,0,1)*4.5*np.clip(f+.25,0,1))[...,None]
    l,t=ala(S); Sw,Sh=int(S*esx),S; sx=int(sep*W); L=np.zeros((H,W,3)); M=np.zeros((H,W)); q=lambda m:np.asarray(Image.fromarray(m.astype('float32')).resize((Sw,Sh),Image.BICUBIC)); l=np.stack([q(l[...,c]) for c in range(3)],2); t=q(t)
    for lado in(1,-1):
        a=l if lado==1 else l[:,::-1]; m=t if lado==1 else t[:,::-1]; x0=int(cx+(sx if lado==1 else -sx-Sw)); y0=int(cy-.50*S); xa,ya=max(0,x0),max(0,y0); xb,yb=min(W,x0+Sw),min(H,y0+Sh)
        if xb<=xa or yb<=ya: continue
        L[ya:yb,xa:xb]+=a[ya-y0:yb-y0,xa-x0:xb-x0]; M[ya:yb,xa:xb]=np.maximum(M[ya:yb,xa:xb],m[ya-y0:yb-y0,xa-x0:xb-x0])
    fade=np.clip(1.30-((Y-cy)/(.42*S)).clip(0),.10,1)[...,None]; L*=fade; br=np.clip(L-.42,0,None); im=bg*(1-M[...,None]*.88)+L
    wi=blur(L,S*.05)*np.array([.10,.55,1.1]); im+=blur(br,S*.006)*.9+blur(br,S*.022)*1.5+blur(br,S*.07)*2.3+blur(br,S*.20)*2.6+wi*(np.clip(ruido(W,H,seed+21,6)-.40,0,1)*2.4)[...,None]; im+=np.array([.03,.20,.48])*(np.exp(-(((X-cx)/(.10*W))**2+((Y-cy)/(.34*H))**2))*.42)[...,None]
    P=np.zeros((H,W,3)); r=np.random.default_rng(seed+2)
    for _ in range(part):
        px=int(np.clip(r.normal(cx,.26*W),2,W-3)); py=int(np.clip(r.normal(cy,.33*H),2,H-3)); z=r.random()**3; s=max(1,int(z*H/190)); P[py-s:py+s,px-s:px+s]+=np.array([.25,.80,1.0])*(.25+.75*r.random())
    im+=blur(P,H/520)*2.6+blur(P,H/110)*2.6; return im
def ton(im,vin=True):
    R0,G0,B0=im[...,0],im[...,1],im[...,2]; im=np.stack([B0*1.04,.20*np.maximum(G0-R0,0)*.55+R0*.62,.10*np.maximum(G0-R0,0)+R0*.60],2); im=im.clip(0,None); lu=im[...,:1]; im=im*(np.clip(lu/.62,0,1)**1.35)*.98+np.array([.010,.007,.008])
    H,W=im.shape[:2]; 
    if vin: Y,X=np.mgrid[0:H,0:W]; im=im*(1-.55*np.clip(((X/W-.5)*2)**2*.6+((Y/H-.5)*2)**2*.4,0,1)**1.6)[...,None]
    im=1-np.exp(-im*1.25); im+=np.random.default_rng(1).normal(0,.0045,im.shape[:2])[...,None]; return Image.fromarray((im.clip(0,1)**(1/1.12)*255).astype('uint8'))
MO='/usr/share/fonts/truetype/google-fonts/ofl/montserrat/Montserrat[wght].ttf'
def fu(s,w): f=ImageFont.truetype(MO,s); f.set_variation_by_axes([w]); return f
def tex(im,cx,y,t,s,w,k,c0,c1,glow=0):
    f=fu(s,w); an=sum(f.getlength(c) for c in t)+k*(len(t)-1); x=cx-an/2; m=Image.new('L',im.size,0); d=ImageDraw.Draw(m)
    for c in t: d.text((x,y),c,font=f,fill=255,anchor='ls'); x+=f.getlength(c)+k
    a=np.asarray(im).astype(float); sh=np.asarray(m.filter(ImageFilter.GaussianBlur(s*.22))).astype(float)/255; a*=1-np.clip(sh*1.5,0,1)[...,None]*.80
    if glow: a+=np.asarray(m.filter(ImageFilter.GaussianBlur(s*.30))).astype(float)[...,None]/255*np.array([235,18,24])*glow
    b=m.getbbox(); g=np.zeros((im.size[1],1,3)); z=np.linspace(0,1,b[3]-b[1])[:,None]; g[b[1]:b[3],0]=np.where(z<.5,np.array(c0)+(np.array(c1)-np.array(c0))*z*2,np.array(c1)+(np.array(c0)*.82-np.array(c1))*(z*2-1)); M=np.asarray(m)[...,None]/255.; a=a*(1-M)+g*M; return Image.fromarray(a.clip(0,255).astype('uint8')),an
def banner(W,H,out,T,esl=True,S=None,k=2,sep=.165,esx=None):
    w,h=W*k,H*k; s=int((S or H*1.02)*k); im=ton(escena(w,h,w/2,h*.52,s,sep=sep,esx=esx or w*(.5-sep)*1.04/s,part=280)); y=h*(.53 if esl else .58)
    im,an=tex(im,w/2,y,'HaDezOG',int(T*k),800,T*k*.035,(255,246,240),(206,196,192),.60); im,_=tex(im,w/2,y+T*k*.46,'GAME OVERHAULS & MODDING',int(T*k*.215),600,T*k*.075,(255,92,84),(240,44,46),.0)
    if esl: im,_=tex(im,w/2,y+T*k*.86,'Reimagining Games. Refining Experiences. Preserving Their Essence.',int(T*k*.135),500,T*k*.006,(212,202,198),(226,216,210))
    im.resize((W,H),Image.LANCZOS).save(out,quality=94); print(out,W,H)
if __name__=='__main__':
    banner(1920,560,'/tmp/foto/hz-banner.jpg',128)
    banner(1280,640,'/tmp/foto/hz-github.jpg',104,sep=.235,S=520)
    k=2; w=512*k; im=ton(escena(w,w,w/2,w*.50,int(w*.80),sep=.045,esx=.62,part=120)); im,_=tex(im,w/2,w*.60,'HZ',int(w*.235),800,w*.004,(255,246,240),(206,196,192),.5); im.resize((512,512),Image.LANCZOS).save('/tmp/foto/hz-avatar.png')
