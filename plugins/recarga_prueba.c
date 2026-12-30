/* Loading: the function that loads is looked for in the real programs, and a weapon made by hand goes through what a player does */
#define main main_
#include "gen/trucos.c"
#undef main
#include <assert.h>
static float capa[2]={1,1}; static Q fGrafo(Q o){ return o==77?88:0; } static void fPon(Q g,float f,int k,int s,int e){ assert(g==88&&!s); capa[k]=f; } static float fDa(Q g,int k,int s){ return capa[k]; }
static B cuerpo[0x3000],arma[0x100],parte[0x100],datos[0x40]; static Q refw[4],refp[2],vt[512]; static Q clase_(void){ return 5; } static Q parte_(Q w,Q c){ assert(w==(Q)arma&&c==5); return (Q)parte; }
static int ranura(Q h,int t,int z){ return t==0x12?3:0x27; } static Q dame(Q h,int s){ assert(s==3); return (Q)refp; }
#define TENGO (*(int*)(datos+0x10))
int main(int n_,char**a_){ int i,k; for(k=1;k<n_;k++){ FILE*f=fopen(a_[k],"rb"); assert(f); static B b[0x2400000]; fseek(f,0x400,0); i=fread(b,1,0x2353800,f); fclose(f); balaClase=0; balaBusca(b,i); assert(balaClase&&balaParte&&b[(B*)balaClase-b]==0x48&&b[(B*)balaClase-b+1]==0x8b&&b[(B*)balaClase-b+2]==5&&(*(B*)balaParte==0x53||*(unsigned short*)balaParte==0x5340)); printf("ok en el juego %d: %llx %llx\n",k,(Q)balaClase-(Q)b+0x1000,(Q)balaParte-(Q)b+0x1000); }
 static B o[0x200]; Q h=(Q)cuerpo+0x400; *(Q*)(h-0x1f0+0x1e8)=77; *(Q*)h=(Q)vt; vt[0x3a8/8]=(Q)ranura; vt[0x2f8/8]=(Q)dame; refp[0]=(Q)refw; refw[0]=(Q)arma; ((int*)refw)[3]=0x80000001; *(Q*)(parte+0x78)=(Q)datos; *(int*)(datos+0x14)=4; balaClase=clase_; balaParte=parte_; agaF[0]=(Q)fGrafo; agaF[1]=(Q)fPon; agaF[2]=(Q)fDa;
 ULONGLONG t=GetTickCount64()+100000; V4 p={0},q; int n; Bala b[8]; TENGO=0; assert(balasLee(h,b)==1&&!b[0].n&&b[0].c==4); puts("ok lee cargadas y capacidad");
 #define C(ms) for(n=i=0;i<(ms);i+=12){ t+=12; agaAnda(h,p,t,&q); n+=cargaSigue(h,1,t); }
 cargaV=3; C(500) assert(!n&&capa[0]==1); tL1=GetTickCount64(); tL1=t; C(700) assert(cargando&&capa[1]==3&&capa[0]==3); puts("ok x3");
 for(k=1;k<5;k++){ C(1000) assert(cargando&&capa[1]==3); TENGO=k; } C(200) assert(capa[1]>1); C(400) assert(!cargando&&!cargaDe&&capa[0]==1&&capa[1]==1&&cargaV==3); puts("ok cuatro canones, mas largo que el tiempo adivinado, y acaba al llenarse");
 tL1=t; C(300) assert(!n&&capa[1]==1); puts("ok todo cargado: el boton no acelera nada");
 TENGO=0; tL1=t; C(400) assert(capa[1]==3); tAccion=t; C(60) assert(capa[0]==1&&capa[1]==1&&!cargando&&cargaDe); C(900) TENGO=1; C(400) assert(capa[1]==3); TENGO=4; C(800) assert(capa[1]==1&&!cargaDe); puts("ok otro boton la detiene un momento y sigue a x3 si continua cargando");
 TENGO=0; tL1=t; C(400) tApunta=t; C(5400) assert(!cargaDe&&capa[1]==1); puts("ok si se interrumpe de verdad, vuelve a normal"); tL1=t; C(400) assert(capa[1]==3); puts("ok y la siguiente vuelve a x3"); C(2000) assert(!cargaDe&&capa[1]==1);
 TENGO=1; C(400) assert(capa[1]==3&&cargaDe); C(600) TENGO=4; C(800) assert(!cargaDe&&capa[1]==1); puts("ok desde el teclado: se ve en el arma");
 TENGO=0; agachado=1; tL1=t; C(600) assert(capa[1]==3&&capa[0]==3); agaPalanca=t+300; capa[0]=1; C(300) assert(capa[1]==3&&capa[0]<1.7f); agachado=0; agaPalanca=0; C(200) assert(capa[1]==3); TENGO=4; C(800) assert(capa[0]==1&&capa[1]==1); puts("ok agacharse, andar agachado y levantarse no la pierden");
 { static const float F[4]={1,1.5f,2,3}; for(k=0;k<4;k++){ cargaV=k; TENGO=0; tL1=t; C(600) assert(fabsf(capa[1]-F[k])<.01f); cargaSigue(h,0,t+=20); assert(capa[1]==1); } puts("ok x1, x1.5, x2 y x3, y una escena la suelta"); }
 cargaV=3; TENGO=1; C(400) TENGO=0; C(900) assert(!cargaDe&&capa[1]==1); puts("ok vacia y baja el brazo: el juego no recarga, y aqui tampoco se acelera nada"); C(5000) TENGO=1; C(200) TENGO=0; for(n=i=0;i<900;i+=12){ t+=12; tApunta=t; agaAnda(h,p,t,&q); n+=cargaSigue(h,1,t); } assert(cargaDe&&capa[1]==3); C(700) TENGO=4; C(900) assert(!cargaDe&&capa[1]==1); puts("ok vacia y sigue apuntando: recarga sola, a x3");
 TENGO=0; C(900) tHerr=t; C(500) assert(cargaDe&&capa[1]==3); TENGO=4; C(900) assert(!cargaDe); TENGO=3; C(700) tHerr=t; C(300) assert(!cargaDe); TENGO=4; C(300); puts("ok el boton de la herramienta: recarga solo con todas vacias");
 balaClase=0; cargaV=3; tL1=t; C(600) assert(capa[1]==3); C(2400) assert(capa[1]==1); puts("ok sin esos numeros, como antes");
 /* clothes: what is asked and how long it lasts */
 { static const int T[]={T_CPEL,T_CCOR,T_CESC,T_CAGA,T_CVIS,T_CHUM}; for(i=0;i<6;i++) quiero[T[i]]=1; quiero[T_CCER]=0; rato=1500; t=1000000; memset(moT,0,sizeof moT); assert(!moCuales(t,MO_CAP)); puts("ok tranquilo: nada"); moT[1]=t; moT[0]=t+3000; assert(moCuales(t+100,MO_CAP)==MO_CORRE); t+=4000; assert(moCuales(t,MO_CAP)==MO_PELEA); puts("ok deja de correr y sigue la pelea: puesta"); t+=2000; assert(!moCuales(t,MO_CAP)); moT[3]=t; moT[6]=t; assert(moCuales(t+1000,MO_CAP)==(MO_AGA|MO_HUMO)); moT[6]=t+2000; assert(moCuales(t+2100,MO_CAP)==MO_HUMO); puts("ok se levanta dentro del humo: puesta"); moT[5]=t+9000; assert(!moCuales(t+9001,MO_CAP)); puts("ok enemigo cerca, apagado de serie"); rato=5000; memset(moT,0,sizeof moT); moT[3]=t; assert(moCuales(t+4900,MO_CAP)&&!moCuales(t+5001,MO_CAP)); puts("ok la espera elegida"); }
 puts("TODO OK"); return 0; }
