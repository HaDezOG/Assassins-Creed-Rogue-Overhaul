# Draws the animated diagrams of the README, in both languages: python3 docs/esquemas.py
import os
D=os.path.dirname(os.path.abspath(__file__))+'/'
CSS='''text{font-family:"Segoe UI",system-ui,Arial,sans-serif;fill:#f3ecea}.t{font-size:25px;font-weight:700}.h{font-size:17px;font-weight:700}.p{font-size:15px;fill:#b3a5a2}.r{fill:#f0343a}.o{fill:#7ec496}.w{fill:#f0b25c}
.c{fill:#141011;stroke:#2e2425}.l{stroke:#d61c26;stroke-width:3;fill:none}.m{text-anchor:middle}@media (prefers-reduced-motion:reduce){*{animation:none!important}}'''
def svg(n,h,css,body,alt): open(D+n,'w',encoding='utf-8').write(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1000 {h}" width="1000" height="{h}" role="img" aria-label="{alt}"><title>{alt}</title><style>{CSS}{css}</style><rect width="1000" height="{h}" rx="14" fill="#090708"/>{body}</svg>\n')
def T(x,y,s,c): return f'<text x="{x}" y="{y}" class="{c}">{s}</text>'
def box(x,y,w,h,extra=''): return f'<path class="c" d="M{x+10} {y}H{x+w}V{y+h-10}L{x+w-10} {y+h}H{x}V{y+10}Z" {extra}/>'
def forge(l,a):
    css='''.n{animation:n 9s infinite}@keyframes n{0%,18%{opacity:0;transform:translateX(40px)}26%,88%{opacity:1;transform:none}96%,100%{opacity:0}}
.v{animation:v 9s infinite}@keyframes v{0%,38%{opacity:1}44%,86%{opacity:.16}94%,100%{opacity:1}}.u{animation:u 9s infinite}@keyframes u{0%,38%{opacity:0;stroke-dashoffset:900}46%,86%{opacity:1;stroke-dashoffset:0}92%,100%{opacity:0;stroke-dashoffset:0}}
.k{animation:k 9s infinite}@keyframes k{0%,8%{opacity:0}14%,100%{opacity:1}}'''
    b=T(40,48,a[0],'t')+T(40,76,a[1],'p'); x=150; b+=box(40,150,96,92)+T(88,190,a[2],'h m')+T(88,212,'20 bytes','p m')
    for i,w in enumerate((120,90,170,80,120)): c='#5a1318' if i==2 else '#231b1d'; b+=f'<rect x="{x}" y="150" width="{w}" height="92" fill="{c}" stroke="#3a2d2f"/>'; x+=w+4
    b+=T(455,192,a[3],'h m')+T(455,214,a[4],'p m'); b+=f'<g class="n"><rect x="{x+8}" y="150" width="180" height="92" fill="#7d141b" stroke="#f0343a" stroke-width="2"/>'+T(x+98,192,a[5],'h m')+T(x+98,214,a[6],'p m')+'</g>'
    b+='<path class="l v" d="M88 150C120 96 420 96 455 144"/><path class="l v" d="M446 132L455 146L464 132"/><path class="l u" stroke-dasharray="900" d="M88 242C140 330 760 330 852 252"/><path class="l u" d="M838 258L853 248L856 266"/>'
    b+='<g class="k">'+box(40,338,440,56)+T(60,372,a[7],'h')+'</g>'+box(500,338,460,56)+T(520,372,a[8],'h o'); svg(f'forge-{l}.svg',420,css,b,a[0])
def saves(l,a):
    css=''.join(f'.s{i}{{animation:s{i} 12s infinite}}@keyframes s{i}{{0%,{8+i*15}%{{opacity:.22}}{12+i*15}%,94%{{opacity:1}}100%{{opacity:.22}}}}' for i in range(5))+'.q{stroke-dasharray:8 8;animation:q 1.2s linear infinite}@keyframes q{to{stroke-dashoffset:-16}}'
    b=T(40,48,a[0],'t')+T(40,76,a[1],'p')
    for i,(h,p,c) in enumerate(a[2]):
        x=40+i*186; b+=f'<g class="s{i}">'+box(x,118,168,150)+f'<circle cx="{x+30}" cy="150" r="15" fill="{"#7ec496" if c=="o" else "#f0b25c" if c=="w" else "#d61c26"}"/>'+f'<text x="{x+30}" y="156" class="h m" style="fill:#090708">{i+1}</text>'+T(x+16,192,h,'h')+''.join(T(x+16,216+k*19,q,'p') for k,q in enumerate(p.split('|')))+'</g>'
        if i<4: b+=f'<path class="l q" d="M{x+168} 193H{x+186}"/>'
    b+=box(40,296,920,52)+T(60,328,a[3],'h o'); svg(f'saves-{l}.svg',372,css,b,a[0])
def agacha(l,a):
    css='''.a{animation:a 8s infinite}@keyframes a{0%,10%{transform:none}18%,72%{transform:translateY(46px) scale(1,.62)}80%,100%{transform:none}}.b{animation:b 8s infinite}@keyframes b{0%,6%{fill:#231b1d}8%,16%{fill:#d61c26}18%,70%{fill:#231b1d}72%,75%{fill:#d61c26}77%,100%{fill:#231b1d}}
.g{animation:g 8s infinite;transform-origin:430px 205px}@keyframes g{0%,12%{transform:none;opacity:.5}22%,72%{transform:scale(.65);opacity:.9}82%,100%{transform:none;opacity:.5}}.v1{animation:x 8s infinite}@keyframes x{0%,14%{opacity:1}18%,72%{opacity:0}78%,100%{opacity:1}}.v2{animation:y 8s infinite}@keyframes y{0%,14%{opacity:0}20%,70%{opacity:1}76%,100%{opacity:0}}
.z1{animation:z 1.05s linear infinite}.z2{animation:z .6s linear infinite}@keyframes z{to{transform:translateX(-40px)}}'''
    b=T(40,48,a[0],'t')+T(40,76,a[1],'p')+box(40,110,240,190)+'<circle class="b" cx="100" cy="205" r="34" stroke="#f3ecea" stroke-width="3"/><circle cx="100" cy="205" r="15" fill="none" stroke="#f3ecea" stroke-width="4"/>'+f'<g class="v1">{T(148,200,a[2],"h")}{T(148,222,a[3],"p")}</g><g class="v2">{T(148,200,a[4],"h r")}{T(148,222,a[5],"p")}</g>'
    b+='<path d="M296 150v110" stroke="#3a2d2f"/><ellipse class="g" cx="430" cy="205" rx="124" ry="82" fill="#5a1318"/><g transform="translate(395,135)"><g class="a"><circle cx="35" cy="12" r="12" fill="#f3ecea"/><path d="M18 30Q35 20 52 30L58 78H12Z" fill="#d61c26"/><path d="M22 78L16 128M48 78L54 128" stroke="#f3ecea" stroke-width="8" stroke-linecap="round"/></g></g>'+T(430,322,a[6],'p m')
    b+=box(600,110,360,86)+T(620,140,a[7],'h')+f'<clipPath id="k"><rect x="620" y="156" width="320" height="22"/></clipPath><g clip-path="url(#k)"><path class="z1" d="M620 167H1000" stroke="#a49693" stroke-width="7" stroke-dasharray="20 20"/></g>'+box(600,214,360,86)+T(620,244,a[8],'h r')+'<clipPath id="j"><rect x="620" y="260" width="320" height="22"/></clipPath><g clip-path="url(#j)"><path class="z2" d="M620 271H1000" stroke="#f0343a" stroke-width="7" stroke-dasharray="20 20"/></g>'+T(780,322,a[9],'p m')
    svg(f'crouch-{l}.svg',344,css,b,a[0])
forge('en',['A mod inside a .forge, without unpacking it','The original data is never touched: only the index learns a new address, and it can forget it.','Index','Original','stays in the file','New data','added at the end','The way back is saved first','Switch off: identical, byte by byte'])
forge('es',['Un mod dentro de un .forge, sin desempaquetarlo','Los datos originales no se tocan: el índice aprende otra dirección, y la puede olvidar.','Índice','Original','sigue en el archivo','Datos nuevos','al final del archivo','Antes se guarda la vuelta atrás','Al apagarlo: idéntico, byte a byte'])
saves('en',['The save that lets you play always comes back','A copy is good only after the game has loaded it and let you play.',[('Copy','Taken before|every game','r'),('It loaded','You played 3 min:|marked as good','o'),('It closes','Twice on loading|a save never seen|working','w'),('Set aside','The broken one is|kept, not deleted','w'),('Back','The last good copy|returns by itself','o')],'Steam, Ubisoft Connect or any other store: it learns the folder by watching where the game writes.'])
saves('es',['Siempre vuelve la partida que sí te deja jugar','Una copia solo es buena después de que el juego la cargue y te deje jugar.',[('Copia','Antes de cada|sesión de juego','r'),('Cargó','Jugaste 3 min:|se marca buena','o'),('Se cierra','Dos veces al cargar|una partida que|nunca funcionó','w'),('Se aparta','La rota se guarda,|no se borra','w'),('Vuelve','Regresa sola la|última copia buena','o')],'Steam, Ubisoft Connect u otra tienda: aprende la carpeta mirando dónde escribe el juego.'])
agacha('en',['Crouch whenever you want, also in a fight','One button, the one you choose. It hides nothing from the game if you only tap it.','Hold','crouch','Tap','stand up','Guards see him from nearer','Crouched walk, 1.4 m/s','Crouched run, 2.5 m/s','Hood and neckerchief go up by themselves'])
agacha('es',['Agáchate cuando quieras, también en combate','Un botón, el que elijas. Si solo lo tocas, el juego lo recibe como siempre.','Mantener','agacharse','Toque','levantarse','Los guardias lo ven de más cerca','Andar agachado, 1,4 m/s','Correr agachado, 2,5 m/s','La capucha y el pañuelo se ponen solos'])
