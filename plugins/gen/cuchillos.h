/* ---- How many throwing knives he can carry ---- MIT License.
   The game does have them: a tool of its own (weapon 16, number 8 of what he carries), with its counter and its limit, as the darts or the bombs. It was said before that it didn't, and that was wrong: the player had one on his HUD, with a 1 (1 January 2027, 15:16).
   The limit of each tool is in a table the game loads (for each tool, a number for each size of the pouch), and everything asks that table: picking up, looting, the counter. So only the number of the knives is changed, in memory, and put back when it is
   turned off. Nothing is given: each knife is picked up as always. The save keeps a plain count, and the game itself lowers it to its limit if this isn't there. The first half is tried on its own (cuchillos_prueba.c) */
#define CU_ID 8
#define CU_MAX 5
#define CU_N 16 /* sizes of the pouch, at most */
/* quiere: 0 as the game, or 2 to 5. Never less than what the game gives */
static int cuTope(int juego, int quiere) { return quiere < 2 || quiere > CU_MAX || juego < 1 || juego >= quiere ? juego : quiere; }
#ifndef CU_SOLO
static volatile LONG cuV; static struct { Q sitio; int era; } cuA[CU_N]; static int cuNA;
static int cuLee4(Q a, int *v) { SIZE_T r = 0; return ReadProcessMemory(GetCurrentProcess(), (void *)a, v, 4, &r) && r == 4; }
/* the sheet of a tool in the table, or 0. Everything is read with care: it is the game's, and it changes of place with each loading */
static Q cuFicha(int id, int *niveles) { Q g = 0, l = 0, x, r = 0; int i, n = 0, k; if (!VALE(144) || !leeq(D(144), &g) || g < 0x10000 || !leeq(g + 0x98, &l) || l < 0x10000 || !cuLee4(g + 0xa0, &n)) return 0; n = n >> 16 & 0xffff; if (n < 1 || n > 200) return 0; for (i = 0; i < n && !r; i++) if (leeq(l + i * 8, &x) && x > 0x10000 && cuLee4(x + 0x10, &k) && k == id) r = x; if (!r || !cuLee4(r + 0x30, &k)) return 0; *niveles = k >> 16 & 0xffff; return r; }
static void cuSigue(Q e, ULONGLONG t) { static ULONGLONG tl; static LONG era = -1; static int an = -1, at = -1, van; int i, k, n = 0, m = 0, q = (int)cuV, niv = 0, van_ = 0; Q f, l = 0, x, ee; if (t - tl < 1000) return; tl = t;
  if (!(f = cuFicha(CU_ID, &niv)) || niv < 1 || niv > CU_N || !leeq(f + 0x28, &l) || l < 0x10000) { static int d; if (q && !d++) nota("Knives: their place in the table isn't there, nothing changed"); return; }
  for (i = 0; i < niv; i++) { int v; if (!leeq(l + i * 8, &x) || x < 0x10000 || !cuLee4(x + 0x10, &k) || !cuLee4(x + 0x14, &v) || v < 0 || v > 999) continue; for (k = 0; k < cuNA && cuA[k].sitio != x + 0x14; k++); if (k == cuNA) { if (cuNA == CU_N) { cuNA = 0; k = 0; } cuA[k].sitio = x + 0x14; cuA[k].era = v; cuNA++; if (van++ < 20) nota("Knives: pouch %d, the game lets him carry %d", i, v); }
    k = cuTope(cuA[k].era, q); if (k != v) { InterlockedExchange((volatile LONG *)(x + 0x14), k); van_++; } }
  if (q != era || van_) { era = q; if (van++ < 40) nota("Knives: up to %s%d (%d numbers changed)", q ? "" : "what the game says, ", q, van_); } ee = e; if (F_CUENTA(&ee, CU_ID, &n) != 3) { ee = e; F_TOPE(&ee, CU_ID, &m); if (n != an || m != at) { an = n; at = m; if (van++ < 200) nota("Knives: %d of %d", n, m); } } }
#endif
