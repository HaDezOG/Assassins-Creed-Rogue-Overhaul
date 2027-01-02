/* Who sails with him: the two rules of the game made by hand, with their numbers and their order */
#define main main_
#include "gen/trucos.c"
#undef main
#include <assert.h>
typedef struct { int a; Q cond, out; unsigned short cap, n; int r; } Camb; static Q ot[3][2], manA[4], manB[4]; static Camb cT[1], cA[2]; static B oT[0x60], oA[0x60]; static int cargadas;
static Q tabla_; static Q fuerte(Q t, Q id, Q x) { (void)x; assert(t == (Q)&tabla_); if (!cargadas) return 0; return id == CR_TEMPLA ? (Q)manA : id == CR_ASES ? (Q)manB : 0; }
enum { T1 = 0x730000, A1 = 0xa60000, A2 = 0xed0000, CO = 0x360000, C1 = 0xd30000, C2 = 0x710000, C3 = 0xf90000 };
static void monta(void) { ot[0][0] = T1; ot[1][0] = A1; ot[2][0] = A2; ot[0][1] = ot[1][1] = ot[2][1] = CO; cT[0] = (Camb){ 0, C1, (Q)ot[0], 2, 2 }; cA[0] = (Camb){ 0, C2, (Q)ot[1], 2, 2 }; cA[1] = (Camb){ 0, C3, (Q)ot[2], 2, 2 }; *(Q *)(oT + 0x18) = (Q)cT; *(unsigned short *)(oT + 0x22) = 1; *(Q *)(oA + 0x18) = (Q)cA; *(unsigned short *)(oA + 0x22) = 2; manA[0] = (Q)oT; manB[0] = (Q)oA; ((int *)manA)[3] = ((int *)manB)[3] = (int)0x80000001; crEsta = crPuesto = 0; }
#define ES(a, b) (ot[0][0] == (a) && ot[1][0] == (b) && ot[2][0] == A2 && ot[0][1] == CO && ot[1][1] == CO && ot[2][1] == CO && cT[0].cond == C1 && cA[0].cond == C2)
int main(void) { int i, x = 0, y = 0; DWORD o; ULONGLONG t = 1000; strcpy(dir, "Z:\\tmp\\tt\\"); VirtualProtect(DIR_, sizeof DIR_, PAGE_READWRITE, &o); for (i = 0; i < NCOSA; i++) DIR_[i] = (Q)CERO_; DIR_[50] = (Q)fuerte; DIR_[130] = (Q)&tabla_; buscado = 1; edicion = 3; assert((Q)&cT[0].n - (Q)&cT[0] == 0x1a && sizeof(Camb) == 0x20); monta();
#define PASA(n) for (i = 0; i < n; i++) crMira(t += 600)
 PASA(5); assert(!crEsta && ES(T1, A1)); puts("ok sin elegir, ni se mira"); crK = 2; PASA(3); assert(!crEsta && ES(T1, A1)); cargadas = 1; PASA(1); assert(ES(A1, A1)); puts("ok espera a que el juego cargue sus reglas, y pone asesinos en las dos"); crK = 1; PASA(1); assert(ES(T1, T1)); puts("ok templarios"); crK = 0; PASA(1); assert(ES(T1, A1)); puts("ok de vuelta a lo del juego");
 crK = 3; for (i = 0; i < 100; i++) { crMira(t += 50); if (ES(T1, T1)) x++; else { assert(ES(A1, A1)); y++; } } assert(x == 50 && y == 50); crK = 0; PASA(1); assert(ES(T1, A1)); puts("ok de los dos, por turnos, mitad y mitad");
 monta(); ot[2][1] = 0x990000; crK = 2; PASA(3); assert(crEsta == -1 && ot[0][0] == T1 && ot[1][0] == A1); puts("ok si una regla no es la esperada, no se escribe"); monta(); cT[0].n = 3; PASA(3); assert(crEsta == -1 && ot[0][0] == T1); monta(); PASA(1); assert(ES(A1, A1)); ot[0][0] = 0x555555; crK = 1; PASA(1); assert(crEsta == -1 && ot[0][0] == 0x555555); puts("ok si otro la cambia, se deja como esta"); monta(); edicion = 2; crK = 2; PASA(3); assert(ES(T1, A1)); puts("ok solo en la Experimental"); puts("TODO OK"); return 0; }
