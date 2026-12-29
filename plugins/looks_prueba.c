/* Two looks in a hurry and back: nothing of anybody else may stay in sight. The pieces are made by hand */
#define main main_
#include "gen/trucos.c"
#undef main
#include <assert.h>
static struct Pz { Q *vt; Q r1[2]; Q h; Q q; Q r2; char pad[0x100]; } z_[40]; static Q hz[40][3], vtz[64], lista_[40]; static B c_[0x200], cc2[8];
static void ve_(Q p, B si) { unsigned short *f = (void *)(p + 0x34); if (si) *f &= ~8; else *f |= 8; }
static int vis(int i) { return !(*(unsigned short *)((Q)&z_[i] + 0x34) & 8); }
int main(void) { int i; Q c = (Q)c_, v[MAXV]; strcpy(dir, "Z:\\tmp\\tt\\"); DWORD o; VirtualProtect(DIR_, sizeof DIR_, PAGE_READWRITE, &o); for (i = 0; i < NCOSA; i++) DIR_[i] = (Q)CERO_; vtz[0x150 / 8] = (Q)ve_;
 for (i = 0; i < 40; i++) { z_[i].vt = vtz; hz[i][2] = 1000 + i; *(Q *)((Q)&z_[i] + 0x18) = (Q)hz[i]; lista_[i] = (Q)&z_[i]; } *(Q *)(c + 0x78) = (Q)lista_; *(unsigned short *)(c + 0x82) = 32;
 DIR_[106] = (Q)vtz; assert(piezas(c, v, MAXV) == 32);
 /* 0..11 his own, 12..21 the first one, 22..31 the second */ for (i = 12; i < 32; i++) { ajenaMas(c, (Q)&z_[i]); ve_((Q)&z_[i], 0); } assert(nAje == 20 && ajena(c, (Q)&z_[12]) && !ajena(c, (Q)&z_[0])); ajenaMas(c, (Q)&z_[12]); assert(nAje == 20);
 ajeT = GetTickCount64() - 600; ve_((Q)&z_[13], 1); ve_((Q)&z_[14], 1); ve_((Q)&z_[25], 1); disLimpia(c, GetTickCount64()); for (i = 0; i < 12; i++) assert(vis(i)); for (; i < 32; i++) assert(!vis(i)); puts("ok lo ajeno que queda a la vista se guarda, lo suyo no se toca");
 ve_((Q)&z_[20], 1); Sleep(150); disLimpia(c, GetTickCount64()); assert(!vis(20)); puts("ok si el juego lo vuelve a ensenar, otra vez fuera"); hz[20][2] = 5; ve_((Q)&z_[20], 1); Sleep(150); disLimpia(c, GetTickCount64()); assert(vis(20)); puts("ok una pieza nueva en el mismo sitio de memoria es suya");
 { ULONGLONG t = GetTickCount64() + 1000; disLimpia((Q)cc2, t); ajenaMas((Q)cc2, (Q)&z_[1]); assert(nAje == 1); puts("ok otro cuerpo empieza de cero"); } puts("TODO OK"); return 0; }
