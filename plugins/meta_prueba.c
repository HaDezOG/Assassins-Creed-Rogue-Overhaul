/* The goal of a mission, with icons made by hand in memory like the ones seen in the game */
#define main main_
#include "gen/trucos.c"
#undef main
#include <assert.h>
static Q ids[8][2]; static B *z; static int nz; static void icono(float x,float y,int k,Q id,int f){ B*p=z+nz++*0x90; ids[k][0]=id; *(Q*)p=0x1112220; ((float*)(p+8))[0]=x; ((float*)(p+8))[1]=y; ((float*)(p+8))[2]=2; *(Q*)(p+0x28)=(Q)&ids[k][1]; *(int*)(p+0x80)=f; }
int main(void){ extern Q DIR_[]; DWORD o; int i; VirtualProtect(DIR_,8*136,PAGE_READWRITE,&o); DIR_[112]=0x1112220; DIR_[113]=0x1113330; z=VirtualAlloc(0,1<<16,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE); Busca u={0}; u.dm=u.dp=1e9f; u.yo.x=u.yo.y=1000;
 for(i=0;i<22;i++) icono(1057,1000,0,0x8103d80ef,0x11015121); for(i=0;i<24;i++) icono(1118,1000,1,META_ID,0x10d0d); icono(1020,1000,1,META_ID,0x10d0d); icono(1005,1000,2,0x55,0xd0d);
 assert(miraZona(&u,(char*)z,1<<16)); i=eligeMeta(u.m,u.nm); assert(i>=0&&u.m[i].id==META_ID&&u.m[i].n==24&&(int)(u.m[i].d+.5f)==118); puts("ok elige el objetivo real y no el resto viejo ni un icono fijo");
 for(i=0;i<20;i++) icono(1040,1000,1,META_ID,0x10d0d); u.nm=0; miraZona(&u,(char*)z,1<<16); i=eligeMeta(u.m,u.nm); assert((int)(u.m[i].d+.5f)==40); puts("ok con dos objetivos, el mas cercano"); assert(eligeMeta(u.m,0)==-1); puts("ok sin objetivos no inventa"); return 0; }
