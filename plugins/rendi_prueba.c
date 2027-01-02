/* The sums of rendi.h, on their own */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#define RM_SOLO
enum { EM_N = 15 };
#include "gen/rendi.h"
int main(void) { static RmH h; static RmC a[RM_ANILLO]; RmU u = { 0 }; char z[400]; int i, n = 0; for (i = 0; i < 9900; i++) rmMete(&h, 10); for (i = 0; i < 90; i++) rmMete(&h, 20); for (i = 0; i < 9; i++) rmMete(&h, 40); rmMete(&h, 200);
  assert(h.n == 10000 && h.m25 == 10 && h.m33 == 10 && h.m50 == 1 && h.m100 == 1 && fabs(rmPor(&h, .5) - 10) < .06 && fabs(rmPor(&h, .95) - 10) < .06 && fabs(rmPor(&h, .995) - 20) < .06 && fabs(rmPor(&h, .9995) - 40) < .06); { float b = rmBajo(&h, .01), q = rmBajo(&h, .001); double e = (90 * 20 + 9 * 40 + 120) / 100., f = (9 * 40 + 120) / 10.; assert(fabs(b - 1000 / e) < .3 && fabs(q - 1000 / f) < .3); } puts("ok medias, percentiles y el 1% y 0,1% mas lentos");
  { static RmH v; assert(rmPor(&v, .99) == 0 && rmBajo(&v, .01) == 0); rmMete(&v, 5); assert(rmPor(&v, .999) > 4.9 && rmBajo(&v, .001) > 190); } puts("ok sin datos o con uno solo no se inventa nada");
  for (i = 0; i < 5000; i++) { float ms = i % 700 == 699 ? 60 : 10 + (i & 1); n += rmTiron(&u, ms); } assert(n == 7 && u.usual < 11.2f); for (i = 0; i < 3000; i++) n += rmTiron(&u, 28); assert(n == 7); for (i = 0; i < 100; i++) n += rmTiron(&u, 45); assert(n == 7); puts("ok un tiron es lo que se sale de lo de alrededor, no ir lento");
  for (i = 0; i < 10; i++) a[i].ms = i == 5 ? 62 : 10; rmCuenta(a, 0, 10, z, sizeof z); assert(!strcmp(z, " 10x5 62 10x4")); for (i = 0; i < RM_ANILLO; i++) a[i].ms = (float)(i % 90); assert(rmCuenta(a, 0, 2000, z, sizeof z) < 400); for (i = 0; i < 10; i++) a[(RM_ANILLO - 5 + i) % RM_ANILLO].ms = i == 5 ? 62 : 10; rmCuenta(a, RM_ANILLO - 5, RM_ANILLO + 5, z, sizeof z); assert(!strcmp(z, " 10x5 62 10x4")); puts("ok el relato de un tiron, tambien al dar la vuelta"); puts("TODO OK"); return 0; }
