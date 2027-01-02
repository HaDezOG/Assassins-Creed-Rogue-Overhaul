/* ---- The scenes of the story ----
   While one plays, how Shay looks is the game's business: what the mod had put on him is taken away for as long as it lasts, and comes back when he can be played again. What the player chose is never touched: only what is seen.
   Seen on 29 December 2026: the neckerchief stayed over his face for a whole scene, because the order to take it off waits until he moves by himself again. */
enum { ES_JUEGO, ES_ENTRA, ES_ACTIVA, ES_SALE };
static struct { int fase, larga, n, vel; Q c; ULONGLONG t0, t1, tl, tr; /* when this one began, or began again */ int masc, dicho, mira; } esc_;
static volatile LONG escOrig = 1, escPelo = 1; /* [Cinematics] PreserveOriginalCutscenes, PreserveOriginalHair */
static float cineDura; /* how long the longest scene playing lasts: a gesture is not a scene */
#define ESC_LARGA 5.f
static int enCine(void) { return escOrig && esc_.fase != ES_JUEGO; } static int enCineLargo(void) { return enCine() && esc_.larga; }
static int escTarda(void) { return enCine() && GetTickCount64() - esc_.tr > 1500; }
/* what goes with the hood and the hair, and how the game itself had it the last time he went bareheaded without anything of the mod's */
static const Q CABEZA[] = { PELO_BAJO, PELO_ALTO, PELO_CORTO, PELO, CAP_SI, CAP_NO, PAN_NO, PAN_SI };
#define NCAB ((int)(sizeof CABEZA / sizeof *CABEZA))
static struct { Q c; signed char ve[NCAB]; int vale; } natural;
static int cualCab(Q id) { int k; for (k = 0; k < NCAB; k++) if (CABEZA[k] == id) return k; return -1; }
#define SEVE(p) (!(*(unsigned short *)((p) + 0x34) & 8))
static void escMira(const char *que, Q *v, int n) { char z[700]; int i, l = 0; for (i = 0; i < n && l < 660; i++) if (!ajena(ajeC, v[i])) l += snprintf(z + l, 700 - l, " %llu%s", idPieza(v[i]), SEVE(v[i]) ? "" : "(-)"); nota("%s%s", que, l ? z : ""); }
/* learnt while playing, so nothing is guessed; and only from a Shay nobody has dressed as somebody else yet */
static void escAprende(Q c, Q h, Q *v, int n) { int i, k; if ((natural.vale && natural.c == c) || (nAje && ajeC == c) || puesta(h) || conMasc(h) || gesto.t || otroAspecto() || ropa.llevo || abr.puesto || capx.si) return; for (i = 0; i < n; i++) if (idPieza(v[i]) == PAN_SI && SEVE(v[i])) return; for (k = 0; k < NCAB; k++) natural.ve[k] = -1; for (i = 0; i < n; i++) if ((k = cualCab(idPieza(v[i]))) >= 0) natural.ve[k] = SEVE(v[i]) || natural.ve[k] == 1; escMira("Shay as the game has him, bareheaded:", v, n); natural.c = c; natural.vale = 1; }
/* bareheaded in a scene: hair, hood and neckerchief as they were then. If the scene puts the hood up by itself, it is left alone */
static int escCabeza(Q c, Q h, Q *v, int n) { int i, k, van = 0, masc = esc_.masc; (void)c; for (i = 0; i < n; i++) { Q id = idPieza(v[i]); int ve = -1; if ((k = cualCab(id)) < 0) continue; if (id == PAN_SI || id == PAN_NO) { if (!masc) continue; ve = id == PAN_NO; } else { if (!escPelo || puesta(h) || gesto.t || ropa.llevo || capx.si || esc_.n > 30) continue; if (natural.vale && natural.ve[k] >= 0) ve = natural.ve[k]; else if (id == PELO_ALTO || id == CAP_SI) ve = 0; else if (id == PELO_BAJO || id == PELO_CORTO || id == CAP_NO) ve = 1; } if (ve >= 0 && ve != SEVE(v[i])) { veVer(v[i], ve); van++; } } return van; }
/* His ponytail is a piece of its own: it goes away under the hood, and when the hood came down the hair returned and the ponytail did not (three sessions of 29 December 2026). It follows the hood, always */
/* Low hats: his loose hair came out through the crown. Under them he wears the flat one the game made for the hood */
static int sombreroBajo(Q id) { static const Q S_[] = { 69409638392ull, 144305957980ull, 15090687919ull, 15090686881ull, 69409639272ull, 69409639233ull }; int k; for (k = 0; k < 6; k++) if (S_[k] == id) return 1; return 0; }
static void coleta(Q c, Q h, ULONGLONG t) { static ULONGLONG tl; static int van; Q v[MAXV]; int i, n, solo = disSolo && dis.nS, plano, sin, alta, hay = 0; if (!escPelo || t - tl < 200 || gesto.t || ropa.llevo || capx.si || (otroAspecto() && !solo)) return; tl = t; n = piezas(c, v, MAXV); if (n < 5) return; alta = puesta(h); plano = solo && sombreroBajo(dis.id); sin = solo && dis.id == CON_CAPUCHA;
  for (i = 0; i < n; i++) hay |= idPieza(v[i]) == PELO_BAJO ? 1 : idPieza(v[i]) == PELO_ALTO ? 2 : 0;
  for (i = 0; i < n; i++) { Q id = idPieza(v[i]); int ve = -1; if (ajena(c, v[i])) continue; if (id == PELO_CORTO) ve = !alta && !plano && !sin; else if (solo && !alta && hay == 3) { if (id == PELO_BAJO) ve = !plano && !sin; if (id == PELO_ALTO) ve = plano && !sin; } if (ve >= 0 && SEVE(v[i]) != ve) { veVer(v[i], ve); if (id == PELO_CORTO && van++ < 30) nota("Ponytail %s", ve ? "back" : "put away"); } } }
