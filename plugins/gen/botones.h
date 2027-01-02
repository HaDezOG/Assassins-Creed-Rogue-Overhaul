/* The hood and the neckerchief with one button. MIT License.
 * Asked by a player on Nexus: "making hood and face mask toggleable with a button press, just like the crouch button".
 * Keyboard: H, J and K, that the game leaves free on foot, at the helm and in its menus (its own DefaultBindings.map). Controller: the cross is the game's, all of it (the wheel, the tools, the darts), so here it is L1 and the cross together. Until the R36 it was the cross held, and it got in the way.
 * Any other key, button of the mouse or button of the controller can be chosen in the menu, by pressing it: see tomaSigue in menu.h.
 * It only counts while he is on foot, and never in a scene: boT says so, and only the game's own thread writes it. What it does is the same as "by hand" in the menu: see mano and panMano. */
enum { BO_CAP, BO_PAN, BO_DOS, BO_N };
static const char *const BO_Q[BO_N] = { "capu", "pano", "ambas" }; static const int BO_K0[BO_N] = { 35, 36, 37 };
static CxEstado cx_; static CxDatos cxD;
#define cxPuede(a) cxDeja((int)cxAhora, a)
#ifndef BO_SOLO
/* once for each picture, with what the rest of the mod knows */
static void cxMira(void) { static int era = -1, van; int c; ULONGLONG t = GetTickCount64(); unsigned h = proF.hay; if (armaSuelta) { LONG q = InterlockedExchange(&armaSuelta, 0); int k; for (k = 0; k < 2; k++) if (q >> k & 1) { ROPERO[1 + k].val = 0; WritePrivateProfileStringW(L"Menu", k ? L"Pistols" : L"Sword", L"0", ini); mdi(0, L"%ls: %ls", ROPERO[1 + k].n[mi], NOMROPA(&ROPERO[1 + k], 0)); } } cxD.fuera = !juego || GetForegroundWindow() != juego; cxD.f1 = abierto || tapaT || tapaM; cxD.pausa = waitPause(t) || etIdx == 0; cxD.carga = !cxD.pausa && !(etAhora >= ET_LISTO && etAhora <= ET_CINE); cxD.escena = etAhora == ET_CINE || (h & (NU_ESCENA | NU_VIDEO)) != 0; cxD.mision = (h & NU_QUIETO) != 0 || (proF.sabe > 0 && !(proF.deja & PP_TODO)); cxD.timon = (h & NU_TIMON) != 0; cxD.pelea = (h & NU_PELEA) != 0; cxD.parkour = poAhora != PO_SUELO; cxD.sigilo = agachado || agaOculto;
  c = cxPasa(&cx_, &cxD, (int)cxBaja, (int)cxCruz, t); InterlockedExchange(&cxAhora, c); if (c != era) { era = c; if (van++ < 300 && c != CX_SUELTA) nota("Controls: %s", CX_Q[c]); } }
#endif
static int boPuede(void) { return cxPuede(CA_ROPA) && !proNo[PR_BOTON] && mListo && !abierto && !tapaT && !tapaM && boT && GetTickCount64() - boT < 400 && juego && GetForegroundWindow() == juego && !waitPause(GetTickCount64()); }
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
#include "botones_p.h"
static const wchar_t *const BO_I[BO_N] = { L"Hood", L"Neckerchief", L"Both" };
static void boEscribe(int i, const wchar_t *q, int v) { wchar_t k[40], z[16]; wsprintfW(k, L"%ls%ls", BO_I[i], q); wsprintfW(z, L"%d", v); WritePrivateProfileStringW(L"Buttons", k, z, ini); }
static int boDe(int i, const wchar_t *q, int d) { wchar_t k[40]; wsprintfW(k, L"%ls%ls", BO_I[i], q); return GetPrivateProfileIntW(L"Buttons", k, d, ini); }
/* Once: who still had the cross held, as it came until the R36 and not because he chose it, goes on to L1 and the cross. What it was is written beside it */
static void boMuda(void) { static const int ERA[BO_N] = { 1, 2, 0 }; int i, v; if (GetPrivateProfileIntW(L"Buttons", L"Version", 1, ini) >= 2) return; for (i = 0; i < 2; i++) if ((v = boDe(i, L"Pad", -1)) == ERA[i]) { boEscribe(i, L"PadBefore", v); boEscribe(i, L"Pad", BO_X0[i]); boEscribe(i, L"Press", 0); nota("Quick button: %s, from the cross held to L1 and the cross", BO_Q[i]); } WritePrivateProfileStringW(L"Buttons", L"Version", L"2", ini); }
static void boLee(void) { int i, v; boMuda(); for (i = 0; i < BO_N; i++) { v = boDe(i, L"Scan", BO_K0[i]); boK[i] = v > 1 && v <= BO_RAB ? v : 0; v = boDe(i, L"Pad", BO_X0[i]); boX[i] = v > 0 && !(v & ~0x3f3ff) ? v : 0; v = boDe(i, L"Press", BO_MSDE(boX[i])); boMs[i] = v < 0 ? 0 : v > 3000 ? 3000 : v; } boManten = GetPrivateProfileIntW(L"Buttons", L"Hold", 0, ini) != 0; }
