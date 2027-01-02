/* ---- How the game runs, and what the mod costs ---- MIT License.
   Every picture is timed. When one takes far longer than the ones around it, the seconds before and after are kept, with where he was, what he was doing, what each part of the mod had spent, what was being read from the disk and
   which thread of which file was busy. Nothing of this is guessed: a line says what was going on, not whose fault it was. The part up to RM_SOLO knows nothing of the game and is tried on its own (rendi_prueba.c).
   In the game's own threads it only reads a clock and adds; everything that takes longer (threads, memory, disk, files) is done by one of its own, four times a second. [Performance] Record=0 turns it all off */
enum { RM_MIRA, RM_EM /* the parts of etapas.h, in their order */, RM_MENU = RM_EM + EM_N, RM_MANDO, RM_TECLAS, RM_HUD, RM_DIARIO, RM_N };
#define RM_RES 20 /* steps of the histogram in each millisecond: 0.05 ms */
#define RM_BINS (RM_RES * 120)
typedef struct { unsigned h[RM_BINS + 1]; unsigned n, m25, m33, m50, m100; double ms; } RmH;
static void rmMete(RmH *x, float ms) { int i = (int)(ms * RM_RES); x->h[i < 0 ? 0 : i > RM_BINS ? RM_BINS : i]++; x->n++; x->ms += ms; x->m25 += ms > 25; x->m33 += ms > 33.3f; x->m50 += ms > 50; x->m100 += ms > 100; }
/* p: 0.99 gives the time that 99 of each 100 pictures are under */
static float rmPor(const RmH *x, double p) { unsigned i, van = 0, q; if (!x->n) return 0; q = (unsigned)(x->n * p); if (q >= x->n) q = x->n - 1; for (i = 0; i <= RM_BINS; i++) { van += x->h[i]; if (van > q) return (i + .5f) / RM_RES; } return RM_BINS / (float)RM_RES; }
/* the mean of the slowest part, in pictures a second: what is usually called "1% low" and "0.1% low" */
static float rmBajo(const RmH *x, double parte) { unsigned q = (unsigned)(x->n * parte + .5), van = 0, k; double s = 0; int i; if (!x->n) return 0; if (!q) q = 1; for (i = RM_BINS; i >= 0 && van < q; i--) if (x->h[i]) { k = x->h[i] < q - van ? x->h[i] : q - van; s += k * ((i + .5) / RM_RES); van += k; } return s > 0 ? (float)(1000 * van / s) : 0; }
/* a picture that stands out: over 30 ms and more than twice and a half the usual one of the last seconds. The usual one follows slowly, and the long ones don't count in it */
typedef struct { float usual; int n; } RmU;
static int rmTiron(RmU *u, float ms) { int r = u->n > 60 && ms > 30 && ms > u->usual * 2.5f; if (!u->n) u->usual = ms; else if (!r) u->usual += (ms - u->usual) * (u->n < 60 ? .1f : .01f); if (u->n < 1000000) u->n++; return r; }
typedef struct { float ms, mod, peor; unsigned char cual, que; } RmC; /* a picture: how long, how much was the mod's, the dearest part and how much, and what was going on */
enum { RQ_AJENO = 1 /* the other mod was going over the memory */, RQ_ESCENA = 2, RQ_PELEA = 4, RQ_FUERA = 8 /* paused, loading or not in front: not counted */, RQ_LIMITE = 16 };
#define RM_ANILLO 2048
/* the short story of a hitch: the pictures around it, the equal ones together: 10 10 10 -> 10x3 */
static int rmCuenta(const RmC *a, unsigned de, unsigned hasta, char *z, int l) { int o = 0, v = -1, k = 0; unsigned i; for (i = de; i != hasta + 1; i++) { int m = i == hasta ? -2 : (int)(a[i % RM_ANILLO].ms + .5f); if (m == v) { k++; continue; } if (v >= 0 && o < l - 24) o += k > 1 ? snprintf(z + o, l - o, " %dx%d", v, k) : snprintf(z + o, l - o, " %d", v); v = m; k = 1; if (i == hasta) break; } return o; }
#ifndef RM_SOLO
/* not in this edition yet: nothing is timed and nothing is written */
#define RM_DE(v) int v = 0
#define RM_A(k, v) ((void)v)
static volatile LONG rmSi; static void rmCuadro(void *c, unsigned s) { (void)c; (void)s; }
#endif
