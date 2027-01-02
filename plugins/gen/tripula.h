/* ---- Who sails with him ---- MIT License.
   The game has two crews made for her: the Templars and the Assassins of the beginning. The sailors are asked for with one mark, a rule of the game changes it for the mark of a crew, and that one brings its people.
   Here only the second mark is another: the same number of men, in the same places, doing the same. The rules are resources that are always there, found by their number; nothing is written unless both are as they should.
   A rule: +18 its changes, 20 bytes each, +22 how many. A change: +8 the mark it looks for, +10 the ones it puts, +1a how many */
#define CR_TEMPLA 0x110eabfba0ull
#define CR_ASES 0x15a4f3bc3bull
static volatile LONG crK /* 0 as the game, 1 Templars, 2 Assassins, 3 some of each */; static Q crLugar[2], crSuya[2]; static int crEsta, crPuesto;
static int crRegla(Q id, int n, Q *dos, Q *de) { Q o = datosDe(F_FUERTE(TABLA, id, 0)), l, a; int i; if (!o) return 0; if (u16de(o + 0x22) != n || !leeq(o + 0x18, &l) || !l) return -1; for (i = 0; i < n; i++) { Q p = l + i * 0x20; if (u16de(p + 0x1a) != 2 || !leeq(p + 8, &de[i]) || de[i] < 0x10000 || !leeq(p + 0x10, &a) || !a || !leeq(a, &dos[i * 2]) || !leeq(a + 8, &dos[i * 2 + 1]) || dos[i * 2] < 0x10000 || dos[i * 2 + 1] < 0x10000) return -1; if (!i) crLugar[n == 1 ? 0 : 1] = a; } return 1; }
static void crMira(ULONGLONG t) { static ULONGLONG tt, tm; static int otra; int k = (int)crK, j, q; if (k < 0 || k > 3 || !EXPERI) k = 0; if (crEsta < 0 || (!k && !crPuesto) || !buscado || !VALE(50) || !VALE(130)) return;
  if (!crEsta) { Q a[2], b[4], da[2], db[2]; int r1, r2; if (t - tt < 500) return; tt = t; r1 = crRegla(CR_TEMPLA, 1, a, da); r2 = crRegla(CR_ASES, 2, b, db); if (!r1 || !r2) return; /* not loaded yet */
    /* the second mark says "one of his" and is the same in the three changes; the others are all different */
    if (r1 < 0 || r2 < 0 || a[1] != b[1] || a[1] != b[3] || a[0] == b[0] || a[0] == b[2] || b[0] == b[2] || a[0] == a[1] || da[0] == db[0] || da[0] == db[1]) { crEsta = -1; nota("Crew: the rules of this version are others, left alone"); return; } crSuya[0] = a[0]; crSuya[1] = b[0]; crEsta = 1; nota("Crew: both found"); }
  if (k == 3) { if (crPuesto == 3 && t - tm < 40) return; tm = t; otra = !otra; } else if (k == crPuesto) return;
  for (j = 0; j < 2; j++) { Q v; if (!leeq(crLugar[j], &v) || (v != crSuya[0] && v != crSuya[1])) { crEsta = -1; nota("Crew: a mark is not the one that was there, left alone"); return; } }
  for (j = 0; j < 2; j++) { q = k == 0 ? j : k == 1 ? 0 : k == 2 ? 1 : otra; if (!baPon(crLugar[j], crSuya[q])) { crEsta = -1; return; } } if (k != crPuesto) nota("Crew: %d", k); crPuesto = k; }
