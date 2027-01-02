/* How many knives: only between 2 and 5, and never fewer than the game says */
#define CU_SOLO
#include "gen/cuchillos.h"
#include <assert.h>
#include <stdio.h>
/* the count as the game keeps it, in its own terms: it adds up to the limit, and each throw takes one (0x1412c0870 and 0x1412bb7d0) */
static int lleva, tope; static int coge(void) { if (lleva + 1 > tope) return 0; lleva++; return 1; } static int lanza(void) { if (!lleva) return 0; lleva--; return 1; } static void pon(int n) { lleva = n > tope ? tope : n; }
int main(void) { int i; assert(cuTope(1, 0) == 1 && cuTope(1, 1) == 1 && cuTope(1, 5) == 5 && cuTope(1, 2) == 2 && cuTope(8, 5) == 8 && cuTope(0, 5) == 0 && cuTope(1, 9) == 1 && cuTope(1, -3) == 1); puts("ok el limite: de 2 a 5, nunca menos que el juego, y donde el juego no da ninguno, ninguno");
 tope = cuTope(1, 5); for (i = 1; i <= 5; i++) assert(coge() && lleva == i); assert(!coge() && lleva == 5); puts("ok cinco, y el sexto no cabe"); for (i = 4; i >= 0; i--) assert(lanza() && lleva == i); assert(!lanza()); puts("ok cada lanzamiento gasta uno"); for (i = 0; i < 4; i++) coge(); tope = cuTope(1, 0); pon(lleva); assert(lleva == 1); puts("ok al quitar la ampliacion, el juego lo deja en su limite"); puts("TODO OK"); return 0; }
