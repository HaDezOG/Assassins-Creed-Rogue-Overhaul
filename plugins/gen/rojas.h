/* ---- Red blades, only on Shay ----
   Every sword in the game takes its picture from the same two sheets, so dyeing a sheet dyes everyone's. Here Shay's sword and dagger wear a copy of their material instead, and only that copy looks at a red version
   of the sheet, made on the graphics card from the one the game has loaded. Memory only */
#define VT_TEXTURA D(107)
#define VT_GTEX D(109)
#define VT_MATERIAL D(108)
typedef struct { Q p; int debil; unsigned fuerte; Q id; } Asa;
static struct Roja { Q M; volatile LONG fase; unsigned attempts; ULONGLONG retryAt; Q asa; int n; Q tex[8]; void *volatile srv[8]; Asa am, at[8], as_; Q nuevo, h18; B ser[0x80] __attribute__((aligned(16))); B txt[8][0xa8], g[8][0x108]; } RJ[24] __attribute__((aligned(16))); static volatile LONG nRJ;
static Q texDe(Q h) { Q d, v; return h > 0x10000 && leeq(h, &d) && d > 0x10000 && leeq(d, &v) && v == VT_TEXTURA ? d : 0; }
static int hojaDe(Q M, Q *t, int m) { Q s, x, d; int i, j, n = 0; if (!leeq(M + 0x68, &s) || s < 0x10000) return 0; for (i = 0; i < 0x300 && n < m; i += 8) { if (!leeq(s + i, &x)) break; if ((d = texDe(x))) { for (j = 0; j < n && t[j] != d; j++); if (j == n) t[n++] = d; } } return n; }
/* After loading a place again the game may have thrown away a material, ours included, and put something else there. Nothing is used without looking first */
static int sanoM(Q M) { Q v, a, x; return M > 0x10000 && leeq(M, &v) && v == VT_MATERIAL && leeq(M + 0x18, &a) && a > 0x10000 && a < 0x7fffffffffffull && leeq(a, &x) && leeq(a + 8, &x); }
static int viva(struct Roja *r) { Q a, b; return r->nuevo && sanoM(r->nuevo) && leeq(r->nuevo + 0x18, &a) && a == r->h18 && leeq(r->nuevo + 0x20, &b) && b == (Q)&r->as_; } /* the mark is ours: nobody else points there */
static int hojasBien(struct Roja *r) { Q t[8], v; int j, n; if (!sanoM(r->M) || datosDe(r->asa) != r->M) return 0; n = hojaDe(r->M, t, 8); if (n != r->n) return 0; for (j = 0; j < n; j++) if (t[j] != r->tex[j] || !leeq(t[j], &v) || v != VT_TEXTURA) return 0; return 1; }
static void repasaRojas(void) { int i; for (i = 0; i < nRJ; i++) { struct Roja *r = &RJ[i]; if (r->fase != 4 || viva(r)) continue; if (hojasBien(r)) { r->am.p = r->M; r->nuevo = 0; InterlockedExchange(&r->fase, 3); nota("Red blades: the red material was gone, making it again"); } else { r->nuevo = 0; r->asa = 0; if (sanoM(r->M)) r->am.p = r->M; InterlockedExchange(&r->fase, 10); nota("Red blades: material no longer there, let go"); } } }
/* Everything the red copy leans on, from the material to the picture on the card. The game may put its own sheet back in any of these steps (crouching, hiding, streaming); what is not ours is put right, and it says which */
static int cadena(struct Roja *r) { int j, mal = 0; if (r->fase != 4) return 0; for (j = 0; j < r->n; j++) if (r->srv[j]) { if (r->at[j].p != (Q)r->txt[j]) { r->at[j].p = (Q)r->txt[j]; mal |= 1; } if (*(Q *)(r->txt[j] + 0xa0) != (Q)r->g[j]) { *(Q *)(r->txt[j] + 0xa0) = (Q)r->g[j]; mal |= 2; } if (*(void **)(r->g[j] + 0x90) != r->srv[j]) { *(void **)(r->g[j] + 0x90) = r->srv[j]; mal |= 4; } }
  { int i, k = 0; Q d; for (i = 0x10; i < 0x68; i += 8) { Q h = *(Q *)(r->ser + i); for (j = 0; j < r->n; j++) { if (h == (Q)&r->at[j]) k++; else if (r->srv[j] && (d = texDe(h)) && d == r->tex[j]) { *(Q *)(r->ser + i) = (Q)&r->at[j]; mal |= 8; k++; } } } if (!k) mal |= 16; } if (r->as_.p != (Q)r->ser) { r->as_.p = (Q)r->ser; mal |= 32; } if (viva(r) && r->am.p != r->nuevo) { r->am.p = r->nuevo; mal |= 64; } return mal; }
