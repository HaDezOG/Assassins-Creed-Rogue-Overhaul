/* ---- How the Morrigan looks ---- Sails, figurehead and wheel, any of the ones the game made for her.
   The game puts her together from marks: each thing of its shop has one, and the builder of each part picks the row with the mark of what the player has. Here the things keep being the same ones, bought or
   not, and only the mark they carry is another: nothing is added to what he owns, nothing is saved, and what she can do doesn't change (the builders that look at these marks only choose cloth and wood).
   The things are checked one by one by their number before touching anything; if one doesn't match, this stays off */
#define BA_N 3
#define BA_MAX 20
static struct { Q lugar[BA_MAX], suya[BA_MAX]; int n; } ba[BA_N]; static Q baM; static int baEsta; /* 0 not seen yet, 1 ready, -1 something doesn't match */
static volatile LONG baK[BA_N], baPide /* 1: put her together again now */, baAviso /* what the menu has to say: 1 done, 2 he is on board, 3 she isn't here, 4 not recognised, 5 a fight or a scene */; static int baPuesto[BA_N], baPend; static ULONGLONG baT, baTierra;
#define BA_GESTOR ((Q (*)(void))D(137))
static int baPon(Q a, Q v) { SIZE_T r = 0; return WriteProcessMemory(GetCurrentProcess(), (void *)a, &v, 8, &r) && r == 8; }
static int u16de(Q a) { unsigned short v = 0; SIZE_T r = 0; return ReadProcessMemory(GetCurrentProcess(), (void *)a, &v, 2, &r) && r == 2 ? v : -1; }
/* where the mark of each thing is kept. The manager of the shop: +10 its groups; a group: +20 its things; a thing: +18 what it is, +20 its marks */
static int baLee(Q m) { Q l, c, s, e, h, id, a, v; int i, j, k, g, n, ng, q = 0; if (!leeq(m + 0x10, &l) || !l) return 0; ng = u16de(m + 0x1a); if (ng < 3 || ng > 64) return -1; memset(ba, 0, sizeof ba);
  for (i = 0; i < ng; i++) { if (!leeq(l + i * 8, &c) || !c || !leeq(c + 0x20, &s) || !s) continue; n = u16de(c + 0x2a); if (n < 2 || n > BA_MAX || !leeq(s, &e) || !e || !leeq(e + 0x18, &h) || !h || !leeq(h + 0x10, &id)) continue;
    for (g = 0; g < BA_N && LISTAS[3 + g].l[1].pj != id; g++); if (g == BA_N) continue; if (n != LISTAS[3 + g].n - 1 || ba[g].n) return -1;
    for (j = 0; j < n; j++) { if (!leeq(s + j * 8, &e) || !e || !leeq(e + 0x18, &h) || !h || !leeq(h + 0x10, &id) || !leeq(e + 0x20, &a) || !a || u16de(e + 0x2a) != 1 || !leeq(a, &v) || v < 0x10000) return -1;
      for (k = 1; k <= n && LISTAS[3 + g].l[k].pj != id; k++); if (k > n || ba[g].lugar[k - 1]) return -1; ba[g].lugar[k - 1] = a; ba[g].suya[k - 1] = v; }
    for (j = 0; j < n; j++) for (k = 0; k < j; k++) if (ba[g].suya[j] == ba[g].suya[k] || ba[g].lugar[j] == ba[g].lugar[k]) return -1; /* each one its own */ ba[g].n = n; q++; }
  return q == BA_N ? 1 : -1; }
static void baMarca(void) { int g, j; for (g = 0; g < BA_N; g++) { int k = (int)baK[g]; Q v; if (k < 0 || k > ba[g].n) k = 0; if (k == baPuesto[g]) continue;
  for (j = 0; j < ba[g].n; j++) if (!leeq(ba[g].lugar[j], &v) || (v != ba[g].suya[j] && v != (baPuesto[g] ? ba[g].suya[baPuesto[g] - 1] : 0))) { baEsta = -1; nota("Ship: a mark is not the one that was there, left alone (%d.%d)", g, j); return; }
  for (j = 0; j < ba[g].n; j++) if (!baPon(ba[g].lugar[j], k ? ba[g].suya[k - 1] : ba[g].suya[j])) { baEsta = -1; nota("Ship: could not be written (%d.%d)", g, j); return; } baPuesto[g] = k; nota("Ship: %s %d", g == 0 ? "sails" : g == 1 ? "figurehead" : "wheel", k); } }
