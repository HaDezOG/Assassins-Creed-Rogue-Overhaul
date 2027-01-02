/* The scenes of the story, with a Shay made by hand. SIMULATED: the same code, without the game */
#define main main_
#include "gen/trucos.c"
#undef main
#include <assert.h>
static struct Pz { Q *vt; Q r1[2]; Q h; Q q; Q r2; char pad[0x100]; } z_[16]; static Q hz[16][3], vtz[64], lista_[16], vth[256], vto[64], hh_[8], ob_[8], a_[64]; static B c_[0x200];
static int arriba, masc; static void ve_(Q p, B si) { unsigned short *f = (void *)(p + 0x34); if (si) *f &= ~8; else *f |= 8; }
static int fPuesta(Q h) { return arriba ? 0 : 1; } static B fMasc(Q h) { return masc; } static Q fDa(Q o, int k) { return (Q)hh_; }
static int vis(Q id) { int i; for (i = 0; i < 16; i++) if (hz[i][2] == id) return SEVE((Q)&z_[i]); return -1; }
static void pon_(Q id, int si) { int i; for (i = 0; i < 16; i++) if (hz[i][2] == id) ve_((Q)&z_[i], si); }
static ULONGLONG T = 100000; static void corre(int ms, int n) { int k; for (k = 0; k < ms; k += 50) { T += 50; escSigue((Q)c_, T, n); } }
int main(void) { static const Q IDS_[16] = { 1055499200ull, 60039333567ull, BARBA_J, CUERPO_J, CAP_NO, CAP_SI, PELO_BAJO, PELO_ALTO, PAN_NO, PAN_SI, PELO_CORTO, 1, 3, 4, 5, 6 }; int i; DWORD o; Q c = (Q)c_; strcpy(dir, "Z:\\tmp\\tt\\"); VirtualProtect(DIR_, sizeof DIR_, PAGE_READWRITE, &o); for (i = 0; i < NCOSA; i++) DIR_[i] = (Q)CERO_; vtz[0x150 / 8] = (Q)ve_;
 for (i = 0; i < 16; i++) { z_[i].vt = vtz; hz[i][2] = IDS_[i]; *(Q *)((Q)&z_[i] + 0x18) = (Q)hz[i]; lista_[i] = (Q)&z_[i]; } *(Q *)(c + 0x78) = (Q)lista_; *(unsigned short *)(c + 0x82) = 16; DIR_[106] = (Q)vtz;
 vth[0x6f8 / 8] = (Q)fPuesta; vth[0x718 / 8] = (Q)fMasc; hh_[0] = (Q)vth; vto[0x90 / 8] = (Q)fDa; ob_[0] = (Q)vto; a_[8] = (Q)ob_; *(Q *)(c + 0x130) = (Q)a_; assert(cap(c) == (Q)hh_ && piezas(c, (Q[MAXV]){ 0 }, MAXV) == 16);
 /* playing, bareheaded: learns how the game has him */
 pon_(CAP_SI, 0); pon_(PELO_ALTO, 0); pon_(PAN_SI, 0); corre(2000, 0); assert(natural.vale && esc_.fase == ES_JUEGO && !enCine()); puts("ok aprende como lo tiene el juego");
 /* hood up and neckerchief on by the mod; a scene starts and the game only half undoes it */
 arriba = 1; masc = 1; panPuse = 1; pon_(CAP_SI, 1); pon_(CAP_NO, 0); pon_(PELO_ALTO, 1); pon_(PELO_BAJO, 0); pon_(PAN_SI, 1); pon_(PAN_NO, 0); corre(1000, 0);
 cineDura = 12; corre(50, 1); assert(enCine() && !vis(PAN_SI) && vis(PAN_NO)); puts("ok la panoleta cae en el primer instante de la escena");
 arriba = 0; pon_(CAP_SI, 0); pon_(CAP_NO, 1); pon_(PELO_CORTO, 0); corre(200, 1); assert(vis(PELO_BAJO) == 1 && !vis(PELO_ALTO)); puts("ok el pelo vuelve a ser el suyo con la capucha abajo"); assert(vis(BARBA_J) && vis(1) && vis(PELO_CORTO)); assert(enCineLargo() && velPuesta() == 1);
 pon_(PAN_SI, 1); corre(100, 1); assert(!vis(PAN_SI)); puts("ok si el juego la vuelve a ensenar, otra vez fuera");
 corre(3000, 1); corre(150, 0); assert(enCine()); corre(500, 1); assert(enCine()); corre(500, 0); assert(enCine() && esc_.fase == ES_SALE); corre(500, 1); assert(enCine() && esc_.tr > esc_.t0 && T - esc_.tr <= 500); puts("ok dos escenas seguidas son una, y la segunda vuelve a quitar lo que haya vuelto");
 corre(700, 0); assert(enCine() || esc_.fase == ES_JUEGO); corre(400, 0); assert(!enCine() && vis(PAN_SI) && !vis(PAN_NO)); puts("ok al acabar, la panoleta vuelve a donde el juego la tiene");
 /* the scene of a gas mission: the mask is the game's, not ours */
 panPuse = 0; corre(1000, 0); corre(500, 1); assert(vis(PAN_SI)); corre(1500, 0); puts("ok la mascara que pone la mision no se toca");
 /* the scene itself puts the hood up */
 masc = 0; pon_(PAN_SI, 0); pon_(PAN_NO, 1); corre(1000, 0); corre(500, 1); arriba = 1; pon_(CAP_SI, 1); pon_(CAP_NO, 0); pon_(PELO_ALTO, 1); pon_(PELO_BAJO, 0); corre(500, 1); assert(vis(CAP_SI) && vis(PELO_ALTO)); corre(1500, 0); puts("ok si la escena sube la capucha, manda ella");
 /* another Shay in the middle */
 corre(500, 1); esc_.masc = 1; { static B c2[0x200]; memcpy(c2, c_, sizeof c2); T += 50; escSigue((Q)c2, T, 1); assert(!esc_.masc); puts("ok otro Shay en mitad de la escena: nada pendiente del anterior"); T += 50; escSigue((Q)c2, T, 0); }
 /* the ponytail follows the hood, with or without having been somebody else */
 arriba = 0; masc = 0; panPuse = 0; pon_(CAP_SI, 0); pon_(CAP_NO, 1); pon_(PELO_ALTO, 0); pon_(PELO_BAJO, 1); pon_(PAN_SI, 0); corre(3000, 0); assert(!enCine()); pon_(PELO_CORTO, 0); corre(800, 0); assert(vis(PELO_CORTO) == 1); arriba = 1; corre(800, 0); assert(!vis(PELO_CORTO)); arriba = 0; corre(400, 0); assert(vis(PELO_CORTO)); puts("ok la coleta sigue a la capucha");
 ajenaMas(c, 12345); pon_(CAP_SI, 1); corre(800, 0); assert(!vis(CAP_SI) && vis(CAP_NO)); puts("ok tras llevar el aspecto de otro, nada de la capucha subida se queda");
 lookId = 5; lookSolo = 0; pon_(PELO_CORTO, 0); corre(800, 0); assert(!vis(PELO_CORTO)); lookId = 0; corre(400, 0); assert(vis(PELO_CORTO)); puts("ok convertido en otro, su pelo no sale");
 disSolo = 1; dis.nS = 1; dis.id = 69409638392ull; lookId = dis.id; corre(400, 0); assert(vis(PELO_ALTO) && !vis(PELO_BAJO) && !vis(PELO_CORTO)); dis.id = 1173255425ull; corre(400, 0); assert(!vis(PELO_ALTO) && vis(PELO_BAJO) && vis(PELO_CORTO)); dis.id = CON_CAPUCHA; corre(400, 0); assert(!vis(PELO_ALTO) && !vis(PELO_BAJO) && !vis(PELO_CORTO)); dis.id = 69409638392ull; corre(400, 0); lookId = 0; dis.nS = 0; disSolo = 0; dis.id = 0; corre(1200, 0); assert(!vis(PELO_ALTO) && vis(PELO_BAJO) && vis(PELO_CORTO)); puts("ok cada sombrero con su pelo, y al volver el suyo");
 { Q in_[1] = { 0 }; int k_; for (k_ = 0; k_ < 16; k_++) if (hz[k_][2] == PELO_CORTO || hz[k_][2] == PELO_BAJO || hz[k_][2] == 60039333567ull) assert(suCabeza((Q)&z_[k_], in_)); puts("ok rostro, pelo y coleta son suyos con ropa de otro"); }
 escOrig = 0; T += 100; escSigue(c, T, 1); assert(!enCine()); puts("ok apagado en el archivo, no hace nada"); puts("TODO OK"); return 0; }
