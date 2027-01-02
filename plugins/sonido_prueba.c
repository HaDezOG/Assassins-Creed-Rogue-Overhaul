/* Which output is chosen and when the game is asked to try again. Nothing of Windows here */
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <assert.h>
#define SOLO_PURO
#include "gen/sonido.h"
#include "gen/carga.h"
int main(void) { AuSal l[4] = { { L"{0.0.0.00000000}.{834797dc}", L"Altavoces (DualSense Wireless Controller)" }, { L"{0.0.0.00000000}.{aaaa}", L"FxSound Speakers (FxSound Audio Enhancer)" }, { L"{0.0.0.00000000}.{bbbb}", L"LG ULTRAWIDE (NVIDIA High Definition Audio)" } }, m; unsigned long long t, ult = 0; int n = 0, i;
  assert(auDeMando(l[0].nombre) && auDeMando(L"Auriculares (MAGIC-NS2)") && auDeMando(L"Speakers (3- DUALSENSE)") && !auDeMando(l[1].nombre) && !auDeMando(l[2].nombre) && !auDeMando(L"")); puts("ok se sabe cual es de un mando");
  assert(auCual(l, 3, L"", L"", 1) == 0); puts("ok sin altavoces de antes, el de Windows, aunque sea el mando"); assert(auCual(l, 3, L"", l[2].id, 1) == 2); puts("ok al enchufar el mando se siguen usando los de antes"); assert(auCual(l, 3, L"", l[2].id, 0) == 0); puts("ok y si se quita la opcion, lo que diga Windows");
  m = l[0]; l[0] = l[1]; l[1] = m; assert(auCual(l, 3, L"", l[2].id, 1) == 0); puts("ok si Windows pasa a otros altavoces, a esos"); assert(auCual(l, 3, l[1].id, l[2].id, 1) == 1); puts("ok lo que elige el manda, tambien el mando"); assert(auCual(l, 3, L"{nada}", l[2].id, 1) == 0); assert(auCual(l, 1, L"", l[2].id, 1) == 0); puts("ok si el elegido no esta, el de Windows");
  { VcEst v = { 0 }; int li = 0, mal = 0; for (t = 0; t < 4000; t += 500) assert(!vcMira(&v, 1, t, 5000 + t)); assert(!vcMira(&v, 0, 0, 9500) && !v.desde); puts("ok una carga normal no se apunta"); for (t = 0; t < 300000; t += 500) { int k = vcMira(&v, 1, t < 15000 ? t * 1000 : 15000000, 10000 + t); li += k == 1; if (k == 2) { mal++; assert(t >= 40000); } } assert(li == 12 && mal == 1); puts("ok una que no acaba: se avisa una vez y el registro no crece sin fin");
    memset(&v, 0, sizeof v); for (mal = 0, t = 0; t < 90000; t += 500) mal += vcMira(&v, 1, t * 2000, 10000 + t) == 2; assert(!mal); puts("ok una carga larga que sigue leyendo del disco no es un bloqueo"); }
  puts("TODO OK"); return 0; }