static volatile ULONGLONG rojaMueve; static int rojaPaso; /* he has just crouched, got up, or gone in or out of hiding */
static struct Roja *asaMia(Q h) { int i; for (i = 0; i < nRJ; i++) if (h == (Q)&RJ[i].am) return &RJ[i]; return NULL; }
/* every material of the weapon, before touching it */
static int armaSana(Q e) { Q p[4], i, l; int z, k, n, np = piezas(e, p, 4); for (z = 0; z < np; z++) { if (!leeq(p[z] + 0x20, &i) || !i) continue; n = *(unsigned short *)(i + 0x42); if (!n) continue; if (n > 64 || !leeq(i + 0x38, &l) || l < 0x10000) return 0; for (k = 0; k < n; k++) { Tela q; SIZE_T g; if (!ReadProcessMemory(GetCurrentProcess(), (void *)((Tela *)l + k), &q, sizeof q, &g) || !q.hueco || !q.tela) return 0; if (!sanoM(datosDe(q.hueco))) return 0; if (!sanoM(datosDe(q.tela))) { struct Roja *r = asaMia(q.tela); if (!r) return 0; r->am.p = datosDe(q.hueco); /* ours, and what it showed is gone: the one of the game in its place */ } } } return np > 0; }
/* game side: the copy of the material, once its red sheets are ready */
static int copiaMat(struct Roja *r) { Q M2, s, x, d; int i, j, k = 0; ((void (*)(B, int))D(48))(1, 0); M2 = ((Q (*)(Q, Q, int))(*(Q **)r->M)[3])(r->M, 0, 1); ((void (*)(void))D(51))(); if (!M2 || !leeq(M2, &x) || x != VT_MATERIAL || !leeq(M2 + 0x68, &s) || s < 0x10000) return 0;
  for (j = 0; j < r->n; j++) if (r->srv[j]) { Q g; if (!leeq(r->tex[j] + 0xa0, &g) || g < 0x10000) return 0; memcpy(r->txt[j], (void *)r->tex[j], 0xa0); memcpy(r->g[j], (void *)g, 0x100); *(void **)(r->g[j] + 0x90) = r->srv[j]; *(Q *)(r->txt[j] + 0xa0) = (Q)r->g[j]; r->at[j].p = (Q)r->txt[j]; r->at[j].debil = 1 << 20; r->at[j].fuerte = 0x80100000u; r->at[j].id = 0; }
  { Q ts; if (leeq(r->M + 0x20, &x) && x > 0x10000 && leeq(x, &ts) && ts > 0x10000) { memcpy(r->ser, (void *)ts, 0x78); for (i = 0x10; i < 0x68; i += 8) if ((d = texDe(*(Q *)(r->ser + i)))) for (j = 0; j < r->n; j++) if (r->tex[j] == d && r->srv[j]) { *(Q *)(r->ser + i) = (Q)&r->at[j]; k++; } r->as_.p = (Q)r->ser; r->as_.debil = 1 << 20; r->as_.fuerte = 0x80100000u; *(Q *)(M2 + 0x20) = (Q)&r->as_; nota("  %d places in its set", k); } }
  nota("  %d places look at the red sheet", k); if (!k) return 0; r->nuevo = M2; leeq(M2 + 0x18, &r->h18); r->am.p = M2; r->am.debil = 1 << 20; r->am.fuerte = 0x80100000u; r->am.id = 0; return 1; }
static void sujeta(Q h) { if (h > 0x10000) InterlockedIncrement((LONG *)(h + 0xc)); } /* kept loaded for good: the copy looks at the same things */
static struct Roja *rojaDe(Q h, Q M) { int i, k, n; Q x, ts, s; struct Roja *r; for (i = 0; i < nRJ; i++) if (RJ[i].asa == h) { if (RJ[i].M == M) return &RJ[i]; } if (!sanoM(M)) return 0; if (nRJ == 24) return 0; r = &RJ[nRJ]; memset(r, 0, sizeof *r); r->M = M; r->asa = h; r->n = hojaDe(M, r->tex, 8); if (!r->n) return NULL; r->fase = 1;
  if (r->n) { sujeta(h); if (leeq(M + 0x18, &x)) sujeta(x); if (leeq(M + 0x20, &x) && x > 0x10000) { sujeta(x); if (leeq(x, &ts) && ts) for (k = 0x10; k < 0x68; k += 8) if (leeq(ts + k, &x) && texDe(x)) sujeta(x); } if (leeq(M + 0x68, &s)) for (n = 0; n < 0x300; n += 8) if (leeq(s + n, &x) && texDe(x)) sujeta(x); } InterlockedIncrement(&nRJ); return r; }
