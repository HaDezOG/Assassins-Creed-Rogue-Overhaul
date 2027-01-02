/* ---- What each one brought by the menu is inside ---- MIT License.
   The game makes its people from marks. It's given one or two, and its own rules add the rest until there are some 170: how he thinks, what he carries, how he moves, his voice. Each mark belongs to a family
   and only the first one of a family counts. Until R36 everybody here was given the same one, the British line soldier's: whoever he looked like, he was that soldier inside.
   Now each one gets the mark the game itself uses for him. Nothing of the game is changed: these are its rules, asked for by their number */
typedef struct { unsigned perfil, voz; B amigo /* the game has him as a friend */, clase, arma; short grupo; } Como;
enum { CL_SUYA, CL_SOLDADO, CL_AGIL, CL_TIRADOR, CL_BRUTO, CL_CAPITAN, CL_ELITE, CL_ACECHA, CL_JEFE, CL_N };
static const unsigned CLASE[CL_N] = { 0, 0x6318359c, 0xdc93f23f, 0x55eee163, 0x0b564e64, 0x9e5d63cb, 0xf510ee12, 0xcb3acdc5, 0xd6c1c3f8 };
enum { AR_SUYA, AR_ESPADA, AR_DAGA, AR_HACHAP, AR_HACHA, AR_MOSQ, AR_N };
/* what he carries, the one he'd rather use, and the second. With a musket, a gunner's mind too: the others don't know what to do with it */
static const unsigned ARMA_M[AR_N][4] = { { 0 }, { 0x972c7fde, 0x4aee3e0d, 0x177466c6 }, { 0x1f12c305, 0x3b42a34d, 0x177466c6 }, { 0xe145c10a, 0x34363301 }, { 0x7f9110b8, 0x34363301 }, { 0x781b045d, 0xcaeda856, 0x48fdb229, 0x9a3bee03 } };
/* to read back what came out of it, and say so */
static const struct { unsigned m; const char *q; } MENTE[] = { { 0xdda2c21f, "soldier" }, { 0xc91edb66, "agile" }, { 0x9a3bee03, "gunner" }, { 0x7e5ec456, "brute" }, { 0x68c826e1, "captain" }, { 0xed9d6789, "elite" }, { 0x28140e34, "stalker" }, { 0x61df5605, "boss" }, { 0x0ea12df9, "special agile" }, { 0xb9e132c9, "special brute" }, { 0x8a130877, "assassin" } },
  LLEVA[] = { { 0x972c7fde, "sword and pistol" }, { 0x1f12c305, "dagger and pistol" }, { 0xe145c10a, "axe and pistol" }, { 0x7f9110b8, "axe" }, { 0x781b045d, "musket" }, { 0x2c3b91a1, "his own axe and two pistols" }, { 0x70e580f4, "dagger" } };
#define M_TIRA 2 /* the gunner, in MENTE */
/* The mark for a number, asked to the game itself: it is what it does when it reads one out of its rules. In dev.015 the table was walked by hand, supposing it was all in one piece. It isn't, nothing was found, and everybody went on being the soldier */
static Q marcaQ(unsigned m) { Q q = 0; unsigned v = 0; SIZE_T r = 0; if (!m || !VALE(145)) return 0; ((void (*)(Q *, unsigned))D(145))(&q, m); return q > 0x10000 && ReadProcessMemory(GetCurrentProcess(), (void *)q, &v, 4, &r) && r == 4 && v == m ? q : 0; }
static int mira12(Q a, unsigned *v) { SIZE_T r = 0; return ReadProcessMemory(GetCurrentProcess(), (void *)a, v, 12, &r) && r == 12; }
static volatile LONG sinClase; /* the menu says it */
/* The list he is born with. The first of each family wins: what the player asked for goes before what is his own */
static int susMarcas(const Como *c, int bando, Q soldado, Q entera, Q *l, int max) { unsigned p = c->clase && c->clase < CL_N ? CLASE[c->clase] : c->perfil; int n = 0, k; Q q;
#define PON(m) do { if (n < max - 2 && (q = marcaQ(m))) l[n++] = q; } while (0)
  if (p) { if (c->arma && c->arma < AR_N) for (k = 0; k < 4; k++) PON(ARMA_M[c->arma][k]); if (c->amigo && !c->clase && bando == 2) { PON(0xe918624f); PON(0xb9d2e80b); } PON(c->voz); q = marcaQ(p); } else q = 0;
#undef PON
  if (!q) { n = 0; if (p) { InterlockedExchange(&sinClase, 1); nota("  KO: the game has no mark %08x, he is the plain soldier", p); } } l[n++] = q ? q : soldado; l[n++] = entera; return n; }
/* what the rules of the game made of it */
static void leeMarcas(Q lista, int n, int *mente, int *lleva) { int i, k; *mente = *lleva = -1; if (!lista) return; for (i = 0; i < n && i < 400; i++) { Q a; unsigned v[3]; if (!leeq(lista + 8 * (Q)i, &a) || !a || !mira12(a, v)) continue; for (k = 0; k < (int)(sizeof MENTE / sizeof *MENTE); k++) if (MENTE[k].m == v[0]) *mente = k; for (k = 0; k < (int)(sizeof LLEVA / sizeof *LLEVA); k++) if (LLEVA[k].m == v[0]) *lleva = k; } }
