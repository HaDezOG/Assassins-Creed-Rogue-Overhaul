#include "botones_n.h"
/* What the menu offers. Everything runs on functions the game itself has: see trucos.c. */
enum { ACC, SINO, VAL, CONF, DAR, TRAE, ROPA_, DATO, TOMA, CARA_ }; enum { SINJUEGO = 1 };
typedef struct { const wchar_t *const *n, *const *d; int tipo, marca, t; const char *q; const wchar_t *const *lista; int nl, val; } Op;
#include "textos_menu.h"
#include "fotos.h"
static const wchar_t *VELS[] = { L"0.25x", L"0.5x", L"0.75x", L"1x", L"1.5x", L"2x", L"3x" }, *CANT[] = { L"+100", L"+500", L"+1000", L"+5000", L"+10000", L"+50000", L"+100000" }, *BOT[] = { L"Auto", L"Xbox", L"DualSense", L"*", L"Nintendo" }, *CAPU[] = { L"0", L"Auto", L"2", L"3", L"4" }, *RATOS[] = { L"0 s", L"1.5 s", L"3 s", L"5 s" };
static const int RATON[] = { 0, 1500, 3000, 5000 };
static const double VELN[] = { .25, .5, .75, 1, 1.5, 2, 3 }; static const int CANTN[] = { 100, 500, 1000, 5000, 10000, 50000, 100000 };
static Op SHAY[] = { { N_GOD, D_GOD, SINO, 0, T_VIDA }, { N_AMMO, D_AMMO, SINO, 0, T_MUNI }, { N_HIDE, D_HIDE, SINO, 0, T_INVIS }, { N_AIR, D_AIR, SINO, 0, T_AIRE }, { N_NORED, D_NORED, SINO, SINJUEGO, T_SINR }, { N_HEAL, D_HEAL, ACC, 0, 0, "curar" }, { N_FILL, D_FILL, ACC, 0, 0, "equipo" }, { N_COAT, D_COAT, SINO, SINJUEGO, T_ABRI }, { N_SIGILO, D_SIGILO, CONF, SINJUEGO, 0, 0, 0, 3, 1 }, { N_ROT, D_ROT, SINO, SINJUEGO, T_ROT }, { N_TREPA, D_TREPA, SINO, SINJUEGO, T_TREPA } }; /* other parts find theirs by its place: new ones always go last */
typedef struct { unsigned long long id; const wchar_t *const *n; const wchar_t *nombre; } Alguien;
/* whose looks he can take: everybody the game made whole */
static const Alguien CARAS[] = { { 0, 0, L"Shay" }, { 1173255425ull, 0, L"Haytham Kenway" }, { 16577962520ull, 0, L"Haytham Kenway (1735)" }, { 69227134843ull, 0, L"Christopher Gist" }, { 69409638392ull, 0, L"Jack Weeks" }, { 69409637204ull, 0, L"George Monro" }, { 68820335263ull, 0, L"James Cook" }, { 144305958223ull, 0, L"Charles Lee" }, { 68431256220ull, 0, L"William Johnson" }, { 69409637258ull, 0, L"James Wardrop" }, { 69409637231ull, 0, L"Samuel Smith" }, { 69409637339ull, 0, L"Lawrence Washington" },
  { 69409637170ull, 0, L"Achilles Davenport" }, { 19479787775ull, 0, L"Ad\x00e9" L"wal\x00e9" }, { 67705128699ull, 0, L"Liam O\x2019" L"Brien" }, { 69409637042ull, 0, L"Hope Jensen" }, { 69409636974ull, 0, L"Kesegowaase" }, { 69409637607ull, 0, L"Le Chasseur" }, { 68820335325ull, 0, L"Chevalier de la V\x00e9rendrye" },
  { 68431257611ull, 0, L"Benjamin Franklin" }, { 68431257107ull, 0, L"George Washington" }, { 68820335352ull, 0, L"Marquis de Montcalm" }, { 83303473309ull, 0, L"Juhani Otso Berg" }, { 101193811303ull, 0, L"Melanie Lemay" }, { 101193811357ull, 0, L"Violet da Costa" },
  { 32235288178ull, G_ASSASSIN }, { 32235288183ull, G_FASS }, { 15090687919ull, G_BSOL }, { 15090686881ull, G_BCAP }, { 69409639272ull, G_FSOL }, { 69409639233ull, G_FCAP }, { 144305957980ull, G_HUNTER }, { 68491276786ull, G_GANG }, { 28541913211ull, G_PIR }, { 33949588534ull, G_SAIL }, { 184776701016ull, G_SKEL } };