static void velocidad(double v); static double velMenu(void);
/* once for every turn, with him there. n: how many scenes are playing */
static void escSigue(Q c, ULONGLONG t, int n) { Q v[MAXV], h; int np, k; if (!escOrig) { esc_.fase = ES_JUEGO; return; } if (t - esc_.tl < 40) return; esc_.tl = t; if (!(h = cap(c))) return;
  coleta(c, h, t); if (c != esc_.c) { esc_.c = c; esc_.masc = 0; esc_.mira = 0; esc_.n = 0; }
  switch (esc_.fase) {
  case ES_JUEGO: if (n <= 0) { static ULONGLONG ta; if (t - ta > 700) { ta = t; np = piezas(c, v, MAXV); if (np > 4 && !lookId) { escAprende(c, h, v, np);
      /* His ponytail is a piece of its own. With the hood up when he was dressed as somebody else, it was not among what he had on, and he came back without it (seen on 29 December 2026) */
      if (nAje && ajeC == c && !otroAspecto()) { esc_.n = 0; esc_.masc = 0; if ((k = escCabeza(c, h, v, np)) && esc_.dicho < 40) { esc_.dicho++; nota("Hair: %d pieces of his own put back", k); } } } } return; }
    esc_.fase = ES_ENTRA; esc_.t0 = esc_.tr = t; esc_.larga = esc_.n = esc_.mira = 0; esc_.masc = panPuse && conMasc(h); nota("Scene: it begins, the mod steps back%s", esc_.masc ? " (neckerchief off his face)" : ""); /* fall through */
  case ES_ENTRA: case ES_ACTIVA: if (n > 0) { esc_.t1 = t; if (cineDura >= ESC_LARGA && !esc_.larga) { esc_.larga = 1; if (!tRapido && velMenu() != 1) { esc_.vel = 1; velocidad(1); } } }
    if (n <= 0 && t - esc_.t1 > 250) { esc_.fase = ES_SALE; break; } if (t - esc_.t0 > 120) esc_.fase = ES_ACTIVA; break;
  case ES_SALE: if (n > 0) { esc_.fase = ES_ACTIVA; esc_.t1 = esc_.tr = t; /* another one right behind: what came back in between goes away again (1 January 2027, 15:15: the hood stayed up for a whole scene) */ break; } if (t - esc_.t1 < 1000 || (proF.hay & NU_QUIETO) /* the game still has his hands */ || (np = piezas(c, v, MAXV)) < 5) break;
    if (esc_.masc) { int m = conMasc(h); for (k = 0; k < np; k++) { Q id = idPieza(v[k]); if ((id == PAN_SI && SEVE(v[k]) != m) || (id == PAN_NO && SEVE(v[k]) == m)) veVer(v[k], id == PAN_SI ? m : !m); } esc_.masc = 0; }
    if (esc_.vel) { esc_.vel = 0; esc_.fase = ES_JUEGO; if (!tRapido) velocidad(velMenu()); } esc_.fase = ES_JUEGO; nota("Scene: over after %.1f s, what was chosen comes back", (esc_.t1 - esc_.t0) / 1000.); return; }
  if (esc_.masc && !conMasc(h) && esc_.n > 5) esc_.masc = 0; /* the game got to it by itself */
  if (otroAspecto()) return; np = piezas(c, v, MAXV); if (np < 5) return; k = escCabeza(c, h, v, np); esc_.n++; if (k && esc_.dicho < 40) { esc_.dicho++; nota("Scene: %d pieces of his head put back as the game has them", k); } if (!esc_.mira && t - esc_.t0 > 1500) { static int van; esc_.mira = 1; if (van++ < 25) escMira("Scene: what he wears:", v, np); } }
