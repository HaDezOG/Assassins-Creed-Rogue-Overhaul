/* Who gets each press while the menu of the mod opens, is open and closes. SIMULATED, without the game: gcc entrada_prueba.c -o /tmp/e && /tmp/e */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned char BYTE; typedef unsigned short WORD; typedef unsigned DWORD; typedef int LONG;
#define InterlockedIncrement(p) (++*(p))
#define InterlockedDecrement(p) (--*(p))
#include "gen/entrada.h"
enum { ARR = 1, ABA = 2, IZQ = 4, DER = 8, ST = 0x10, BK = 0x20, L1 = 0x100, R1 = 0x200, A = 0x1000, B = 0x2000, X = 0x4000, Y = 0x8000, RT = 0x20000 };
static EnMando m; static DWORD T = 1000; static int menu, pl; static unsigned abre = ST | BK, vio, sale;
/* ms milliseconds with that pressed, a reading each 10. vio: everything the game saw in them */
static unsigned pon(unsigned b, int palos, int ms) { vio = 0; for (; ms > 0; ms -= 10) { T += 10; vio |= sale = enPasa(&m, b, b, palos, menu, abre, T, (DWORD)enVent, &pl); } return vio; }
static int tecla_; static int baja(int v) { return v == tecla_; }
#define OK(c, t) do { if (!(c)) { printf("MAL %s (vio %x, sale %x)\n", t, vio, sale); return 1; } printf("ok %s\n", t); } while (0)
int main(void) { int i, k, n; unsigned todo;
  assert(!pon(0, 0, 50)); pon(ST, 0, 60); OK(!vio, "Start solo: espera"); pon(0, 0, 200); OK(vio == ST && !sale, "y al soltarlo el juego recibe un toque entero, y uno"); pon(BK, 0, 60); k = vio; pon(0, 0, 200); OK(!k && vio == BK, "Back solo, igual");
  pon(ST, 0, 400); OK(vio == ST, "Start mantenido: le llega a los 120 ms"); pon(0, 0, 200); OK(!vio, "y al soltarlo no se repite");
  for (i = 0; i < 2; i++) { int a = i ? BK : ST; pon(a, 0, 40); k = vio; pon(ST | BK, 0, 30); k |= vio; menu = 1; pon(ST | BK, 0, 100); k |= vio; pon(0, 0, 100); k |= vio; OK(!k && !m.largo, i ? "Back y luego Start: el juego no ve ninguno" : "Start y luego Back: el juego no ve ninguno"); menu = 0; pon(0, 0, 200); OK(!vio, "ni al cerrar"); }
  pon(ST, 0, 200); assert(vio == ST && m.largo); pon(ST | BK, 0, 100); OK(vio == ST && m.largo, "tarde: la pausa ya es del juego, el segundo no es de nadie y nuestro menu no se abre"); pon(BK, 0, 100); OK(!vio, "aunque suelte antes el primero"); pon(0, 0, 200); OK(!vio && !m.largo, "y todo queda libre");
  menu = 1; todo = 0; { static const unsigned Q[] = { ARR, ABA, IZQ, DER, L1, R1, A, B, X, Y, RT, ST, BK, ARR | L1, ABA | L1 }; for (i = 0; i < 15; i++) { pon(Q[i], i & 3, 60); todo |= vio; assert(pl == 3); pon(0, 0, 30); todo |= vio; } } OK(!todo, "con el menu abierto al juego no le llega nada: cruceta, L1, R1, cruz, circulo, gatillo ni palancas");
  pon(B, 0, 50); menu = 0; pon(B, 0, 300); OK(!vio, "cerrado con circulo: no lo ve mientras siga apretado"); pon(B | A, 0, 50); OK(vio == A, "pero los demas botones responden ya"); pon(0, 0, 30); pon(B, 0, 30); OK(vio == B, "y el circulo, en cuanto se suelta una vez");
  pon(0, 0, 30); menu = 1; pon(B, 1, 50); menu = 0; pon(0, 1, 50); OK(pl == 1, "la palanca con la que se movia por el menu espera a volver al centro"); pon(0, 0, 20); pon(0, 1, 20); OK(!pl, "y despues anda"); menu = 1; pon(B, 0, 50); menu = 0; pon(B, 1, 50); OK(!pl, "si no la estaba usando, anda desde el primer momento");
  pon(0, 0, 50); menu = 1; pon(ST | BK, 0, 50); menu = 0; pon(ST | BK, 0, 50); k = vio; pon(ST, 0, 500); k |= vio; pon(0, 0, 200); OK(!(k | vio), "cerrado con la combinacion y Start aun apretado: no sale la pausa"); pon(ST, 0, 60); pon(0, 0, 100); OK(vio == ST, "el siguiente Start ya es suyo");
  menu = 1; pon(ARR, 0, 50); menu = 0; pon(ARR, 0, 300); OK(!vio, "cruceta apretada al cerrar: no cambia de herramienta"); pon(0, 0, 50); pon(ARR, 0, 20); OK(vio == ARR, "y luego es del juego");
  memset(&m, 0, sizeof m); pon(0, 0, 20); OK(!vio && !pl, "desconectado con el menu abierto y vuelto a conectar: limpio"); abre = 0x40; pon(0x40, 0, 50); OK(!vio, "menu en un boton solo: el juego no lo ve nunca"); abre = 0xC0; pon(0x40, 0, 50); OK(vio == 0x40, "otra pareja: los botones de jugar no se retrasan"); abre = ST | BK;
  /* fifty times, with pairs a different time apart, navigating and leaving in every way */
  srand(7); for (n = i = 0; i < 50; i++) { int d = rand() % 11 * 10, a = rand() & 1 ? ST : BK; todo = 0; pon(0, 0, 40 + rand() % 100); todo |= vio; if (d) pon(a, 0, d); todo |= vio; pon(ST | BK, 0, 20); todo |= vio; menu = 1; pon(ST | BK, 0, 60); todo |= vio; pon(0, 0, 40); todo |= vio; for (k = rand() % 12; k > 0; k--) { pon(1u << rand() % 4, 0, 40); todo |= vio; pon(0, 0, 30); todo |= vio; } k = rand() % 3; { unsigned c = k == 0 ? B : k == 1 ? ST | BK : 0; if (c) { pon(c, 0, 40); todo |= vio; } menu = 0; if (c) { pon(c, 0, 20 + rand() % 200); todo |= vio; if (k == 1) { pon(ST, 0, 150); todo |= vio; } } } pon(0, 0, 200); todo |= vio; assert(!todo && !m.tapa && !m.largo); pon(A, 0, 30); assert(vio == A); pon(0, 0, 30); pon(ST, 0, 50); pon(0, 0, 200); assert(vio == ST); n++; } printf("ok %d veces abrir, moverse y cerrar: nada se cuela, nada se pierde\n", n);
  for (n = 0, i = 0; i < 5; i++) { n = 0; for (k = 0; k < 20; k++) { int b = (int[]){ A, B, X, Y, L1 }[i]; static unsigned u; T += 10; u = 0; for (int q = 0; q < 8; q++) { T += 10; unsigned s = enPasa(&m, q < 4 ? b : 0, q < 4 ? b : 0, 0, 0, abre, T, 120, &pl); n += (s & ~u) != 0; u = s; } } assert(n == 20); } puts("ok veinte pulsaciones de cada boton: veinte para el juego");
  OK(!enMuerto(T), "sin menu dibujado todavia no hay nada que vigilar"); enLatido = T; OK(!enMuerto(T + 1900) && enMuerto(T + 2100), "si nadie lo dibuja en dos segundos, los controles vuelven al juego");
  enPon(&enK[1], 27, T); enPon(&enK[1], 27, T); tecla_ = 27; enSuelta(enK, 256, T + 500, baja); OK(enKn == 1 && enK[1].v, "Esc apretado al cerrar: sigue siendo nuestro"); tecla_ = 0; enSuelta(enK, 256, T + 540, baja); assert(enK[1].v); enSuelta(enK, 256, T + 600, baja); OK(!enK[1].v && !enKn, "soltado, y un momento mas: del juego"); puts("TODO OK"); return 0; }
