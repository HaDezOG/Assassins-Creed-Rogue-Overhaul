/* ---- Whose the buttons are ---- MIT License.
   One place says what is going on and whether something of the mod may answer to a key or a button there. Everything that answers to one asks here, so what is added later asks here too. The first half knows nothing of the game
   and is tried on its own (contexto_prueba.c). Seen on 1 January 2027, 17:44 and 17:46: choosing darts in the wheel with Up, every press of more than 0.3 s was kept by the mod for the hood, and the wheel stayed where it was */
enum { CX_LIBRE, CX_SIGILO, CX_PARKOUR, CX_PELEA, CX_TIMON, CX_RUEDA /* the cross has just been used: the wheel, or changing of tool */, CX_MISION, CX_ESCENA, CX_PAUSA /* pause, map, inventory, shops */, CX_F1, CX_CARGA, CX_SUELTA /* something has just closed and a button is still down */, CX_FUERA /* not in front */, CX_N };
static const char *const CX_Q[CX_N] = { "free", "hidden", "parkour", "a fight", "the helm", "the wheel", "the mission", "a scene", "a menu of the game", "the debug menu", "loading", "a button still down", "not in front" };
enum { CA_ROPA /* hood and neckerchief by hand */, CA_AGA, CA_SILBA, CA_MENU, CA_N };
static const unsigned CX_R[CA_N] = { 1 << CX_LIBRE | 1 << CX_SIGILO | 1 << CX_PARKOUR, 1 << CX_LIBRE | 1 << CX_SIGILO | 1 << CX_RUEDA | 1 << CX_SUELTA, 1 << CX_LIBRE | 1 << CX_SIGILO | 1 << CX_PARKOUR | 1 << CX_RUEDA | 1 << CX_SUELTA, ~0u & ~(1u << CX_FUERA) };
typedef struct { int fuera, f1, carga, pausa, escena, mision, timon, pelea, parkour, sigilo; } CxDatos;
typedef struct { int cual, suelta, ante; unsigned long long cruz; } CxEstado;
#define CX_RUEDA_MS 1500
/* baja: something is down on any controller or keyboard key of ours. cruz: the cross alone, without L1, L2, R1 or R2. What closed a menu, or was down when the game came back, is not for what comes after it */
static int cxPasa(CxEstado *s, const CxDatos *d, int baja, int cruz, unsigned long long t) { int c = d->fuera ? CX_FUERA : d->f1 ? CX_F1 : d->carga ? CX_CARGA : d->pausa ? CX_PAUSA : d->escena ? CX_ESCENA : d->mision ? CX_MISION : -1; if (s->ante && !cruz) s->cruz = t; /* from when it is let go */ s->ante = cruz;
  if (c == CX_FUERA || c == CX_F1 || c == CX_CARGA || c == CX_PAUSA) s->suelta = 1; else if (!baja) s->suelta = 0; if (c < 0) c = s->suelta ? CX_SUELTA : s->cruz && t - s->cruz < CX_RUEDA_MS ? CX_RUEDA : d->timon ? CX_TIMON : d->pelea ? CX_PELEA : d->parkour ? CX_PARKOUR : d->sigilo ? CX_SIGILO : CX_LIBRE; return s->cual = c; }
static int cxDeja(int contexto, int accion) { return CX_R[accion] >> contexto & 1; }
/* How a button of the controller goes with the ones of the game. 0 none, 1 free, 2 shared but told apart, 3 the game needs it */
static int cxBoton(unsigned b) { unsigned cruz = b & 15, resto = b & ~15u; if (!b) return 0; if (!(b & (b - 1))) return b & 0x30 ? 2 : 3; if (b & 0xf000) return 3; if (cruz && !(cruz & (cruz - 1)) && resto) return resto & 0x30000 ? 3 : 2; return resto & 0x30300 ? 2 : 1; }
