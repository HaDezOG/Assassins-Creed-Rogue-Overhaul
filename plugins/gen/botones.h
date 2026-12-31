/* The hood and the neckerchief with one button. MIT License.
 * Asked by a player on Nexus: "making hood and face mask toggleable with a button press, just like the crouch button".
 * Keyboard: H, J and K, that the game leaves free on foot, at the helm and in its menus (its own DefaultBindings.map). Controller: the directions of the pad are the game's, so a tap stays its own and here they are held a moment.
 * It only counts while he is on foot, and never in a scene: boT says so, and only the game's own thread writes it. What it does is the same as "by hand" in the menu: see mano and panMano. */
#define BO_MS 300
#ifndef BO_DE_SERIE
#define BO_DE_SERIE 0 /* off until chosen in the menu: not seen in the game yet */
#endif
enum { BO_CAP, BO_PAN, BO_DOS, BO_N };
static const char *const BO_Q[BO_N] = { "capu", "pano", "ambas" };
static int boPuede(void) { return mListo && !abierto && !tapaT && !tapaM && boT && GetTickCount64() - boT < 400 && juego && GetForegroundWindow() == juego && !waitPause(GetTickCount64()); }
/* n: 0 the other way, 1 on, 2 off */
static void boDa(int i, int n) { static int k; if (k++ < 60) nota("Button: %s %s", BO_Q[i], n == 1 ? "on" : n ? "off" : "changes"); pide(BO_Q[i], n); }
static void boTeclas(BYTE *b) { static BYTE antes[BO_N], mio[BO_N]; int i, j; BYTE *k; for (i = 0; i < BO_N; i++) { int c = BO_K[boK[i]], si; if (!c || c == stanceKey) { antes[i] = mio[i] = 0; continue; } for (j = 0; j < i && BO_K[boK[j]] != c; j++); if (j < i) continue; k = b + c; si = (*k & 128) != 0;
    if (si && !antes[i] && (mio[i] = boPuede())) boDa(i, boManten ? 1 : 0); if (!si && antes[i] && mio[i]) { if (boManten) boDa(i, 2); mio[i] = 0; } antes[i] = si; if (si && mio[i]) *k = 0; } }
/* one per controller. b: what the game is about to see; crudo_: what is really pressed. Returns what the game should see */
typedef struct { BYTE abajo[BO_N], fuera[BO_N], hecho[BO_N], eco[BO_N]; DWORD t[BO_N]; } BoMando; static BoMando boP[4], boPS;
static DWORD boPad(BoMando *s, DWORD b, DWORD crudo_, int gat, const DWORD *M, DWORD t) { int i, j; for (i = 0; i < BO_N; i++) { DWORD k = M[boX[i]]; int si, otro; for (j = 0; j < i && boX[j] != boX[i]; j++); if (!k || j < i) { s->abajo[i] = s->eco[i] = 0; continue; } si = (crudo_ & k) != 0; otro = gat || (crudo_ & ~k);
    if (si) { if (!s->abajo[i]) { s->abajo[i] = 1; s->hecho[i] = s->eco[i] = 0; s->t[i] = t; s->fuera[i] = otro || !boPuede(); } if (s->fuera[i]) continue; if (!s->hecho[i]) { if (otro || !boPuede()) { s->fuera[i] = 1; continue; } if (t - s->t[i] >= BO_MS) { s->hecho[i] = 1; boDa(i, boManten ? 1 : 0); } } b &= ~k; continue; }
    if (s->abajo[i]) { s->abajo[i] = 0; if (!s->fuera[i]) { if (!s->hecho[i]) { s->eco[i] = 1; s->t[i] = t; } else if (boManten) boDa(i, 2); } } /* only a tap: it was the game's */
    if (s->eco[i]) { if (t - s->t[i] < 110) b |= k; else s->eco[i] = 0; } } return b; }
static void boLee(void) { static const wchar_t *K[BO_N] = { L"HoodKey", L"NeckerchiefKey", L"BothKey" }, *X[BO_N] = { L"HoodButton", L"NeckerchiefButton", L"BothButton" }; int i, v; for (i = 0; i < BO_N; i++) { v = GetPrivateProfileIntW(L"Buttons", K[i], BO_DE_SERIE ? i + 1 : 0, ini); boK[i] = v >= 0 && v < BO_NK ? v : 0; v = GetPrivateProfileIntW(L"Buttons", X[i], BO_DE_SERIE && i < 2 ? i + 1 : 0, ini); boX[i] = v >= 0 && v < BO_NX ? v : 0; } boManten = GetPrivateProfileIntW(L"Buttons", L"Hold", 0, ini) != 0; }
