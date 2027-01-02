/* ---- Whose each press is, while the menu of the mod opens, is open and closes ---- MIT License.
   Three states for each controller: the game has it, the menu has it, or something that was pressed in the menu is still down. Nothing here knows the game: it is tried on its own (entrada_prueba.c).
   Until the dev.009 closing the menu kept the whole controller from the game until everything on it was let go, sticks too; and the two buttons that open it, a bit too far apart, opened the pause as well as the menu */
typedef struct { unsigned tapa; WORD q, eco, sale; BYTE palo, estaba, largo; DWORD t, te; } EnMando; /* tapa, palo: what was down in the menu, until it is let go. q: what has come of the two that open it */
static EnMando enPad[4], enPS; static volatile LONG enVent = 120, enLargo; /* how long one of the two waits for the other; and who has already given the first one to the game */
/* b: what the game would see (0x10000 and 0x20000, the triggers). crudo: what is really pressed. palos: 1 the left stick is moved, 2 the right one. Returns what the game sees, and in pl the sticks it doesn't */
static unsigned enPasa(EnMando *s, unsigned b, unsigned crudo, int palos, int menu, unsigned abre, DWORD t, DWORD vent, int *pl) { unsigned k;
  if (menu) { s->estaba = 1; s->tapa = crudo; s->palo = (BYTE)palos; s->q = s->eco = 0; s->largo = 0; *pl = 3; return 0; }
  if (s->estaba) { s->estaba = 0; s->tapa = crudo; /* what closed it may be newer than the last look */ } s->tapa &= crudo; s->palo &= (BYTE)palos; *pl = s->palo; b &= ~s->tapa;
  if (!abre) return b; if (!(abre & (abre - 1))) return b & ~abre; if (abre & ~0x30u) return b; /* only Start and Back are worth waiting for: the rest are for playing, and one that comes late would be felt */
  if ((k = b & abre)) { s->eco = 0; if (!s->q) { s->t = t; s->largo = 0; } if (!s->largo) { s->q |= (WORD)k; if (s->q != abre && t - s->t >= vent) { s->largo = 1; s->sale = s->q; } } return (b & ~abre) | (s->largo ? k & s->sale : 0); } /* the second one, if it is late, is for nobody: the game already has its pause or its map */
  if (s->q && !s->largo && s->q != abre) { s->eco = s->q; s->te = t; } s->q = 0; s->largo = 0; if (s->eco) { if (t - s->te < 80) b |= s->eco; else s->eco = 0; } return b; }
/* The menu is only the menu while somebody draws it. If that stops, everything goes back to the game */
#define EN_VIDA 2000
static volatile DWORD enLatido; static int enMuerto(DWORD t) { DWORD l = enLatido; return l && (int)(t - l) > EN_VIDA; }
/* The keys and the buttons of the mouse that were down when it closed, each one until it is let go, and a moment more: the game reads them by what has changed, and late */
typedef struct { BYTE v; DWORD t; } EnTecla; static EnTecla enK[256], enM[5]; static volatile LONG enKn;
static void enSuelta(EnTecla *k, int n, DWORD t, int (*baja)(int)) { int i; for (i = 0; i < n; i++) if (k[i].v) { if (baja(k[i].v)) k[i].t = t; else if ((int)(t - k[i].t) > 80) { k[i].v = 0; InterlockedDecrement(&enKn); } } }
static void enPon(EnTecla *k, int v, DWORD t) { if (!k->v) InterlockedIncrement(&enKn); k->v = (BYTE)v; k->t = t; }
/* How it is moved: with the cross, a stick or both; how far the stick has to go; and how fast it goes on by itself */
static int enCon, enSens = 1, enRep = 1; static const int EN_LEJOS[3] = { 24000, 18000, 12000 }; static const WORD EN_CADA[4][2] = { { 600, 170 }, { 380, 95 }, { 260, 55 }, { 0, 0 } };
