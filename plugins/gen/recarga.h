/* Loading the pistols faster. MIT License.
 * While he loads, his animations run faster, with the game's own function, the one that is also used for running crouched. His steps on the ground don't get longer with it.
 * What is chosen in the menu (cargaV) is only read here: whatever ends one loading, the next one goes at the same speed.
 * Until revision 33 one loading lasted a guess, 8 seconds divided by the speed, and any other button ended it for good. Now the end is read from the weapon: the game keeps how many shots are loaded and how many fit, and adds one
 * each time his hands finish with a barrel. If those numbers can't be read, the guess is still there. */
#define CARGA_MS 8000
#define CARGA_UNA 6600 /* with no barrel finished in this long, at normal speed, he isn't loading any more */
#define CARGA_COLA 380 /* after the last one his hands still come down */
static volatile LONG cargaV = 2; static const float CARGA_F[4] = { 1, 1.5f, 2, 3 }; static volatile ULONGLONG tHerr; /* the button of the tool he has chosen: with every pistol empty it doesn't shoot, it loads (the game says so on the screen) */ static void cargaTeclas(ULONGLONG t); static volatile ULONGLONG tAccion; /* a button for something else: hit, jump, take, let go, shoot */
/* The function that loads, found once by its own code. It says where the numbers of a weapon are: +10 loaded, +14 or +18 how many fit */
static Q (*balaClase)(void), (*balaParte)(Q, Q); static int balaVan;
static void balaBusca(const B *t, SIZE_T n) { static const B P[] = { 0x83, 0xfb, 0x25, 0x74, 0x14, 0x83, 0xfb, 0x26, 0x74, 0x0f, 0x83, 0xfb, 0x27, 0x74, 0x0a, 0x83, 0xfb, 0x28, 0x74, 0x05, 0x8b, 0x7a, 0x14, 0xeb, 0x03, 0x8b, 0x7a, 0x18, 0x8b, 0x42, 0x1c }; const B *p = t + 0x40, *e = t + n - sizeof P, *q = 0; int k = 0;
  while (p < e && (p = memchr(p, 0x83, e - p))) { if (!memcmp(p, P, sizeof P)) { q = p; k++; } p++; }
  if (k == 1 && q[-0x29] == 0xe8 && q[-0x1e] == 0xe8 && q[-0x0d] == 0x48 && q[-0x0b] == 0x50 && q[-0x0a] == 0x78) { balaClase = (void *)(q - 0x24 + *(int *)(q - 0x28)); balaParte = (void *)(q - 0x19 + *(int *)(q - 0x1d)); }
  nota("Loading: the shots in each weapon %s", balaClase ? "found" : "not found, the time is guessed"); }
/* each weapon he carries that is loaded: how many are in it and how many fit. Returns how many weapons, -1 if it can't be known */
typedef struct { Q d; int n, c, t; } Bala;
static int balasLee(Q h, Bala *o) { static const B T_[] = { 5, 0xd, 0xe, 0xf, 0x10, 0x11, 0x12, 0x16, 0x17, 0x1a, 0x1e, 0x1f, 0x21 }; Q vt, fs, ff, r, a, w, x, d, cl; int i, j, van = 0, sl, c, n; if (!h || !balaClase || !leeq(h, &vt) || !leeq(vt + 0x3a8, &fs) || !leeq(vt + 0x2f8, &ff) || !(cl = balaClase())) return -1;
  for (i = 0; i < (int)sizeof T_ && van < 8; i++) { sl = ((int (*)(Q, int, int))fs)(h, T_[i], 0); if (sl < 0 || sl >= 0x27) continue; r = ((Q (*)(Q, int))ff)(h, sl); if (!r || !leeq(r, &a) || !a || !leeq(a, &w) || !w || *(int *)(a + 0xc) >= 0) continue;
    if (!(x = balaParte(w, cl)) || !leeq(x + 0x78, &d) || !d) continue; for (j = 0; j < van && o[j].d != d; j++); if (j < van) continue; n = *(volatile int *)(d + 0x10); c = *(volatile int *)(d + 0x14); if (c < 1 || c > 32 || n < 0 || n > 64) continue; o[van].d = d; o[van].n = n; o[van].t = T_[i]; o[van++].c = c; }
  return van; }
