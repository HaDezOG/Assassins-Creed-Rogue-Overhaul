# Adds to the fonts inside menu.res the letters that the texts use and they still lack. It never takes a letter away.
# usage: fuentes.py <folder with jp, kr, tc (@fontsource/noto-sans-*) and la (@fontsource/alegreya-sans)> ; with no folder it only says what is missing
import sys,re,os,io,struct,tempfile,glob
from fontTools.ttLib import TTFont; from fontTools import subset; from fontTools.merge import Merger
D=os.path.dirname(os.path.abspath(__file__)); L=['en','es','de','fr','it','ru','pt','pl','nl','jp','kr','tc']
def textos():
    c=[set() for _ in L]
    for f in glob.glob(D+'/gen/*.h')+[D+'/gen/trucos.c']:
        for m in re.finditer(r'\{((?:\s*L"(?:[^"\\]|\\.)*"\s*,?){12})\s*\}',open(f,encoding='utf8').read()):
            for i,s in enumerate(re.findall(r'L"((?:[^"\\]|\\.)*)"',m[1])): c[i]|={x for x in s if ord(x)>126}
    return c
def lee(b):
    p=0; r=[]
    while p<len(b):
        n,h=struct.unpack_from('<II',b,p); t,i=struct.unpack_from('<HH',b,p+8),struct.unpack_from('<HH',b,p+12); fin=p+h+n; fin+=-fin%4; r.append([t,i,b[p+8:p+h],b[p+h:p+h+n]]); p=fin
    return r
def junta(r):
    o=b''
    for t,i,c,d in r: o+=struct.pack('<II',len(d),len(c)+8)+c+d; o+=b'\0'*(-len(o)%4)
    return o
def nueva(viejo,falta,src):
    ts=[]
    f=TTFont(io.BytesIO(viejo)); fam=f['name'].getDebugName(1); p=tempfile.mktemp('.ttf'); f.save(p); ts.append(p); pend=set(falta)
    for s in src:
        f=TTFont(s); c=[x for x in pend if x in f.getBestCmap()]
        if not c: continue
        pend-=set(c); op=subset.Options(); op.layout_features=[]; op.hinting=False; op.notdef_outline=True; op.name_IDs=['*']; z=subset.Subsetter(op); z.populate(unicodes=c); z.subset(f); f.flavor=None
        for t in list(f.keys()):
            if t not in('GlyphOrder','OS/2','cmap','glyf','head','hhea','hmtx','loca','maxp','name','post'): del f[t]
        p=tempfile.mktemp('.ttf'); f.save(p); ts.append(p)
    met=TTFont(ts[0]); f=Merger().merge(ts)
    for t,k in(('hhea',('ascent','descent','lineGap')),('OS/2',('sTypoAscender','sTypoDescender','sTypoLineGap','usWinAscent','usWinDescent','usWeightClass','fsSelection')),('head',('macStyle',))): # same height as before
        for a in k: setattr(f[t],a,getattr(met[t],a))
    f['name'].names=[]
    for i,v in((1,fam),(2,'Regular'),(3,fam),(4,fam),(5,'1.0'),(6,fam.replace(' ',''))): f['name'].setName(v,i,3,1,0x409)
    b=io.BytesIO(); f.save(b); return b.getvalue(),pend
C=textos(); r=lee(open(D+'/menu.res','rb').read()); mal=0; cambio=0
for e in r:
    if e[0]!=(0xffff,10): continue
    n=e[1][1]
    if not 2<=n<=9: continue
    j=range(9) if n<4 else [9+(n-4)//2]; need=set(map(ord,set().union(*(C[k] for k in j)))); hay=TTFont(io.BytesIO(e[3])).getBestCmap(); falta=need-set(hay)
    if falta and len(sys.argv)>1:
        w,cod=500 if n%2==0 else 700,L[j[0]]; src=[f'{sys.argv[1]}/la/package/files/alegreya-sans-{x}-{w}-normal.woff2' for x in('latin','latin-ext','cyrillic')] if n<4 else [y for c in(cod,'jp') for y in sorted(glob.glob(f'{sys.argv[1]}/{c}/package/files/noto-sans-{c}-*-{w}-normal.woff2'))]; e[3],falta=nueva(e[3],falta,src); cambio=1
        hay=TTFont(io.BytesIO(e[3])).getBestCmap()
    print(n,len(hay),'letters, missing:',''.join(map(chr,sorted(falta))) or 'none'); mal|=bool(falta)
if cambio: open(D+'/menu.res','wb').write(junta(r))
sys.exit(mal)
