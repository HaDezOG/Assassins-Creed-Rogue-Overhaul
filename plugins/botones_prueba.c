/* The quick buttons, without the game: gcc botones_prueba.c -o /tmp/b && /tmp/b */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
typedef unsigned char BYTE; typedef unsigned DWORD; typedef int LONG; typedef unsigned long long ULONGLONG;
static ULONGLONG T = 100000; static int mListo = 1, abierto, tapaT, tapaM, juego = 1, stanceKey = 29, ini; static ULONGLONG boT; static LONG boK[3], boX[3], boMs[3], boManten;
#include <stdlib.h>
#define InterlockedExchange(p, v) ({ int q_ = *(p); *(p) = (v); q_; })
#define wsprintfW(...) 0
#define WritePrivateProfileStringW(...) 0
static char H[999];
#define GetTickCount64() T
#define GetForegroundWindow() 1
#define waitPause(x) 0
#define nota(...) 0
#define GetPrivateProfileIntW(a, k, d, i) (d)
static void pide(const char *q, int n) { sprintf(H + strlen(H), "%c%d ", *q, n); }
enum { PR_BOTON = 3 }; static volatile long proNo[11];
#include "gen/botones_n.h"
#define BO_SOLO
#include "gen/contexto.h"
static LONG cxAhora = CX_LIBRE;
#include "gen/botones.h"
static DWORD v; static int paso(DWORD b, int gat, int ms) { int c = 0; for (; ms > 0; ms -= 10) { T += 10; if (boT) boT = T; v = boPad(&boP[0], b, b | (gat ? 0x10000 : 0), (DWORD)T); c += v != b; } return c; }
#define ES(s, t) do { if (strcmp(H, s)) { printf("MAL %s: '%s' en vez de '%s'\n", t, H, s); return 1; } printf("ok %s\n", t); *H = 0; } while (0)
int main(void) { BYTE k[256] = { 0 }; boLee(); assert(boX[0] == 0x101 && boX[1] == 0x102 && !boMs[0]); puts("ok de fabrica: L1 con la cruceta, nunca la cruceta sola"); boX[0] = 1; boX[1] = 2; boMs[0] = boMs[1] = 300; boT = T; /* and the cross alone, if he wants it that way */
  #define TEC(c, d) do { memset(k, 0, 256); if (d) k[c] = 128; T += 16; boT = T; boTeclas(k); } while (0)
  TEC(35, 1); assert(!k[35]); TEC(35, 1); TEC(35, 1); TEC(35, 0); ES("c0 ", "H una vez por pulsacion"); TEC(36, 1); TEC(36, 0); TEC(37, 1); TEC(37, 0); ES("p0 a0 ", "J y K");
  abierto = 1; TEC(35, 1); assert(k[35]); TEC(35, 0); abierto = 0; ES("", "con el menu abierto no hace nada"); boManten = 1; TEC(35, 1); TEC(35, 1); TEC(35, 0); ES("c1 c2 ", "mantener: al soltar vuelve"); boManten = 0;
  paso(1, 0, 100); assert(v == 0); paso(0, 0, 50); assert(v == 1); paso(0, 0, 1700); assert(v == 0); ES("", "un toque de cruceta llega al juego");
  paso(1, 0, 500); assert(v == 0); paso(0, 0, 1700); assert(v == 0); ES("c0 ", "mantenida: capucha, y el juego no la ve"); paso(2, 0, 500); paso(0, 0, 1700); ES("p0 ", "abajo: panoleta");
  paso(1, 1, 500); assert(v == 1); paso(0, 0, 1700); paso(0x101, 0, 500); assert(v == 0x101); paso(0, 0, 1700); ES("", "con gatillo u otro boton es del juego");
  boT = 0; paso(1, 0, 800); assert(v == 1); paso(0, 0, 1700); ES("", "en escena o timon es del juego"); boT = T; paso(1, 0, 100); boT = 0; paso(1, 0, 600); assert(v == 1); ES("", "si empieza una escena la suelta"); boT = T; paso(1, 0, 600); paso(0, 0, 1700); ES("", "y no salta al acabar la escena");
  boX[1] = 1; paso(1, 0, 500); paso(0, 0, 1700); ES("c0 ", "dos funciones en el mismo boton: solo la primera"); boX[1] = 0; paso(2, 0, 500); assert(v == 2); ES("", "apagado no toca nada"); boMs[0] = 0; boX[0] = 0x100; paso(0x100, 0, 20); assert(v == 0); paso(0, 0, 1700); ES("c0 ", "con un toque, al pulsar"); boX[0] = 0x101; paso(0x100, 0, 100); assert(v == 0); paso(0x101, 0, 30); assert(v == 0); paso(0, 0, 1700); ES("c0 ", "dos botones a la vez"); boMs[0] = 300; stanceKey = 35; TEC(35, 1); assert(k[35]); ES("", "si es la tecla de agacharse, no"); return 0; }
