"""Tells the Discord server about a stable release of the public repository. Reads the release from GitHub; the address of the webhook only comes from the secret DISCORD_RELEASE_WEBHOOK.
python3 .github/discord_release.py release.json [--print]"""
import json,os,re,sys,urllib.request,urllib.error
REPO='HaDezOG/Assassins-Creed-Rogue-Overhaul'; NEXUS='https://www.nexusmods.com/assassinscreedrogue/mods/502'; DISCORD='https://discord.gg/PrzD8tY5JC'
def seccion(texto,nombre,tope):
    m=re.search(r'^### '+nombre+r'\s*\n(.*?)(?=^#{1,3} |^---|\Z)',texto,re.S|re.M)
    if not m: return ''
    fuera=[]; largo=0
    for l in m.group(1).splitlines():
        if not re.match(r'\s*[-*] ',l): continue
        l='• '+re.sub(r'\[([^\]]+)\]\([^)]*\)',r'\1',re.sub(r'<[^>]+>','',l.strip()[2:])).strip()
        n=re.match(r'• \*\*(.+?)\*\*',l); l='• **'+n.group(1).rstrip('.')+'**' if n and len(l)>220 else l
        if len(l)>220: l=l[:217].rsplit(' ',1)[0]+'…'
        if largo+len(l)+1>tope: fuera.append('• …'); break
        fuera.append(l); largo+=len(l)+1
    return '\n'.join(fuera)
def permitido(r):
    if r.get('draft') or r.get('prerelease'): return 'draft or prerelease'
    if re.search(r'dev|alpha|beta|exp|test|rc\d',r['tag_name'],re.I): return 'not a stable tag'
    if not r['html_url'].startswith(f'https://github.com/{REPO}/releases/tag/'): return 'not the public repository'
def mensaje(r):
    cuerpo=r.get('body') or ''; ingles=cuerpo.split('## Español')[0]; tag=r['tag_name']; m=re.match(r'v?([\d.]+)-r(\d+)$',tag); version=f'{m[1]} (R{m[2]})' if m else tag.lstrip('v')
    img=re.search(r'<img[^>]+src="(https://raw\.githubusercontent\.com/HaDezOG/[^"]+)"',cuerpo); url=r['html_url']; arch={a['name']:a['browser_download_url'] for a in r.get('assets',[])}
    def baja(p): return next((u for n,u in sorted(arch.items()) if re.search(p,n)),None)
    botones=[(t,u) for t,u in (('Launcher',baja(r'Setup\.exe$')),('Manual',baja(r'Manual\.zip$')),('Update',baja(r'Update\.zip$')),('GitHub',url),('Nexus Mods',NEXUS)) if u]
    campos=[{'name':n,'value':v} for n,v in (('✨ New',seccion(ingles,'Added',1000)),('🔧 Fixed',seccion(ingles,'Fixed',1000))) if v]
    campos.append({'name':'📥 Download','value':' • '.join(f'[{t}]({u})' for t,u in botones)})
    campos.append({'name':'💬 Something fails?','value':f'Tell us in the bug reports channel, or in an [issue](https://github.com/{REPO}/issues).'})
    e={'title':f"⚔️ Assassin's Creed Rogue Overhaul {version}",'url':url,'color':0xFF003C,'description':'A new stable version is out, free for everyone.\n**ES:** ya está la nueva versión estable, gratis para todos.','fields':campos,'image':{'url':img[1] if img else f'https://raw.githubusercontent.com/{REPO}/main/docs/hero.jpg'},'footer':{'text':'HaDezOG Studios • Reimagining Games. Preserving Their Essence.'}}
    if r.get('published_at'): e['timestamp']=r['published_at']
    return {'username':'HaDezOG Studios','embeds':[e],'allowed_mentions':{'parse':[]},'components':[{'type':1,'components':[{'type':2,'style':5,'label':t,'url':u} for t,u in botones]}]}
def envia(hook,datos):
    q=urllib.request.Request(hook+'?wait=true&with_components=true',json.dumps(datos).encode(),{'Content-Type':'application/json','User-Agent':'HaDezOG-Releases (https://github.com/HaDezOG, 1.0)'})
    with urllib.request.urlopen(q,timeout=30) as s: return s.status
def main():
    r=json.load(open(sys.argv[1],encoding='utf-8')); no=permitido(r)
    if no: print('Not announced:',no); return 0
    d=mensaje(r)
    if '--print' in sys.argv: print(json.dumps(d,ensure_ascii=False,indent=1)); return 0
    hook=os.environ.get('DISCORD_RELEASE_WEBHOOK','').strip()
    if not hook: print('::warning::The secret DISCORD_RELEASE_WEBHOOK is not there yet, so nothing was sent.'); return 0
    if not re.match(os.environ.get('PRUEBA_HOOK') or r'https://(\w+\.)?discord(app)?\.com/api/webhooks/\d+/[\w-]+$',hook): print('::error::DISCORD_RELEASE_WEBHOOK is not the address of a Discord webhook.'); return 1
    try: envia(hook,d)
    except urllib.error.HTTPError as e:
        if e.code!=400: print('::error::Discord answered',e.code); return 1
        d.pop('components')   # without buttons: the links are in the text too
        try: envia(hook,d)
        except urllib.error.URLError as f: print('::error::Discord answered',getattr(f,'code','nothing')); return 1
    except urllib.error.URLError: print('::error::Discord could not be reached'); return 1
    print('Announced',r['tag_name']); return 0
if __name__=='__main__': sys.exit(main())
