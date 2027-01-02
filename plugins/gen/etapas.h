/* ---- One stage at a time ---- MIT License.
   On 1 January 2027, 16:46:14, the game closed one thousandth of a second after everything of this mod started at once in a loaded game: one question asked to the wrong thing had written two bytes over an address of the game.
   So now: what the game itself says about where it is (starting, title, loading, playing) decides what may be touched, and each part of the mod starts alone, only if what it needs is there, and the next one waits until the game
   has drawn whole pictures with it. The one being started is written down first: if the game closes there, that part, and only that one, stays off the next time.
   The first half doesn't call the game or know anything of this one, and is tried on its own (etapas_prueba.c) */
enum { ET_BOOT, ET_INTRO, ET_MENU, ET_CARGA, ET_MUNDO, ET_LISTO, ET_JUEGO, ET_CINE, ET_DESCARGA, ET_FIN, ET_N };
static const char *const ET_Q[ET_N] = { "BOOT", "INTRO", "MAIN_MENU", "LOADING_SAVE", "WORLD_INITIALIZING", "PLAYER_READY", "GAMEPLAY", "CINEMATIC", "UNLOADING", "SHUTDOWN" };
/* idx: what the game is showing instead of its world: -1 nothing, 0 its pause or its map, 1 the title, 3 a loading, others when it starts again from somewhere or changes of place */
typedef struct { int dibuja, sabe, idx, listo, quien, abierta, todo, escena, fin; } EtDatos;
#define etSujeta(d) ((d)->sabe && ((d)->idx > 0 || !(d)->listo)) /* the game has its world put away: nothing of before is good */
static int etCual(int era, const EtDatos *d) { int mundo = era >= ET_MUNDO && era <= ET_CINE; if (d->fin || era == ET_FIN) return ET_FIN; if (!d->dibuja) return ET_BOOT;
  if (d->sabe) { if (d->idx < 0 && !d->listo) return ET_INTRO; if (d->idx > 0) return mundo ? ET_DESCARGA : d->idx == 1 ? ET_MENU : ET_CARGA; if (!d->idx) return era; }
  if (!d->quien) return mundo ? ET_DESCARGA : d->sabe || era > ET_INTRO ? ET_CARGA : ET_INTRO; if (!d->abierta) return ET_MUNDO; if (!d->todo) return ET_LISTO; return d->escena ? ET_CINE : ET_JUEGO; }
/* The parts, in the order they start */
enum { EM_PROT, EM_ESCENA, EM_SIGILO, EM_CAPA, EM_ROPA, EM_CARA, EM_ARMAS, EM_ROJA, EM_UNA, EM_TREPA, EM_GENTE, EM_NAVAL, EM_MUNDO, EM_TRUCOS, EM_CENSO, EM_N };
static const char *const EM_Q[EM_N] = { "what the game allows", "the scenes", "crouching and whistling", "the hood", "the neckerchief and the clothes", "other looks", "the weapons he wears", "the red blades", "the sword alone", "climbing anything", "people", "the ship", "the sky, travel and the count", "the options of the menu", "the record of the session" };
#define ET_CUADROS 3 /* whole pictures of the game with one part before the next */
typedef struct { unsigned on; int cur, todo; long cuadro; } EtPlan;
static void etVacia(EtPlan *p) { p->on = 0; p->cur = -1; p->todo = 0; }
/* puede: the parts that have what they need now. The one that starts in this turn, or -1. What can't start yet doesn't stop the rest */
static int etToca(EtPlan *p, unsigned puede, long cuadro) { int i; if (p->cur >= 0) { if ((unsigned long)(cuadro - p->cuadro) < ET_CUADROS) return -1; p->cur = -1; } for (i = 0; i < EM_N; i++) if (!(p->on >> i & 1) && (puede >> i & 1)) { p->on |= 1u << i; p->cur = i; p->cuadro = cuadro; p->todo = 0; return i; } p->todo = 1; return -1; }
/* What is known of the last time. m: the part that was starting when it ended, or -1. una: failed once, off: failed twice. The ones to keep off this time */
static unsigned etJuzga(int m, unsigned *una, unsigned *off) { unsigned b; if (m < 0 || m >= EM_N) return *off; b = 1u << m; if (*una & b) { *off |= b; *una &= ~b; return *off; } *una |= b; return *off | b; }
#ifndef ET_SOLO
/* ---- and now with the game ---- */
#define ET_GESTOR 143 /* not needed for the rest: without it, it is as before */
/* the names of its fields were taken from AC.Rogue.PatchFix, by PlayDay (MIT), and checked with what the game writes in them */
static EtPlan etPlan = { 0, -1, 0, 0 }; static unsigned etFuera, etUna, etOff; static HANDLE etF = INVALID_HANDLE_VALUE; static volatile LONG etAhora, etFin; static int etIdx = -99, etReady;
#define ET(x) ((etPlan.on & ~etFuera) >> EM_##x & 1)
/* always the same 64 letters in the same place: it costs nothing, and Windows keeps it even if the game closes right after */
static void etMarca(int m) { char z[80]; DWORD k; OVERLAPPED o; static int era = -2; if (etF == INVALID_HANDLE_VALUE || m == era) return; era = m; memset(z, ' ', sizeof z); k = snprintf(z, 63, "%s %d %x %x", VERSION_MENU, m, etUna, etOff); z[k] = ' '; z[62] = '\r'; z[63] = '\n'; memset(&o, 0, sizeof o); WriteFile(etF, z, 64, &k, &o); }
static void etEmpieza(void) { char a[MAX_PATH], v[40] = ""; int m = -1, i; unsigned u = 0, o = 0; FILE *f; snprintf(a, sizeof a, "%sAC-Rogue-Stage.txt", dir); if ((f = fopen(a, "rb"))) { if (fscanf(f, "%39s %d %x %x", v, &m, &u, &o) == 4 && !strcmp(v, VERSION_MENU)) { etUna = u; etOff = o; etFuera = etJuzga(m, &etUna, &etOff); } fclose(f); }
  for (i = 0; i < EM_N; i++) if (etFuera >> i & 1) nota("Stage: %s stays off%s: the game closed just as it started. Delete AC-Rogue-Stage.txt to try it again", EM_Q[i], etOff >> i & 1 ? "" : " this time"); etF = CreateFileA(a, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, 0, 0); etMarca(-1); }
static int etLee(EtDatos *d) { struct { int idx, r_; B p[16]; B flag; } x; Q m = 0; SIZE_T r = 0; B l = 0; d->sabe = 0; d->idx = -99; d->listo = 0; if (!VALE(ET_GESTOR) || !leeq(D(ET_GESTOR), &m) || m < 0x10000 || !ReadProcessMemory(GetCurrentProcess(), (void *)(m + 0x2a8), &x, 8, &r) || r != 8 || !ReadProcessMemory(GetCurrentProcess(), (void *)(m + 0x288), &l, 1, &r) || r != 1 || x.idx < -1 || x.idx > 255 || l > 1) return 0; d->sabe = 1; d->idx = x.idx; d->listo = l; return 1; }
static void etDice(int e) { static int van; int era = etAhora; if (e == era) return; InterlockedExchange(&etAhora, e); if (van++ < 400) nota("Stage: %s -> %s%s", ET_Q[era], ET_Q[e], etIdx == -99 ? " (this game doesn't say where it is)" : ""); }
static void etCae(void) { etVacia(&etPlan); etMarca(-1); }
#endif
