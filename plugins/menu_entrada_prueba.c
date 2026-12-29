/* What each press does in the menu. SIMULATED: the same code, without the game */
#define main main_
#include "gen/trucos.c"
#undef main
#include <assert.h>
static int pos(int c, int s) { cat = c; return sel[c] = s; }
int main(void) { int c, i, n = 0, v, antes, k; DWORD rep; wchar_t t[MAX_PATH]; InitializeCriticalSection(&cs); GetTempPathW(MAX_PATH, t); wsprintfW(ini, L"%lsro-menu.ini", t); DeleteFileW(ini); edicion = 3; abierto = 1; mListo = 0;
  /* a diagonal only moves, and does not touch either option */
  for (c = 0; c < NC; c++) for (i = 0; i < CATS[c].k; i++) { Op *o = CATS[c].o + i; int q[NT], a; if (!opVe(o)) continue; for (a = 0; a < 4; a++) { static const int D[4] = { A_ABA | A_DER, A_ABA | A_IZQ, A_ARR | A_DER, A_ARR | A_IZQ }; int w[64], j; pos(c, i); for (j = 0; j < CATS[c].k; j++) w[j] = CATS[c].o[j].val; for (j = 0; j < NT; j++) q[j] = quiero[j]; accion(D[a]); assert(abierto && cat == c); for (j = 0; j < CATS[c].k; j++) assert(CATS[c].o[j].val == w[j]); for (j = 0; j < NT; j++) assert(quiero[j] == q[j]); n++; } } printf("ok %d diagonals: they move and change nothing\n", n);
  assert(ejes(20000, 25000) == A_ARR && ejes(-30000, 19000) == A_IZQ && ejes(9000, -20000) == A_ABA && !ejes(12000, 12000)); puts("ok the stick only counts for one side");
  /* every setting goes round and comes back to where it was, both ways */
  for (n = c = 0; c < NC; c++) for (i = 0; i < CATS[c].k; i++) { Op *o = CATS[c].o + i; if (!opVe(o) || o->tipo != CONF || o == AJUSTES || o == OPIDIOMA) continue; pos(c, i); v = o->val; for (k = 0; k < o->nl; k++) { antes = o->val; accion(A_DER); assert(o->val == (antes + 1) % o->nl); } assert(o->val == v); for (k = 0; k < o->nl; k++) accion(A_IZQ); assert(o->val == v); n++; } printf("ok %d settings: one press, one step, and back\n", n);
  /* a switch: right is on, left is off, and the button changes it once */
  for (n = c = 0; c < NC; c++) for (i = 0; i < CATS[c].k; i++) { Op *o = CATS[c].o + i; if (!opVe(o) || o->tipo != SINO || !(o->marca & SINJUEGO)) continue; pos(c, i); accion(A_DER); assert(quiero[o->t]); accion(A_DER); assert(quiero[o->t]); accion(A_IZQ); assert(!quiero[o->t]); accion(A_SI); assert(quiero[o->t]); accion(A_SI); assert(!quiero[o->t]); n++; } printf("ok %d switches\n", n);
  /* what needs the game is not shown as done without it */
  for (n = c = 0; c < NC; c++) for (i = 0; i < CATS[c].k; i++) { Op *o = CATS[c].o + i; if (!opVe(o) || (o->marca & SINJUEGO) || o->tipo != SINO) continue; pos(c, i); quiero[o->t] = 0; avi[0] = 0; accion(A_SI); assert(!quiero[o->t] && avi[0]); n++; } arrNivel = 1; avi[0] = 0; mi = 0; for (c = 0; c < NC && !avi[0]; c++) for (i = 0; i < CATS[c].k && !avi[0]; i++) if (CATS[c].o[i].tipo == SINO && !(CATS[c].o[i].marca & SINJUEGO)) { pos(c, i); accion(A_SI); } assert(!wcsncmp(avi, L"Careful start", 13)); arrNivel = 0; printf("ok %d options say why they can't yet, also after a careful start\n", n);
  /* held: the button acts once; to a side, a short list steps every 210 ms */
  { Op *o = &CAPA[0]; for (c = 0; c < NC && CATS[c].o != CAPA; c++); assert(c < NC); pos(c, 0); v = o->val; k = 0; rep = 0; i = 0; for (n = 0; n < 100; n++) { repite(A_SI, &k, &rep); Sleep(10); } assert(o->val == (v + 1) % o->nl); puts("ok held for a second, the button acts once"); repite(0, &k, &rep); v = o->val; antes = v; { ULONGLONG t0 = GetTickCount64(); int pasos = 0; while (GetTickCount64() - t0 < 1000) { repite(A_DER, &k, &rep); if (o->val != antes) { pasos++; antes = o->val; } Sleep(4); } printf("  held to a side for a second: %d steps\n", pasos); assert(pasos >= 3 && pasos <= 4); } }
  /* a tap between two pictures */
  toque_['S'] = 1; assert(tecM('S') == 1 && tecM('S') == 0); puts("ok a short tap counts, and once"); DeleteFileW(ini); puts("TODO OK"); return 0; }