#define NCARAS ((int)(sizeof CARAS / sizeof *CARAS))
#define NROPADE (NCARAS - 1) /* the first is his own; the last, a skeleton, has no clothes to lend */
#define NOMCARA(k) (CARAS[k].n ? CARAS[k].n[mi] : CARAS[k].nombre)
static const wchar_t *CARGAS[] = { L"1x", L"1.5x", L"2x", L"3x" };
static Op ROPERO[] = { { N_SUIT, D_SUIT, ROPA_, 0, 0, "viste", 0, sizeof ROPA / sizeof *ROPA, 0 }, { N_SWORD, D_SWORD, ROPA_, SINJUEGO, 1, "acero", 0, sizeof ACEROS / sizeof *ACEROS, 0 }, { N_PIST, D_SWORD, ROPA_, SINJUEGO, 2, "fuego", 0, sizeof FUEGOS / sizeof *FUEGOS, 0 }, { N_REDB, D_REDB, SINO, SINJUEGO, T_ROJA }, { N_LOOK, D_LOOK, CARA_, 0, 0, 0, 0, NCARAS, 0 }, { N_SELF, D_SELF, ACC, SINJUEGO, 0, "@shay" }, { N_LOAD, D_LOAD, CONF, SINJUEGO, 0, 0, CARGAS, 4, 2 }, { N_ROPADE, D_ROPADE, CARA_, 0, 1, 0, 0, NROPADE, 0 } };
#define OPROPADE (&ROPERO[7])
#define OPCARGA (&ROPERO[6])
static Op CAPA[] = { { N_HOOD, D_HOOD, CONF, SINJUEGO, 0, 0, CAPU, 5, 1 }, { N_HFIGHT, D_HFIGHT, SINO, SINJUEGO, T_CPEL }, { N_HRUN, D_HRUN, SINO, SINJUEGO, T_CCOR }, { N_HHIDE, D_HHIDE, SINO, SINJUEGO, T_CESC }, { N_HSCENE, D_HSCENE, SINO, SINJUEGO, T_CCIN }, { N_HHELM, D_HHELM, SINO, SINJUEGO, T_CTIM }, { N_HNOW, D_HNOW, ACC, 0, 0, "capucha" }, { N_HALL, D_HALL, SINO, SINJUEGO, T_CTOD }, { N_HVIS, D_HVIS, SINO, SINJUEGO, T_CVIS }, { N_HCROU, D_HCROU, SINO, SINJUEGO, T_CAGA }, { N_HCER, D_HCER, SINO, SINJUEGO, T_CCER }, { N_HHUM, D_HHUM, SINO, SINJUEGO, T_CHUM }, { N_QK, D_QKB, TOMA, SINJUEGO, 3 }, { N_QX, D_QXB, TOMA, SINJUEGO, 6 } };
static Op PANU[] = { { N_SCARF, D_SCARF, CONF, SINJUEGO, 0, 0, CAPU, 5, 1 }, { N_PSIN, D_PSIN, SINO, SINJUEGO, T_PSIN }, { N_HFIGHT, D_HFIGHT, SINO, SINJUEGO, T_PPEL }, { N_HRUN, D_HRUN, SINO, SINJUEGO, T_PCOR }, { N_HHIDE, D_HHIDE, SINO, SINJUEGO, T_PESC }, { N_HCROU, D_HCROU, SINO, SINJUEGO, T_PAGA }, { N_HVIS, D_HVIS, SINO, SINJUEGO, T_PVIS }, { N_HCER, D_HCER, SINO, SINJUEGO, T_PCER }, { N_HNOW, D_HNOW, ACC, 0, 0, "pano" }, { N_RATO, D_RATO, CONF, SINJUEGO, 0, 0, RATOS, 4, 1 }, { N_QK, D_QKB, TOMA, SINJUEGO, 4 }, { N_QX, D_QXB, TOMA, SINJUEGO, 7 } };
static const wchar_t *QMS[] = { L"0", L"1" };
/* the quick buttons together: three rows for the hood, for the neckerchief and for both, how they work, and back to the usual ones */
#define BO3(k) { N_QK, D_QKB, TOMA, SINJUEGO, 3 + k }, { N_QX, D_QXB, TOMA, SINJUEGO, 6 + k }, { N_PRESS, D_PRESS, CONF, SINJUEGO, 0, 0, BO_MSN, BO_NMS, 1 }
static Op BOTO[] = { BO3(0), BO3(1), BO3(2), { N_QM, D_QM, CONF, SINJUEGO, 0, 0, QMS, 2, 0 }, { N_BORES, D_BORES, ACC, SINJUEGO, 0, "@botones" } };
#define OPQM (&BOTO[9])
static int opMs(const Op *o) { return o == &BOTO[2] ? 0 : o == &BOTO[5] ? 1 : o == &BOTO[8] ? 2 : -1; }
#define OPPANU (&PANU[0])
#define OPRATO (&PANU[9])
static Op VIAJE[] = { { N_GOAL, D_GOAL, ACC, 0, 0, "meta" }, { N_MARK, D_MARK, ACC, 0, 0, "marca" }, { N_SHIP, D_SHIP, ACC, 0, 0, "alabarco" }, { N_BACK, D_BACK, ACC, 0, 0, "vuelve" } };
static Op BARCO[] = { { N_SGOD, D_SGOD, SINO, 0, T_BVIDA }, { N_SHID, D_SHID, SINO, 0, T_BINV }, { N_WIND, D_WIND, SINO, 0, T_VIENTO } };
static Op MUNDO[] = { { N_SKIP, D_SKIP, ACC, SINJUEGO, 0, "@cine" }, { N_NOCINE, D_NOCINE, SINO, SINJUEGO, T_CINE }, { N_SPEED, D_SPEED, VAL, 0, 0, 0, VELS, 7, 3 }, { N_TIME, D_TIME, VAL, 0, 0, 0, 0, 4, 0 }, { N_WEATH, D_WEATH, VAL, 0, 0, 0, 0, 6, 0 }, { N_CALM, D_CALM, ACC, 0, 0, "calma" }, { N_WANTED, D_WANTED, ACC, 0, 0, "busca" } };
/* People: the numbers are the ones the game gives its own characters */
static const Alguien ENE[] = { { 69409639272ull, G_SOLDIER }, { 69409639195ull, G_SCOUT }, { 69409639214ull, G_BRUTE }, { 69409639233ull, G_CAPTAIN }, { 69409639253ull, G_GUNNER }, { 144305958026ull, G_HUNTER }, { 68491276786ull, G_GANG }, { 68583034789ull, G_STALKER }, { 32235288178ull, G_ASSASSIN }, { 69409637042ull, 0, L"Hope Jensen" }, { 67705128699ull, 0, L"Liam O\x2019" L"Brien" }, { 69409636974ull, 0, L"Kesegowaase" }, { 19479787775ull, 0, L"Ad\x00e9" L"wal\x00e9" }, { 69409637170ull, 0, L"Achilles Davenport" } };
static const Alguien ALI[] = { { 15090687919ull, G_SOLDIER }, { 15090687831ull, G_SCOUT }, { 15090686761ull, G_BRUTE }, { 15090686881ull, G_CAPTAIN }, { 15090687861ull, G_GUNNER }, { 144305957980ull, G_HUNTER }, { 68530126338ull, G_TEMPLAR }, { 1173255425ull, 0, L"Haytham Kenway" }, { 69227134843ull, 0, L"Christopher Gist" }, { 69409638392ull, 0, L"Jack Weeks" }, { 69409637204ull, 0, L"George Monro" }, { 68820335263ull, 0, L"James Cook" } };
#define ALGUIENES(p) ((p)->t == 2 ? ENE : ALI)
static Op PERSONAS[] = { { N_ALLY, D_ALLY, TRAE, 0, 1, "tr1", 0, sizeof ALI / sizeof *ALI, 0 }, { N_ENEMY, D_ENEMY, TRAE, 0, 2, "tr2", 0, sizeof ENE / sizeof *ENE, 0 }, { N_HARD, D_HARD, CONF, SINJUEGO, 0, 0, 0, 3, 0 }, { N_JOIN, D_JOIN, SINO, 0, T_SOCIO }, { N_LEAVE, D_LEAVE, ACC, 0, 0, "adios" } };
static Op COSAS[] = { { N_MONEY, D_GIVE, DAR, 0, 0, "obj1", CANT, 7, 2 }, { N_WOOD, D_GIVE, DAR, 0, 1, "obj50", CANT, 7, 1 }, { N_METAL, D_GIVE, DAR, 0, 2, "obj51", CANT, 7, 1 }, { N_CLOTH, D_GIVE, DAR, 0, 3, "obj52", CANT, 7, 1 }, { N_STONE, D_GIVE, DAR, 0, 4, "obj53", CANT, 7, 1 }, { N_TOBACCO, D_GIVE, DAR, 0, 5, "obj54", CANT, 7, 1 } };
/* the crouch button, with the name of each controller; the last one is off */
static const wchar_t *STANCE_NAMES[]={L"B",L"A",L"X",L"LT",L"RT + R3",L"-"}, *AGA_TECLA[]={L"Ctrl",L"C"};
static Op AJUSTES[] = { { N_LANG, D_LANG, CONF, SINJUEGO, 0, 0, NULL, NI + 1, 0 }, { N_BUT, D_BUT, CONF, SINJUEGO, 0, 0, BOT, 5, 0 }, { N_MAP, D_MAP, CONF, SINJUEGO, 0, 0, BOT, 4, 2 }, { N_KEY, D_KEY, TOMA, SINJUEGO, 1 }, { N_PAD, D_PAD, TOMA, SINJUEGO, 2 }, { N_CROUCH,D_CROUCH,CONF,SINJUEGO,0,0,STANCE_NAMES,6,0 },{PAUSE18,TIP18,CONF,SINJUEGO,0,0,0,2,1},{COLOR18,TIP18,CONF,SINJUEGO,0,0,0,2,1}, { N_GLANG, D_GLANG, CONF, SINJUEGO, 0, 0, NULL, NI, 0 }, { N_EXIT, D_EXIT, ACC, SINJUEGO, 0, "@salir" }, { N_CROUCHK, D_CROUCHK, CONF, SINJUEGO, 0, 0, AGA_TECLA, 2, 0 }};
#define OPAGATEC (&AJUSTES[10])
#define OPSIGILO (&SHAY[8])
#define OPIDIOMA (&AJUSTES[8])
#include "idioma.h"
#define OPCARA (&ROPERO[4])
#define OPMAPA (&AJUSTES[2])
#define OPCLIMA (&MUNDO[4])
#define OPDUREZA (&PERSONAS[2])
static Op DATOS[] = { { N_ST0, D_STAT, DATO, SINJUEGO, 0 }, { N_ST1, D_STAT, DATO, SINJUEGO, 1 }, { N_ST2, D_STAT, DATO, SINJUEGO, 2 }, { N_ST3, D_STAT, DATO, SINJUEGO, 3 }, { N_ST4, D_STAT, DATO, SINJUEGO, 4 }, { N_REC, D_REC, SINO, SINJUEGO, T_SES }, { N_MAL, D_MAL, ACC, SINJUEGO, 0, "@fallo" }, { N_ST5, D_REC, DATO, SINJUEGO, 5 }, { N_ST6, D_ST6, DATO, SINJUEGO, 6 } };
static const struct { int v; const wchar_t *n; } TECLAS_[20] = { { VK_F1, L"F1" }, { VK_F2, L"F2" }, { VK_F3, L"F3" }, { VK_F4, L"F4" }, { VK_F5, L"F5" }, { VK_F6, L"F6" }, { VK_F7, L"F7" }, { VK_F8, L"F8" }, { VK_F9, L"F9" }, { VK_F10, L"F10" }, { VK_F11, L"F11" }, { VK_INSERT, L"Insert" }, { VK_HOME, L"Home" }, { VK_END, L"End" }, { VK_DELETE, L"Delete" }, { VK_PRIOR, L"Page Up" }, { VK_NEXT, L"Page Down" }, { VK_MULTIPLY, L"Num *" }, { VK_DIVIDE, L"Num /" }, { VK_DECIMAL, L"Num ." } };
static const wchar_t *const *const CIELOS[6] = { U_AUTO, U_W1, U_W2, U_W3, U_W4, U_W0 }, *const *const FUERZAS[3] = { U_F0, U_F1, U_F2 };
typedef struct { const wchar_t *const *n; Op *o; int k; } Cat;
#define C_(a, x) { a, x, sizeof x / sizeof *x }

