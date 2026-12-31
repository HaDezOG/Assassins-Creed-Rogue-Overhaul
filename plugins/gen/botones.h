/* The hood and the neckerchief with one button. MIT License.
 * Asked by a player on Nexus: "making hood and face mask toggleable with a button press, just like the crouch button".
 * Keyboard: H, J and K, that the game leaves free on foot, at the helm and in its menus (its own DefaultBindings.map). Controller: the directions of the pad are the game's, so a tap stays its own and here they are held a moment.
 * Any other key, button of the mouse or button of the controller can be chosen in the menu, by pressing it: see tomaSigue in menu.h.
 * It only counts while he is on foot, and never in a scene: boT says so, and only the game's own thread writes it. What it does is the same as "by hand" in the menu: see mano and panMano. */
enum { BO_CAP, BO_PAN, BO_DOS, BO_N };
static const char *const BO_Q[BO_N] = { "capu", "pano", "ambas" }; static const int BO_K0[BO_N] = { 35, 36, 37 }, BO_X0[BO_N] = { 1, 2, 0 };
static int boPuede(void) { return mListo && !abierto && !tapaT && !tapaM && boT && GetTickCount64() - boT < 400 && juego && GetForegroundWindow() == juego && !waitPause(GetTickCount64()); }
/* n: 0 the other way, 1 on, 2 off */
static void boDa(int i, int n) { static int k; if (k++ < 60) nota("Button: %s %s", BO_Q[i], n == 1 ? "on" : n ? "off" : "changes"); pide(BO_Q[i], n); }
/* one press of the key or of the button of the mouse. Returns 1 if it is ours and the game should not see it */
static int boPulsa(int i, int si) { static BYTE antes[BO_N], mio[BO_N]; if (si < 0) { antes[i] = mio[i] = 0; return 0; } if (si && !antes[i] && (mio[i] = boPuede())) boDa(i, boManten ? 1 : 0); if (!si && antes[i] && mio[i]) { if (boManten) boDa(i, 2); mio[i] = 0; } antes[i] = si; return si && mio[i]; }
static int boRepe(int i) { int j; for (j = 0; j < i; j++) if (boK[j] == boK[i]) return 1; return 0; } /* two with the same key: only the first one */
static void boTeclas(BYTE *b) { int i; for (i = 0; i < BO_N; i++) { int c = boK[i]; if (c >= BO_RAT) continue; if (c <= 0 || c == stanceKey || boRepe(i)) { boPulsa(i, -1); continue; } if (boPulsa(i, (b[c] & 128) != 0)) b[c] = 0; } }
/* the mouse, once per picture: b has a bit for each button */
static volatile LONG boRueda; /* +1 up, -1 down, since the last picture */
static void boRaton(unsigned b) { static ULONGLONG t; int i; LONG r = InterlockedExchange(&boRueda, 0); for (i = 0; i < BO_N; i++) { int c = boK[i]; if (c < BO_RAT || boRepe(i)) continue; if (c >= BO_RAR) { if ((c == BO_RAR ? r > 0 : r < 0) && GetTickCount64() - t > 250 && boPuede()) { t = GetTickCount64(); boDa(i, 0); } } else boPulsa(i, b >> (c - BO_RAT) & 1); } }
/* what the game reads of the mouse, without what is ours. l: how far the wheel turned; q: its buttons */
static void boQuita(LONG *l, BYTE *q, int n) { int i; for (i = 0; i < BO_N; i++) { int c = boK[i]; if (c < BO_RAT || !boPuede()) continue; if (c >= BO_RAR) { if (c == BO_RAR ? *l > 0 : *l < 0) *l = 0; } else if (c - BO_RAT < n) q[c - BO_RAT] = 0; } }
/* one per controller. b: what the game is about to see; crudo_: what is really pressed. Returns what the game should see */
typedef struct { BYTE abajo[BO_N], fuera[BO_N], hecho[BO_N], eco[BO_N]; DWORD t[BO_N]; } BoMando; static BoMando boP[4], boPS;
static DWORD boPad(BoMando *s, DWORD b, DWORD crudo_, DWORD t) { int i, j; for (i = 0; i < BO_N; i++) { DWORD k = boX[i]; int si, otro; for (j = 0; j < i && boX[j] != boX[i]; j++); if (!k || j < i) { s->abajo[i] = s->eco[i] = 0; continue; } si = (crudo_ & k) == k; otro = (crudo_ & ~k) != 0;
    if (si) { if (!s->abajo[i]) { s->abajo[i] = 1; s->hecho[i] = s->eco[i] = 0; s->t[i] = t; s->fuera[i] = otro || !boPuede(); } if (s->fuera[i]) continue; if (!s->hecho[i]) { if (otro || !boPuede()) { s->fuera[i] = 1; continue; } if (t - s->t[i] >= (DWORD)boMs[i]) { s->hecho[i] = 1; boDa(i, boManten ? 1 : 0); } } b &= ~k; continue; }
    if (s->abajo[i]) { s->abajo[i] = 0; if (!s->fuera[i]) { if (!s->hecho[i]) { s->eco[i] = 1; s->t[i] = t; } else if (boManten) boDa(i, 2); } } /* only a tap: it was the game's */
    if (s->eco[i]) { if (t - s->t[i] < 110) b |= k; else s->eco[i] = 0; } } return b; }
static const wchar_t *const BO_I[BO_N] = { L"Hood", L"Neckerchief", L"Both" };
static void boEscribe(int i, const wchar_t *q, int v) { wchar_t k[40], z[16]; wsprintfW(k, L"%ls%ls", BO_I[i], q); wsprintfW(z, L"%d", v); WritePrivateProfileStringW(L"Buttons", k, z, ini); }
static int boDe(int i, const wchar_t *q, int d) { wchar_t k[40]; wsprintfW(k, L"%ls%ls", BO_I[i], q); return GetPrivateProfileIntW(L"Buttons", k, d, ini); }
static void boLee(void) { int i, v; for (i = 0; i < BO_N; i++) { v = boDe(i, L"Scan", BO_K0[i]); boK[i] = v > 1 && v <= BO_RAB ? v : 0; v = boDe(i, L"Pad", BO_X0[i]); boX[i] = v > 0 && !(v & ~0x3f3ff) ? v : 0; v = boDe(i, L"Press", 300); boMs[i] = v < 0 ? 0 : v > 3000 ? 3000 : v; } boManten = GetPrivateProfileIntW(L"Buttons", L"Hold", 0, ini) != 0; }
