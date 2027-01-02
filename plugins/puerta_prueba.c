#include <assert.h>
#include <stdio.h>
typedef unsigned long long Q,ULONGLONG; static ULONGLONG lastPauseDraw;
#include "gen/puerta.h"
int main(){ Puerta p={0}; ULONGLONG t=1000; float x=0; int i,r=0,reg=1;
 #define CORRE(ms,pausa,c,e,vx) for(i=0;i<(ms)/50;i++){ t+=50; x+=(vx)*.05f; r=puerta(&p,t,pausa,c,e,1,x,0,reg); }
 CORRE(20000,0,1,2,0); assert(!r); puts("ok quieto (menu de titulo): nunca se abre");
 p=(Puerta){0}; CORRE(4500,0,1,2,2); assert(!r); CORRE(1000,0,1,2,2); assert(r); puts("ok se abre a los 5 s caminando");
 CORRE(60000,1,0,0,0); assert(!r); CORRE(50,0,1,2,0); assert(r); puts("ok tras 60 s de pausa vuelve al instante");
 CORRE(1000,0,0,0,0); assert(!r); CORRE(50,0,1,2,0); assert(r); puts("ok un hueco de 1 s no reinicia");
 CORRE(3000,0,0,0,0); assert(!p.g.player); reg++; CORRE(4500,0,1,2,2); assert(!r); CORRE(4000,0,1,2,2); assert(r); puts("ok una carga (3 s sin jugador) reinicia la espera, aun con la misma direccion");
 CORRE(100,0,7,8,2); assert(!r); puts("ok otro jugador reinicia");
 CORRE(9000,0,7,8,2); assert(r); CORRE(5000,1,0,0,0); CORRE(3000,0,0,0,0); reg++; CORRE(100,0,7,8,2); assert(!r); puts("ok cargar partida desde la pausa reinicia");
 p=(Puerta){0}; CORRE(10000,0,1,2,2); assert(r); CORRE(20000,0,0,0,0); assert(!p.g.player); CORRE(300,0,1,2,0); assert(!r); CORRE(400,0,1,2,0); assert(r); puts("ok cerrar el mapa grande: lista en medio segundo, sin caminar");
 CORRE(20000,0,0,0,0); reg++; CORRE(5000,0,1,2,0); assert(!r); puts("ok si entre medias se cargo algo, espera completa");
 p=(Puerta){0}; CORRE(10000,0,1,2,2); CORRE(20000,0,0,0,0); x+=50; CORRE(5000,0,1,2,0); assert(!r); puts("ok si aparece en otro sitio, espera completa");
 p=(Puerta){0}; CORRE(10000,0,1,2,2); CORRE(20000,0,0,0,0); CORRE(5000,0,3,2,0); assert(!r); puts("ok si es otro jugador, espera completa");
 /* the session of 29 December 2026: a scene ends with another Shay and nothing was loaded */
 p=(Puerta){0}; reg++; CORRE(10000,0,1,2,2); assert(r); for(i=0;i<200;i++){ t+=50; puEsc=t; r=puerta(&p,t,0,1,2,1,x,0,reg); } assert(r); for(i=0;i<40;i++){ t+=50; puEsc=t; r=puerta(&p,t,0,9,8,1,x,0,reg); assert(!r); } for(i=0;i<16;i++){ t+=50; r=puerta(&p,t,0,9,8,1,x,0,reg); assert(!r); } CORRE(200,0,9,8,0); assert(r); puts("ok tras una escena con otro Shay: un segundo, sin caminar");
 for(i=0;i<40;i++){ t+=50; puEsc=t; r=puerta(&p,t,0,9,8,1,x,0,reg); } CORRE(3000,0,0,0,0); CORRE(3000,0,5,6,0); assert(!r); puts("ok si tras la escena desaparecio (carga), espera completa");
 p=(Puerta){0}; CORRE(10000,0,1,2,2); assert(r); puEsc=t; reg++; CORRE(3000,0,5,6,0); assert(!r); puts("ok si tras la escena se cargo un sitio, espera completa"); puEsc=0;
 /* the game puts its world away: title, loading, starting again. The same address afterwards is nobody he knows */
 p=(Puerta){0}; reg++; CORRE(10000,0,1,2,2); assert(r); puertaSuelta(&p,0); assert(p.nuevo&&!p.ready&&!p.g.player&&p.antes.vale); puertaSuelta(&p,0); assert(!p.nuevo); CORRE(300,0,1,2,0); assert(!r); CORRE(400,0,1,2,0); assert(r); puts("ok una carga corta en el mismo sitio: medio segundo"); puertaSuelta(&p,0); x+=50; CORRE(4500,0,1,2,2); assert(!r); CORRE(1500,0,1,2,2); assert(r); puts("ok y en otro sitio (punto de control), espera completa aunque sea la misma direccion");
 puertaSuelta(&p,1); assert(!p.antes.vale); CORRE(4500,0,1,2,2); assert(!r); CORRE(1500,0,1,2,2); assert(r); puts("ok una partida cargada: ni el sitio de antes vale");
 assert(!saltable(1,2,0)&&!saltable(.2f,30,0)&&saltable(1,30,0)&&!saltable(1,6,1)&&saltable(2,30,1)&&!saltable(29.5f,30,0)&&!saltable(2,99999,0)); puts("ok gestos cortos y escenas recien empezadas no se saltan"); return 0; }