/* from the very start, before she is put together for the first time. Only reading, and eight bytes for each thing */
static void baMira(ULONGLONG t) { Q m; if (t - baT < 500 || baEsta < 0 || !buscado || !VALE(137)) return; baT = t; m = BA_GESTOR(); if (!m) return;
  if (m != baM) { int r = baLee(m); if (!r) return; baM = m; memset(baPuesto, 0, sizeof baPuesto); baEsta = r; nota(r > 0 ? "Ship: %d sails, %d figureheads and %d wheels known" : "Ship: the shop of this version is another one, her look is left alone", ba[0].n, ba[1].n, ba[2].n); if (r < 0) return; } baMarca(); }
/* what she was put together with the last time, to tell apart what is chosen and what is seen. Crew included */
static volatile LONG crK; static volatile LONG baVisto[BA_N + 1] = { -1, -1, -1, -1 }; static Q baBarco; static volatile ULONGLONG baElegido; /* when something was chosen: she is remade once he stops */ static volatile int baConMision; /* he already said yes once to remaking her with a mission on */
static void baNueva(Q c) { Q b = barco(c); int g; if (!b) { baBarco = 0; return; } if (b == baBarco) return; baBarco = b; for (g = 0; g < BA_N; g++) InterlockedExchange(&baVisto[g], baPuesto[g]); InterlockedExchange(&baVisto[BA_N], crK); nota("Ship: here, made with sails %d, figurehead %d, wheel %d, crew %d", baPuesto[0], baPuesto[1], baPuesto[2], (int)crK); }
/* 1 on her, 2 chosen and not on her yet, 0 she isn't here */
static int baEstado(int g, int v) { return !baBarco || baVisto[g] < 0 ? 0 : baVisto[g] == v ? 1 : 2; }
/* her: made again where she is, the way the game does it after buying something for her. Not with him on board: the deck would go from under his feet */
static int baABordo(Q c) { Q a = 0; return ((Q (*)(Q))D(92))(objeto) != 0 || (leeq(c + 0x18, &a) && a); }
/* The game is only told about it: whoever keeps her decides. So she is watched, and it is called done when she is another one */
static ULONGLONG vcRehecho, baVig; static Q baAntes; static int baSeg;
static void baLlama(Q c, int otra) { static Q h; if (!leeq(c + 0x108, &h) || !h) return; ((void (*)(Q, Q *, B, B))D(136))(baM, &h, 1, otra); }
static void baVigila(Q c, ULONGLONG t) { Q b; if (!baVig) return; b = barco(c); if (b && b != baAntes) { nota("Ship: she is another one after %llu ms%s", t - baVig, baSeg ? ", the second way" : ""); baVig = 0; InterlockedExchange(&baAviso, 6); return; }
  if (!baSeg && t - baVig > 7000) { baSeg = 1; if (!baABordo(c) && calma()) { nota("Ship: still the same one after 7 s, asked the other way the game has"); baLlama(c, 1); } } else if (t - baVig > 16000) { nota("Ship: still the same one after 16 s"); baVig = 0; InterlockedExchange(&baAviso, 7); } }
static int baRehace(Q c) { static Q h; if (!VALE(136) || baEsta < 1) return 4; if (baABordo(c)) return 2; if (!calma()) return 5; buscaBarco(c, barco(c)); if (!hayBarco) return 3; if (!leeq(c + 0x108, &h) || !h) return 4; baMarca(); vcRehecho = GetTickCount64(); nota("Ship: asked to be put together again, at %.0f m", dBarco); baAntes = barco(c); baVig = vcRehecho; baSeg = 0; baLlama(c, 0); return 1; }
static void baSigue(Q c, ULONGLONG t) { int r; baVigila(c, t); baNueva(c); if (baElegido && t - baElegido > 1100) { baElegido = 0; InterlockedExchange(&baPide, 1); } if (!baABordo(c)) { if (!baTierra) baTierra = t; } else baTierra = 0;
  if (InterlockedExchange(&baPide, 0)) { if (baVig) return; /* one at a time */ r = baRehace(c); baPend = r == 2 || r == 5; InterlockedExchange(&baAviso, r); return; }
  if (baPend && baTierra && t - baTierra > 4000 && calma() && (!hayObj || baConMision)) { r = baRehace(c); if (r != 5) baPend = 0; } }