static int esMia(Q M) { int i; for (i = 0; i < nRJ; i++) if (RJ[i].nuevo == M && M) return 1; return 0; }
/* one weapon of his: every material of it goes to its red copy, or back */
static void tineArma(Q e, int si, int otra) { Q p[4], i, m, b, l, h, M, v; int k, z, t, np; if (!armaSana(e)) { static ULONGLONG ta; ULONGLONG ah = GetTickCount64(); if (ah - ta > 5000) { ta = ah; nota("Red blades: this weapon is not ready, waiting"); } return; } np = piezas(e, p, 4); for (z = 0; z < np; z++) { if (!leeq(p[z] + 0x20, &i) || !i || !leeq(i + 0x28, &m) || !m || !leeq(m + 0x48, &b) || !b) continue; t = *(unsigned short *)(m + 0x52); if (t < 1 || t > 8) continue; Q tel[8] = { 0 }; int hay = 0, sigue_ = 0, n = *(unsigned short *)(i + 0x42);
    if (!leeq(i + 0x38, &l) || (n && (n != t || l < 0x10000))) continue; for (k = 0; k < t; k++) { h = n == t && l ? ((Tela *)l)[k].tela : ((Q *)b)[k]; { struct Roja *r = asaMia(h); if (r && !viva(r)) h = ((Q *)b)[k]; } if (!(M = datosDe(h)) || !leeq(M, &v) || v != VT_MATERIAL) continue; if (si) { struct Roja *r; if (esMia(M)) { sigue_++; continue; } if (!(r = rojaDe(h, M))) continue; if (InterlockedCompareExchange(&r->fase, 2, 3) == 3) InterlockedExchange(&r->fase, hojasBien(r) && copiaMat(r) ? 4 : 9); if (r->fase == 4 && viva(r)) { tel[k] = (Q)&r->am; hay++; } } else if (esMia(M) && sanoM(datosDe(((Q *)b)[k]))) { tel[k] = ((Q *)b)[k]; hay++; } }
    if (!hay && !(otra && sigue_)) continue; { volatile int *mh = miHilo(); int era = mh ? *mh : 0, q_; if (mh) *mh = 1; q_ = rehace(e, 0); /* taken off the list of what is drawn while it changes */
    if (!n) { Q al; leeq(D(128), &al); ((void (*)(Q, int, Q))D(42))(i + 0x38, t, al); if (leeq(i + 0x38, &l) && l && *(unsigned short *)(i + 0x42) == t) for (k = 0; k < t; k++) { Tela *q = (Tela *)l + k; Q o = ((Q *)b)[k], w = tel[k] ? tel[k] : o; q->dueno = i; InterlockedIncrement((LONG *)(o + 8)); InterlockedDecrement((LONG *)(q->hueco + 8)); q->hueco = o; InterlockedIncrement((LONG *)(w + 0xc)); InterlockedDecrement((LONG *)(q->tela + 0xc)); q->tela = w; } }
    else if (n == t) for (k = 0; k < t; k++) if (tel[k]) { Tela *q = (Tela *)l + k; InterlockedIncrement((LONG *)(tel[k] + 0xc)); InterlockedDecrement((LONG *)(q->tela + 0xc)); q->tela = tel[k]; }
    *(int *)(i + 0x30) &= ~2; ((void (*)(Q))(*(Q **)i)[0xc8 / 8])(i); if (q_) rehace(e, 1); if (mh) *mh = era; } if (hay) nota("Red blades: %d of %d materials %s", hay, t, si ? "red" : "back"); } }
static void cuidaRojas(Q c) { static ULONGLONG tl; static int ya; static const int G[4] = { 1, 2, 3, 6 }; ULONGLONG t = GetTickCount64(); Q hu, inv, q, l, h, e, v; int g, k; int rojas = quiero[T_ROJA] != 0; if ((!rojas && !ya) || !entero(c)) return;
  /* Restore originals for scripted scenes and resume after streaming. */
  static ULONGLONG resumeAt;
  static ULONGLONG checkAt;
  if (t >= checkAt) {
    checkAt = t + 80;
    if (cine(0) > 0) resumeAt = t + 1200;
  }
  /* Do not wait for the normal equipment poll when a scene starts. */
  if (t < resumeAt && !ya) return;
  /* after each change of posture: at once, and again when the movement is over */
  int otra = 0; { static ULONGLONG de; static const int P[3] = { 60, 450, 1300 }; if (de != rojaMueve) { de = rojaMueve; rojaPaso = 0; } if (rojas && de && rojaPaso < 3 && t - de >= (ULONGLONG)P[rojaPaso]) { rojaPaso++; otra = 1; } }
  if (t >= resumeAt && t - tl < 250 && !otra) return;
  tl = t;
  if (t < resumeAt) rojas = 0; if (!(inv = inventario(c, &hu))) return; ya = rojas; repasaRojas(); if (rojas) { int i, m; for (i = 0; i < nRJ; i++) if ((m = cadena(&RJ[i]))) { static int di; if (di < 60) { di++; nota("Red blades: the game had changed %x of its sheet, put right", m); } otra = 1; } }
  for (g = 0; g < 4; g++) { q = inv + 0x160 + G[g] * 0x20; if (!leeq(q, &l) || l < 0x10000) continue; for (k = 0; k < *(int *)(q + 0x10) && k < 4; k++) if (leeq(l + k * 0x20 + 0x10, &h) && h > 0x10000 && (e = datosDe(h)) && leeq(e, &v) && v == VT_COSA) tineArma(e, rojas, otra); } }