static ULONGLONG cargaDe, cargaProg, cargaPara; /* since when, the last barrel, and since when it is held back by another button */ static ULONGLONG tCambio, tTiro; /* when a pistol last changed, and when anything of his was fired */ static Q cargaArma; static int cargaMas; /* pressed again while it was going on */
/* The arms load on layer 1 while he walks and on layer 0 when he stands still. With the stick pushed layer 0 are his steps, and those are left alone. It comes in and goes out little by little, without a jump */
static void cargaPon(Q h, float f, int anda) { Q o, g; int k; if (!leeq(h - 0x1f0 + 0x1e8, &o) || !o || !(g = ((Q (*)(Q))agaF[0])(o))) return; for (k = anda; k < 2; k++) if (fabsf(((float (*)(Q, int, int))agaF[2])(g, k, 0) - f) > .004f) ((void (*)(Q, float, int, int, int))agaF[1])(g, f, k, 0, 0); }
/* puede: on his feet or hanging, in the world, no scene, no helm. Returns 1 while it lasts */
static int cargaSigue(Q h, int puede, ULONGLONG t) { static ULONGLONG visto_, vistoH, tl, tb, vacia;  static Q hh; static int dice; static Bala b[8], b0[8]; static int nb = -1, nb0 = -1, van; ULONGLONG p = tL1, ph = tHerr; float f = CARGA_F[cargaV & 3]; const char *por = 0; int k, j, sube = 0, falta = 0, lleno = 0, hay = 0, quedan = 0; Q o, g; ULONGLONG una;
  if (!h || !puede) nb0 = -1;
  if (h && puede && ((p && p > visto_) || (ph && ph != vistoH) || t - tb >= (cargaDe ? 40 : 130))) { tb = t; nb = balasLee(h, b); for (k = 0; k < nb; k++) { for (j = 0; j < nb0; j++) if (b0[j].d == b[k].d && b[k].n > b0[j].n) { sube = b[k].n - b0[j].n; cargaArma = b[k].d; if (van++ < 300) nota("Loading: +%d ms, %d of %d in weapon %x%s", cargaDe ? (int)(t - cargaDe) : 0, b[k].n, b[k].c, b[k].t, cargaPara ? ", held back" : ""); }
      for (j = 0; j < nb0; j++) if (b0[j].d == b[k].d && b[k].n < b0[j].n) tTiro = t;
      for (j = 0; j < nb0; j++) if (b0[j].d == b[k].d && b[k].n != b0[j].n && b[k].t != 0x21) { tCambio = t; if (b[k].n < b0[j].n) vacia = t; } } memcpy(b0, b, sizeof b); nb0 = nb; }
  /* the pistols. The rifle (21) is loaded another way, and with half its darts it would say that something is always missing */
  for (k = 0; k < nb; k++) if (b[k].t != 0x21) { hay++; if (b[k].n < b[k].c) falta++; if (b[k].n) quedan++; }
  if (ph && ph != vistoH) { vistoH = ph; if (!cargaDe && nb > 0 && falta && !quedan && t - tCambio > 500 && ph > visto_) { p = ph; visto_ = ph - 1; } }
  if (p && p > visto_) { visto_ = p; if (puede && f > 1 && h && t - p < 500 && agaF[0] && agaF[1] && agaF[2]) { if (hay && !falta) { if (dice < 60) { dice++; nota("Loading: asked, everything is loaded already"); } } else { if (!cargaDe) nota("Loading: faster, x%.1f", f); cargaMas = cargaDe != 0; cargaDe = p; cargaProg = cargaPara = 0; if (!cargaMas) cargaArma = 0; hh = h; tl = 0; } } }
  { static int van_; char z[200] = ""; int l = 0; if (p && p == visto_ && van_ < 40 && t - p < 500) { static ULONGLONG u; if (u != p) { u = p; van_++; for (k = 0; k < nb && l < 170; k++) l += snprintf(z + l, 200 - l, " %x:%d/%d", b[k].t, b[k].n, b[k].c); nota("Loading: weapons%s", z); } } }
  /* The last shot is gone and the game loads by itself, without any button (seen in the game on 29 December 2026: "cancel the loading" on the screen right after it). Until revision 33 that one always went at normal speed */
  if (vacia && (quedan || !falta || t - vacia > 5000)) vacia = 0;
  if (!cargaDe && vacia && t - vacia > 400 && tApunta > vacia + 350 /* only if he goes on aiming: lowering the arm at once, the game doesn't load */ && tAccion < vacia + 300 && hay && puede && f > 1 && agaF[0] && agaF[1] && agaF[2]) { nota("Loading: faster, x%.1f (by itself, all empty)", f); vacia = 0; cargaMas = 0; cargaDe = t; cargaProg = cargaPara = 0; hh = h; tl = 0; }
  /* one more in the weapon and nobody saw the button: a key, another controller */
  if (!cargaDe && sube == 1 && falta && puede && f > 1 && agaF[0] && agaF[1] && agaF[2]) { nota("Loading: faster, x%.1f (seen in the weapon)", f); cargaMas = 0; cargaDe = cargaProg = t; cargaPara = 0; hh = h; tl = 0; }
  if (!cargaDe) return 0;
  if (sube) { cargaProg = t; if (cargaPara) { cargaPara = 0; cargaMas = 0; } }
  lleno = nb > 0 && hay && !falta && cargaProg >= cargaDe;
  if (!cargaPara && tAccion > cargaDe + 150 && tAccion > cargaProg) cargaPara = t;; /* aiming doesn't stop him: seen in the game on 29 December 2026, he goes on loading and aims when he is done. Until revision 33 it went back to normal speed there */
  una = cargaProg > cargaDe ? cargaProg : cargaDe; if (nb > 0) una = t - una > CARGA_UNA / (cargaPara ? 1 : f); else una = t - cargaDe > CARGA_MS / f;
  if (!puede || h != hh) por = "not the moment"; else if (f <= 1) por = "turned off"; else if (lleno && t - cargaProg > CARGA_COLA) por = "loaded"; else if (una) por = cargaPara ? "another button" : "time"; else if (cargaPara && nb <= 0) por = "another button";
  if (por) { nota("Loading: normal again after %d ms (%s)", (int)(t - cargaDe), por); cargaDe = cargaPara = 0; cargaArma = 0; InterlockedExchange(&cargando, 0); if (h && h == hh) agaPonVel(h, 1); return 0; }
  if (dice < 60 && t - tl > 400 && leeq(h - 0x1f0 + 0x1e8, &o) && o && (g = ((Q (*)(Q))agaF[0])(o))) { float v[2]; tl = t; dice++; for (k = 0; k < 2; k++) v[k] = ((float (*)(Q, int, int))agaF[2])(g, k, 0); nota("Loading: +%d ms, layers were x%.2f x%.2f", (int)(t - cargaDe), v[0], v[1]); }
  if (cargaPara) { if (cargando) { InterlockedExchange(&cargando, 0); agaPonVel(h, 1); } return 1; }
  { float r = (t - (cargaProg > cargaDe && !cargando ? cargaProg : cargaDe)) / 160.f; if (cargaMas || cargando > 1) r = 1; if (r > 1) r = 1; if (r < 0) r = 0; if (lleno) { float q = ((LONGLONG)(cargaProg + CARGA_COLA) - (LONGLONG)t) / 220.f; if (q < r) r = q < 0 ? 0 : q; } cargaPon(h, 1 + (f - 1) * r, (LONGLONG)(t - agaPalanca) < 200); InterlockedExchange(&cargando, r >= 1 ? 2 : 1); } return 1; }
