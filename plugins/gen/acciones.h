/* Each press of the crouch button and what came of it. MIT License.
 * That button does six things depending on where he is, so what it was for is decided when it goes down, and then what happens is watched: RESULT says it, with the time it took, and nothing at all is a problem. */
enum { AC_NADA, AC_AGACHA, AC_SILBA, AC_ALZA, AC_COLGADO, AC_PUNTA, AC_TIMON, AC_OTRO }; static const char *const AC_N[] = { "", "to crouch", "to whistle", "to get up", "to whistle hanging", "to climb down", "to take the helm", "for the game" };
static struct { ULONGLONG t, so; int que, aga, po, suelta, larga; } ac;
static int acDe(const char *w) { return strstr(w, "a tap crouches") ? AC_AGACHA : strstr(w, "hanging and still") ? AC_COLGADO : strstr(w, "crouched and still") ? AC_SILBA : strstr(w, "gets him up") ? AC_ALZA : strstr(w, "climbs down") ? AC_PUNTA : strstr(w, "takes it") ? AC_TIMON : AC_OTRO; }
static void acBaja(const char *porque, ULONGLONG t, int aga_, int po, ULONGLONG so) { ac.que = acDe(porque); ac.t = t; ac.aga = aga_; ac.po = po; ac.so = so; ac.suelta = ac.larga = 0; if (ac.que == AC_OTRO) ac.que = AC_NADA; }
static void acSube(int ms) { if (ac.que) { ac.suelta = 1; if (ms >= 300) ac.larga = 1; } }
/* 0 still waiting or nothing to say, 1 what was expected, 2 something else, 3 nothing. z: in words */
static int acMira(ULONGLONG t, int aga_, int po, ULONGLONG so, char *z, int m) { int ms = (int)(t - ac.t), r = 0; const char *q = 0; if (!ac.que) return 0;
  if (so != ac.so) q = "he whistled", r = ac.que == AC_SILBA || ac.que == AC_COLGADO; else if (aga_ && !ac.aga) q = "he crouched", r = ac.que == AC_AGACHA; else if (!aga_ && ac.aga) q = "he got up", r = ac.que == AC_ALZA || (ac.que == AC_SILBA && (ac.larga || ms >= 290));
  else if (po != ac.po && (po == PO_AIRE || po == PO_TREPA || po == PO_COLGADO || po == PO_AGUA) && ac.po != PO_AIRE && (ac.po != PO_COLGADO || po != PO_TREPA)) q = po == PO_AGUA ? "he went into the water" : ac.po == PO_COLGADO ? "he let go" : "he climbs down or jumps", r = ac.que == AC_PUNTA || ac.larga;
  else if (ac.que == AC_COLGADO && ac.po == PO_COLGADO && (po == PO_SUELO || po == PO_BORDE)) q = "he was no longer hanging", r = 1;
  if (q) { snprintf(z, m, "%s%s: %s, %d ms", AC_N[ac.que], ac.larga ? ", held" : "", q, ms); ac.que = AC_NADA; return r ? 1 : 2; }
  if (ms > 1500) { int l = ac.que == AC_TIMON ? !ac.larga : ac.larga || !ac.suelta; snprintf(z, m, "%s%s: nothing", AC_N[ac.que], ac.larga || !ac.suelta ? ", held" : ""); ac.que = AC_NADA; return l ? 1 : 3; } return 0; }
static volatile int poAlTimon;
static void acOlvida(void) { ac.que = AC_NADA; }
static void acPulsa(const char *w, ULONGLONG t) { acBaja(w, t, agachado, poAhora, siSono); }
static void acTic(ULONGLONG t) { char z[160]; static int era; if (poAlTimon != era) { era = poAlTimon; if (era) { sesDi("RESULT", 0, "he takes the helm, %d ms after the last press", (int)(t - ac.t)); ac.que = AC_NADA; } else sesDi("RESULT", 0, "he leaves the helm"); } { static int arma; if (arma != agaArma) { arma = agaArma; if (ac.que && !arma && !agachado) { sesDi("RESULT", 0, "held: he puts the weapon away, %d ms", (int)(t - ac.t)); ac.que = AC_NADA; } } } int r = acMira(t, agachado, poAhora, siSono, z, sizeof z); if (r) sesDi("RESULT", 0, "%s", z); if (r > 1) sesMal("PROBLEM", r == 3 ? "button without effect" : "button did other", "%s", z); }