static Cat CATS[] = { C_(C_SHAY, SHAY), C_(C_GEAR, ROPERO), C_(C_HOOD, CAPA), C_(N_SCARF, PANU), C_(C_BOTO, BOTO), C_(C_SHIP, BARCO), C_(C_PEOPLE, PERSONAS), C_(C_WORLD, MUNDO), C_(C_TRAVEL, VIAJE), C_(C_ITEMS, COSAS), C_(C_STATS, DATOS),
 C_(C_SETTINGS, AJUSTES) };
#define NC ((int)(sizeof CATS / sizeof *CATS))
/* Editions: [Menu] Edition = 1 Light, 2 Standard, 3 Experimental. Not written: Standard. The options never move from their place in the lists: the ones that aren't in an edition are just not shown, and what they turn on doesn't start */
static const char *const EDI_N[] = { "?", "Light", "Standard", "Experimental" };
static int opVe(const Op *o) { if (edicion < 3 && o->tipo == SINO && o->t == T_TREPA) return 0; if (edicion < 2 && (o == OPSIGILO || o == &AJUSTES[5] || o == OPAGATEC || o == OPCARA || o == &ROPERO[5] || o == OPROPADE || (o->tipo == SINO && (o->t == T_ROT || o->t == T_CAGA || o->t == T_PAGA || o->t == T_ROJA)))) return 0; return 1; }
static int catVe(int c) { return edicion > 1 || CATS[c].o != PERSONAS; }
static int catN(int c) { int i, n = 0; for (i = 0; i < CATS[c].k; i++) n += opVe(CATS[c].o + i); return n; }
static int filaDe(int c, int i) { int j, n = 0; for (j = 0; j < i; j++) n += opVe(CATS[c].o + j); return n; } /* the row where option i is drawn */
static int opDe(int c, int r) { int i; for (i = 0; i < CATS[c].k; i++) if (opVe(CATS[c].o + i) && !r--) return i; return -1; } /* and the option of a row */
/* Time of day: the clock of the game itself */
#define HORA (*(volatile float *)D(118))
#define OPHORA (&MUNDO[3])
static const float HORAS[4] = { 7, 12.5f, 17.3f, 1 }; static const wchar_t *const *const FRANJA[4] = { U_T0, U_T1, U_T2, U_T3 };
static int franja(void) { float h = HORA; return h >= 5 && h < 10.5f ? 0 : h >= 10.5f && h < 16.5f ? 1 : h >= 16.5f && h < 20.5f ? 2 : 3; }
