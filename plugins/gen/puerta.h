/* When it is safe to touch the world. Nothing here calls the game, so it is tested on its own (puerta_prueba.c).
   A loaded game has to be 5 s old and see him move once. After that a pause does not start the wait again:
   it only starts again when he really goes away for more than a second and a half (loading), or is somebody else.
   The big map takes him away too: if the very same player comes back to the very same place and nothing was loaded meanwhile, half a second is enough. */
#define ESPERA_CARGA 5000 /* he can only walk once the game has given him the controls: that is the real sign, this is a margin on top */
static int waitPause(ULONGLONG now){ULONGLONG last=lastPauseDraw;return last && now-last<350;}
typedef struct { Q player,entity; ULONGLONG since,seen; } LoadGuard;
typedef struct { LoadGuard g; ULONGLONG falta,sample; float x,y; int tracking,ready,nuevo,abre,corte; struct { Q c,e; float x,y; int reg,vale; } antes; int vuelve; } Puerta;
/* A scene of the story often ends with another Shay in the same place, and nothing was loaded: it was waiting 8.5 s and for him to walk, and meanwhile the red blades and the rest were missing (session of 29 December 2026).
   puEsc: when a scene was last seen. Then a second after the end of the scene is enough. If he was gone for a while (corte) or a place was loaded, it is a load like any other */
static volatile ULONGLONG puEsc;
static int puerta(Puerta*p,ULONGLONG t,int pausa,Q c,Q e,int valid,float x,float y,int reg){
 p->nuevo=p->abre=0;
 if(pausa){ if(p->g.player)p->g.seen=t; p->falta=0; return 0; }
 if(!c||!e){ if(!p->falta)p->falta=t; if(p->g.player){ if(t-p->falta>1500){ Puerta v=*p; *p=(Puerta){.falta=v.falta,.nuevo=1}; p->antes=v.antes; p->corte=1; } else p->g.seen=t; } return 0; }
 p->falta=0;
 if(p->g.player!=c||p->g.entity!=e||t-p->g.seen>4000){ Puerta v=*p; *p=(Puerta){.g={c,e,t,t},.nuevo=1}; p->corte=v.corte; if(v.antes.vale){ p->antes=v.antes; } if(v.antes.vale&&v.antes.c==c&&v.antes.e==e&&v.antes.reg==reg){ p->antes=v.antes; p->vuelve=1; } }
 p->g.seen=t;
 if(!p->ready&&!p->corte&&valid&&p->antes.vale&&p->antes.reg==reg&&puEsc&&puEsc+4000>p->g.since&&t-puEsc>=900&&t-p->g.since>=900&&x>-1000000&&x<1000000&&y>-1000000&&y<1000000&&(x||y)){ p->ready=p->abre=1; return 1; }
 if(p->ready){ if(valid){ p->antes.c=c; p->antes.e=e; p->antes.x=x; p->antes.y=y; p->antes.reg=reg; p->antes.vale=1; p->corte=0; } return valid; }
 if(p->vuelve&&valid){ float a=x-p->antes.x,b=y-p->antes.y; if(p->antes.reg!=reg||!(a*a+b*b<9)) p->vuelve=p->antes.vale=0; else if(t-p->g.since>=500){ p->ready=p->abre=1; return 1; } else return 0; }
 if(!valid||!(x>-1000000&&x<1000000&&y>-1000000&&y<1000000)){ p->tracking=0; return 0; }
 if(!p->tracking){ p->x=x;p->y=y;p->sample=t;p->tracking=1; return 0; }
 float dx=x-p->x,dy=y-p->y,d=dx*dx+dy*dy;
 if(d>900){ p->x=x;p->y=y;p->sample=t; return 0; }
 if(t-p->g.since>=ESPERA_CARGA&&t-p->sample>=1500&&d>=.25f){ p->ready=p->abre=1; }
 return p->ready; }
/* The game has put its world away (title, loading, starting again from somewhere): whoever was there is nobody now, even if the next one is in the same address. fuerte: another game or a whole load, and then not even the place where he was is good */
static void puertaSuelta(Puerta*p,int fuerte){ Puerta v=*p; *p=(Puerta){.nuevo=v.g.player!=0}; p->antes=v.antes; p->corte=v.corte||fuerte; if(fuerte) p->antes.vale=0; }
/* which scene can be ended: not a gesture in the middle of the game, and not one that has just begun or is about to end */
static int saltable(float p,float d,int solo){ return d>=(solo?8.f:4.f)&&d<1200&&p>=(solo?1.5f:.7f)&&d-p>1.f; }
