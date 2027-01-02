/* The sword alone: a Shay made by hand, with his sheath, his hands and the game's own tables of which kind goes where */
#define main main_
#include "gen/trucos.c"
#undef main
#include <assert.h>
typedef struct { B b[0x80]; } Arma; typedef struct { Q w; int r, n; } Asid; static Arma ar[6]; static B ent[6][0x40]; static Asid as[0x28]; static Q pa[0x28]; static Q vt_[0x100], h4v[0x40], h4_[4], act_[0x40], per[0x40], jug[0x20], amo[4], bolsa_[4]; static B enti[0x200]; static Q hu_[8], salu_[0x28]; static int elegida = 9, escritas, ultima;
#define T_(i) (*(int *)(ar[i].b + 0x40))
static Q clase_(void) { return 0x77; } static Q parte_(Q w, Q k) { int i; assert(k == 0x77); for (i = 0; i < 6; i++) if (w == (Q)ent[i]) return (Q)&ar[i]; return 0; } static Q sitio_(Q h, int s) { (void)h; assert(s > 0 && s < 0x28); pa[s] = (Q)&as[s]; return (Q)&pa[s]; }
static Q cuerpo_(Q o, int k) { (void)o; (void)k; return (Q)(per + 0x10); } static Q jugador(Q e) { assert(e == (Q)enti); return (Q)jug; } static int lee_(Q *b, int *o) { assert(*b == (Q)bolsa_); *o = elegida; return 1; } static int pon_(Q *b, int n) { assert(*b == (Q)bolsa_); elegida = n; escritas++; return 1; }
static void en(int s, int i) { as[s].w = i < 0 ? 0 : (Q)ent[i]; as[s].n = i < 0 ? 0 : (int)0x80000001; }
/* what the game does to draw: the place for the kind that is chosen, and only if what is there is of that kind (0x14173da70) */
static int saca_(void) { int k = elegida == 9 ? 7 : elegida == 2 ? 1 : elegida == 3 ? 3 : 0, t; unaArma((Q)(per + 0x10), 3, &t); return k && t == k ? k : 0; }
int main(void) { int i; DWORD o; static B c_[0x200]; Q c = (Q)c_; ULONGLONG t = 1000; strcpy(dir, "Z:\\tmp\\tt\\"); VirtualProtect(DIR_, sizeof DIR_, PAGE_READWRITE, &o); for (i = 0; i < NCOSA; i++) DIR_[i] = (Q)CERO_; DIR_[13] = (Q)jugador; DIR_[139] = (Q)lee_; DIR_[140] = (Q)pon_; buscado = 1; edicion = 3; balaClase = clase_; balaParte = parte_;
 *(Q *)(c_ + 0x130) = (Q)act_; act_[8] = (Q)h4_; h4_[0] = (Q)h4v; h4v[0x90 / 8] = (Q)cuerpo_; per[0x10] = (Q)vt_; vt_[0x2f8 / 8] = (Q)sitio_; per[0xf] = (Q)amo; amo[1] = (Q)enti; enti[0xd0] = 1; BASE = (Q)GetModuleHandleA(0); *(Q *)(enti + 0x130) = (Q)hu_; hu_[6] = (Q)salu_; salu_[0] = (Q)vt_; jug[6] = (Q)bolsa_;
 T_(0) = 7; T_(1) = 8; T_(2) = 7; T_(3) = 3; T_(4) = 1; en(3, 0); en(6, 1); assert(cap(c) == (Q)(per + 0x10)); unaHay = 1;
#define PASA(n) for (i = 0; i < n; i++) unaSigue(c, t += 40)
 PASA(20); assert(T_(0) == 7 && !escritas && saca_() == 7); puts("ok sin elegir nada, no se toca nada");
 unaV = 1; unaAviso = 3; PASA(3); assert(T_(0) == 1 && T_(1) == 8 && elegida == 2 && saca_() == 1 && unaAviso == 1); puts("ok la espada sola: el juego la encuentra y la saca; la daga no cambia");
 i = escritas; { int e = escritas; PASA(50); assert(escritas == e); } puts("ok no se repite en cada cuadro");
 elegida = 9; PASA(1); assert(elegida == 2 && saca_() == 1); puts("ok si en la rueda vuelve a elegir las espadas, sigue sola");
 en(3, 2); elegida = 9; PASA(2); assert(T_(2) == 1 && elegida == 2 && saca_() == 1); puts("ok al ponerse otra espada, tambien");
 en(3, -1); en(1, 2); unaV = 0; unaAviso = 3; PASA(5); assert(T_(2) == 1 && elegida == 2 && unaAviso == 2); puts("ok con ella en la mano espera"); en(1, -1); en(3, 2); PASA(3); assert(T_(2) == 7 && elegida == 9 && saca_() == 7); puts("ok al guardarla, vuelve la pareja");
 T_(0) = 7; en(3, 0); unaV = 1; PASA(3); en(1, 3); elegida = 3; PASA(10); assert(elegida == 3 && T_(3) == 3); puts("ok un hacha quitada a otro no se toca, ni lo elegido"); en(1, -1); en(3, 4); { int e = escritas; PASA(10); assert(T_(4) == 1 && escritas == e); } puts("ok si en la funda hay una espada que no es suya, tampoco");
 en(3, 0); elegida = 2; unaV = 2; PASA(20); assert(T_(0) == 3 && elegida == 3 && saca_() == 3); unaV = 1; PASA(20); assert(T_(0) == 1 && elegida == 2); unaV = 0; PASA(20); assert(T_(0) == 7 && elegida == 9); puts("ok de una forma a otra y de vuelta");
 unaPuse = 7; elegida = 2; unaMira = 1; PASA(3); assert(elegida == 9 && !unaMira && T_(0) == 7); puts("ok si la partida se guardo con la espada sola y luego se quita, vuelve a tener arma");
 unaV = 1; edicion = 2; PASA(5); assert(T_(0) == 7); puts("ok fuera de la Experimental no hace nada"); edicion = 3; balaClase = 0; PASA(5); assert(T_(0) == 7); puts("ok si no se reconoce el juego, nada"); balaClase = clase_;
 /* the style withdrawn: what it had left behind is put right, and nothing of his is called what it isn't */
 { UnaVe v; unaHay = 0; unaV = 1; unaMira = 1; unaPuse = 7; T_(0) = 7; T_(1) = 8; en(1, -1); en(2, -1); en(3, 0); en(6, 1); elegida = 9; i = escritas; for (o = 0; o < 40; o++) unaSigue(c, t += 300); assert(T_(0) == 7 && T_(1) == 8 && elegida == 9 && escritas == i); puts("ok retirada: aunque siga marcada, no cambia nada");
 elegida = 2; for (o = 0; o < 10; o++) unaSigue(c, t += 300); assert(elegida == 9 && T_(0) == 7 && saca_() == 7); puts("ok si quedo elegida 'una espada', vuelve a su pareja y se puede sacar");
 elegida = 3; for (o = 0; o < 10; o++) unaSigue(c, t += 300); assert(elegida == 9); elegida = 0; i = escritas; for (o = 0; o < 10; o++) unaSigue(c, t += 300); assert(elegida == 0 && escritas == i); puts("ok los punos o la hoja oculta no se tocan");
 en(1, 3); elegida = 3; for (o = 0; o < 10; o++) unaSigue(c, t += 300); assert(elegida == 3); en(1, -1); en(3, 4); elegida = 2; for (o = 0; o < 10; o++) unaSigue(c, t += 300); assert(elegida == 2); puts("ok un arma quitada a otro, en la mano o en la funda, se queda");
 en(3, -1); elegida = 2; v = unaLee((Q)(per + 0x10), (Q)bolsa_); assert(unaFalta(&v) == 1); elegida = 9; v = unaLee((Q)(per + 0x10), (Q)bolsa_); assert(v.daga == 6 && !v.pri && unaFalta(&v) == 2); en(6, -1); v = unaLee((Q)(per + 0x10), (Q)bolsa_); assert(!unaFalta(&v)); en(6, 1); en(1, 0); v = unaLee((Q)(per + 0x10), (Q)bolsa_); assert(!unaFalta(&v) && v.pri == 1); puts("ok la daga sin su espada: eso es que falta; sin ninguna, o con ella en la mano, no");
 /* the dagger alone, whole: everything read from his body and the order given, with the functions of the game made by hand */ assert(unaModelo(0, 1) == 73085459055ull && unaModelo(0, 0) == 73085458986ull && unaModelo(5, 0) == armaId(0, 5, 0));
 assert(unaPareja(73085459055ull) == 73085458986ull && unaPareja(armaId(0, 5, 1)) == armaId(0, 5, 0) && !unaPareja(5)); puts("ok cada daga, con su espada"); }
 puts("TODO OK"); return 0; }
