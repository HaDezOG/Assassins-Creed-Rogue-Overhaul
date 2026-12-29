/* The guards of the red blades, with materials of our own in memory: a live one, one the game freed, and one with something else in its place */
#define main main_
#include "gen/trucos.c"
#undef main
#include <assert.h>
static Q TX[8], hT[2], MAT_A[32], MAT_B[32], SET[0x70], alfa[4];
int main(void){ extern Q DIR_[]; Q vm=0x1111000,vt=0x2222000; int i; Q *dir=(Q*)DIR_; DWORD o; VirtualProtect(dir,8*136,PAGE_READWRITE,&o); dir[108]=vm; dir[107]=vt;
 alfa[0]=(Q)TX; alfa[1]=0x8000000000000000ull; TX[0]=vt; hT[0]=(Q)TX; Asa asa={(Q)MAT_A,1,0x80000001u,0};
 MAT_A[0]=vm; MAT_A[3]=(Q)alfa; MAT_A[13]=(Q)SET; SET[0]=(Q)hT; memcpy(MAT_B,MAT_A,sizeof MAT_A);
 assert(sanoM((Q)MAT_A)); assert(!sanoM(0)); assert(!sanoM(0x3f80000000000000ull)); { Q s=MAT_A[3]; MAT_A[3]=0x3f80000000000000ull; assert(!sanoM((Q)MAT_A)); MAT_A[3]=s; } puts("ok el puntero basura del fallo real (3f80000000000000) se rechaza");
 struct Roja *r=rojaDe((Q)&asa,(Q)MAT_A); assert(r&&r->n==1&&r->fase==1); assert(rojaDe((Q)&asa,(Q)MAT_A)==r); assert(hojasBien(r));
 r->nuevo=(Q)MAT_B; r->h18=MAT_B[3]; MAT_B[4]=(Q)&r->as_; r->am.p=(Q)MAT_B; r->am.fuerte=0x80100000u; r->fase=4; assert(viva(r)); repasaRojas(); assert(r->fase==4); puts("ok el material vivo se conserva");
 MAT_B[3]=0x3f80000000000000ull; assert(!viva(r)); repasaRojas(); assert(r->fase==3&&r->nuevo==0&&r->am.p==(Q)MAT_A&&sanoM(datosDe((Q)&r->am))); puts("ok liberado por el juego: se rehace, y mientras se ve el original");
 r->nuevo=(Q)MAT_B; r->fase=4; TX[0]=5; repasaRojas(); assert(r->fase==10&&r->asa==0); assert(rojaDe((Q)&asa,(Q)MAT_A)!=r); puts("ok si tambien falta la hoja, se suelta sin tocarla");
 assert(asaMia((Q)&r->am)==r&&!asaMia((Q)&asa)); void*p=VirtualAlloc(0,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE); VirtualFree(p,0,MEM_RELEASE); assert(!sanoM((Q)p)); puts("ok memoria devuelta a Windows"); return 0; }
