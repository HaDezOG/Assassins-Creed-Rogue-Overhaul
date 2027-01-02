/* Whose the buttons are: every context, the tap and the hold, and what he did in the wheel on 1 January 2027. gcc contexto_prueba.c && ./a.out */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "gen/contexto.h"
typedef unsigned DWORD; typedef unsigned char BYTE;
#define BO_N 3
static int boK[3], boX[3] = { 0x101, 0x102, 0 }, boMs[3] = { 0, 0, 450 }, boManten, puede = 1, hechos[3], ult;
#define nota(...) ((void)0)
static CxEstado cx; static CxDatos d; static int cxa; static int boPuede(void) { return puede && cxDeja(cxa, CA_ROPA); } static void boDa(int i, int n) { hechos[i]++; ult = n; }
#include "gen/botones_p.h"
static unsigned long long t = 10000; static BoMando m; static DWORD ve(DWORD b) { t += 10; cxa = cxPasa(&cx, &d, b != 0, (b & 15) && !(b & 0x30300), t); return boPad(&m, b, b, (DWORD)t); }
static int van(DWORD b, int ms, DWORD *visto) { int i, n = hechos[0] + hechos[1]; DWORD v = 0; for (i = 0; i < ms / 10; i++) v |= ve(b); if (visto) *visto = v; return hechos[0] + hechos[1] - n; }
static void calla(void) { van(0, 3000, 0); }
int main(void) { DWORD v; int i, k;
 calla(); assert(!van(1, 200, &v) && v == 1); assert(!van(0, 200, 0)); puts("ok 1 un toque arriba en la cruceta: del juego, y sin retraso");
 calla(); assert(!van(1, 3000, &v) && v == 1); puts("ok 2 mantener arriba en la cruceta: del juego"); calla(); for (k = i = 0; i < 8; i++) { k += van(1, 330, &v); assert(v == 1); van(0, 90, 0); } assert(!k); puts("ok 3 lo de las 17:44: ocho pulsaciones largas en la rueda, ninguna capucha");
 calla(); van(0x100, 100, &v); assert(!v); k = van(0x101, 800, &v); assert(k == 1 && hechos[0] && !v); van(0x100, 100, &v); assert(!v); k = van(0, 300, &v); assert(!k && !v); puts("ok 4 L1 y arriba: capucha, una sola vez, y el juego no ve ni L1 ni la cruceta: no recarga");
 calla(); van(0x100, 80, &v); assert(!v); van(0, 60, &v); assert(v == 0x100); van(0, 200, &v); van(0, 50, &v); assert(!v); van(0x100, 600, &v); assert(v == 0x100); van(0, 60, &v); assert(!v); puts("ok 4b L1 sola sigue recargando: un toque entero, o al mantenerla");
 calla(); van(0x100, 50, 0); k = van(0x102, 1200, &v); assert(k == 1 && hechos[1] == 1 && !(v & 2)); van(0, 100, 0); puts("ok 5 L1 y abajo: panoleta, sin repetir al mantener"); van(0x100, 50, 0); k = van(0x102, 100, 0); assert(k == 1); van(0, 50, 0); puts("ok 6 al soltar del todo se puede otra vez");
 calla(); van(0x100, 60, 0); van(0x104, 200, &v); assert(v & 4); van(0x108, 200, &v); assert(v & 8); puts("ok 7 L1 con izquierda o derecha sigue siendo del juego");
 calla(); van(1, 100, 0); van(0, 100, 0); k = van(0x101, 300, 0); assert(!k); calla(); puts("ok 8 recien usada la rueda, no se cambia de ropa");
#define EN(campo, n) calla(); d.campo = 1; van(0x100, 50, 0); k = van(0x101, 900, &v); assert(!k && v & 1); d.campo = 0; k = van(0x101, 900, 0); assert(!k); van(0, 100, 0); van(0x100, 50, 0); k = van(0x101, 300, 0); assert(k == 1); puts("ok " n)
 EN(pausa, "9 con el mapa, la pausa, el inventario o una tienda abiertos, nada; y al cerrar hay que soltar antes"); EN(f1, "10 con el menu F1, igual"); EN(carga, "11 cargando, igual"); EN(fuera, "12 al volver de otra ventana con el boton apretado, tampoco");
#define EN2(campo, n) calla(); d.campo = 1; van(0x100, 50, 0); k = van(0x101, 900, &v); assert(!k && v & 1); van(0, 100, 0); d.campo = 0; puts("ok " n)
 EN2(escena, "13 en una escena, nada"); EN2(mision, "14 cuando la mision manda, nada"); EN2(pelea, "15 peleando, nada"); EN2(timon, "16 al timon, nada");
 boX[0] = 1; boMs[0] = 450; memset(&m, 0, sizeof m); calla(); k = van(1, 300, &v); assert(!k && !v); k = van(0, 100, &v); assert(!k && v == 1); calla(); k = van(1, 900, 0); assert(k == 1); van(0, 100, 0); k = van(1, 900, &v); assert(!k && v == 1); puts("ok 17 si se elige la cruceta sola: un toque es del juego, hace falta 0,45 s, y nunca mientras se usa la rueda");
 assert(cxBoton(0) == 0 && cxBoton(1) == 3 && cxBoton(0x1000) == 3 && cxBoton(0x101) == 2 && cxBoton(0x10001) == 3 && cxBoton(0x2100) == 3 && cxBoton(0x40) == 3 && cxBoton(0x20) == 2); puts("ok 18 libre, compartido o en conflicto");
 for (i = 0; i < CX_N; i++) assert(CX_Q[i] && (i == CX_FUERA || cxDeja(i, CA_MENU))); assert(!cxDeja(CX_PELEA, CA_ROPA) && cxDeja(CX_RUEDA, CA_AGA) && !cxDeja(CX_PAUSA, CA_SILBA)); puts("ok 19 la tabla de permisos"); puts("TODO OK"); return 0; }
