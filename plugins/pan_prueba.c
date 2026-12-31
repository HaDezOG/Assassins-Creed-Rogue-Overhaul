/* gcc -w pan_prueba.c && ./a.out   The key of the neckerchief in each way of the menu. Logic only, without the game */
#include <assert.h>
#include <stdio.h>
typedef unsigned long long Q, ULONGLONG; enum { T_PSIN, T_CTIM, MO_CAP = 0, MO_PAN = 0 }; static int quiero[2] = { 1, 0 }, panModo, panMano, capucha = 1, mano, hay, arriba_, barco; static Q objeto; static Q ba(Q x) { return barco; }
#define D(n) ((Q)ba)
static int moCuales(ULONGLONG t, int m) { return hay; } static int puesta(Q h) { return arriba_; }
#include "gen/pan.h"
int main(void) { ULONGLONG t = 1000; int m;
  panModo = 2; panMano = 0; assert(panDebe(1, t, 0)); panMano = 2; assert(!panDebe(1, t, 0)); assert(!panDebe(1, t + 60000, 0)); hay = 1; assert(!panDebe(1, t, 0)); hay = 0; panMano = 1; assert(panDebe(1, t, 0)); puts("ok siempre: la tecla la quita, se queda quitada y la vuelve a poner");
  panModo = 4; panMano = 1; assert(panDebe(1, t, 0)); panMano = 2; assert(!panDebe(1, t, 0)); puts("ok a mano");
  panModo = 1; panMano = 1; assert(panDebe(1, t, 0)); panMano = 2; hay = 0; assert(!panDebe(1, t, 0)); hay = 1; arriba_ = 1; assert(panDebe(1, t, 0) && !panMano); puts("ok automatica: quitada a mano, vuelve con un motivo nuevo");
  for (m = 1; m < 5; m++) if (m != 3) { panModo = m; panMano = 2; assert(panDebe(1, t, 1)); } panModo = 3; assert(!panDebe(1, t, 1)); puts("ok en humo sube siempre, salvo en nunca"); return 0; }
