/* Whistling while he hangs. MIT License.
 * The game has no whistle for that: the button there only lets go, and it doesn't accept the one of the bushes (tried on 29 December 2026). So this one is the mod's: a whistle made here, note by note, and the nearest
 * two soldiers who are calm come to where it came from, with the same order the hired men of the game are given. After a while, or if a fight starts, each one goes back to what he was doing. */
/* how far it is heard, and how many come. [Stance] WhistleRange changes it, from 10 to 80 */
static float reLejos = 45; static wchar_t ini[MAX_PATH];
#define RE_LEJOS reLejos
#define RE_MAX 4
#define RE_DURA 14000
static volatile LONG reclama; static struct { Q h; int modo, dura; ULONGLONG t; } RE[RE_MAX]; static volatile ULONGLONG reHay; /* somebody to call */
static void reSuena(void) { static B *w; static BOOL (WINAPI *f)(LPCSTR, HMODULE, DWORD); enum { R = 22050, N = R * 62 / 100 }; int i; if (!f) { char p[MAX_PATH]; HMODULE m; GetSystemDirectoryA(p, MAX_PATH - 20); strcat(p, "\\winmm.dll"); m = LoadLibraryA(p); f = m ? (void *)GetProcAddress(m, "PlaySoundA") : 0; if (!f) return; }
  if (!w && (w = calloc(1, 44 + N * 2))) { short *s = (short *)(w + 44); double a = 0; unsigned g = 7; memcpy(w, "RIFF", 4); *(int *)(w + 4) = 36 + N * 2; memcpy(w + 8, "WAVEfmt ", 8); *(int *)(w + 16) = 16; *(short *)(w + 20) = 1; *(short *)(w + 22) = 1; *(int *)(w + 24) = R; *(int *)(w + 28) = R * 2; *(short *)(w + 32) = 2; *(short *)(w + 34) = 16; memcpy(w + 36, "data", 4); *(int *)(w + 40) = N * 2;
    for (i = 0; i < N; i++) { double t = (double)i / R, hz, e; if (t < .2) { hz = 1500 + 900 * t / .2; e = t < .03 ? t / .03 : t > .16 ? (.2 - t) / .04 : 1; } else if (t < .26) { hz = 2400; e = 0; } else { double q = (t - .26) / .36; hz = 2350 - 750 * q + 25 * sin(t * 38); e = q < .1 ? q / .1 : q > .7 ? (1 - q) / .3 : 1; } a += 6.283185307 * hz / R; g = g * 1103515245u + 12345; s[i] = (short)(e * (5200 * sin(a) + 500 * sin(2 * a) + (int)(g >> 22) % 500 - 250)); } }
  if (w) f((LPCSTR)w, 0, 4 | 1 | 2); } /* from memory, without waiting, nothing by default */
static Q reNavega(Q ac) { Q x = ((Q (*)(Q))D(22))(ac), nv = 0; return x && leeq(x + 0xe8, &nv) ? nv : 0; }
static void reDeja(int i, const char *por) { Q e = datosDe(RE[i].h), ac, nv; if (RE[i].h && e && (ac = actor(e)) && !CAIDO(e) && !combate(e) && (nv = reNavega(ac))) { Q *v = *(Q **)nv; if (RE[i].modo != 1) ((B (*)(Q, int, int, int, int *))v[0x80 / 8])(nv, RE[i].modo, 0, 0, 0); } nota("Whistle: soldier %d goes back (%s)", i, por); RE[i].h = 0; }
/* Any whistle of the game: crouched, hanging or anywhere. The game tells the enemies around by itself, and it often moves nobody outside a hiding place. So who was calm and near is written down, a moment is left for the game,
 * and if fewer than two are coming, the nearest ones are sent to where he whistled. Nobody is taken out of a fight. They go back when they have had a look, when he leaves that place or after a while. */
#define RE_CUANTOS RE_MAX
#define RE_SITIO 4.f
#define RE_FUERA 7.f
static V4 rePunto; static ULONGLONG reOido, reFin, reLlego[RE_MAX]; static struct { Q h; float d; } reC[16]; static int reN, reVan, reSolos;
/* how many to send: the ones that are missing up to two, of those who are still where they were */
static int reFaltan(int solos, int quietos) { int k = RE_CUANTOS - solos; return k < 0 ? 0 : k > quietos ? quietos : k; }
static int reManda(Q c, Q e, float d, ULONGLONG t) { Q ac = actor(e), h = 0, nv; int i, r; for (i = 0; i < RE_MAX; i++) if (RE[i].h && datosDe(RE[i].h) == e) { RE[i].t = t; return 1; } for (i = 0; i < RE_MAX && RE[i].h; i++); if (i == RE_MAX || !ac || !leeq(e + 0x108, &h) || !h || !(nv = reNavega(ac))) return 0;
  RE[i].modo = ((int (*)(Q))(*(Q **)nv)[0xf8 / 8])(nv); RE[i].h = h; RE[i].t = t; RE[i].dura = RE_DURA + (int)(d * 700); reLlego[i] = 0; r = ve(ac, c, 0, d > 18 ? 4 : 2, 2); /* from far away, jogging */ nota("Whistle: soldier %d, %.0f m away, comes to have a look (%d, was %d)", i, d, r, RE[i].modo); return 1; }
static void reAtrae(Q c, ULONGLONG t) { static ULONGLONG visto; int i, j, n; Q v[32]; V4 y = donde(c);
  for (i = 0; i < RE_MAX; i++) if (RE[i].h) { Q e = datosDe(RE[i].h); if (!e || CAIDO(e) || combate(e)) continue; if (lejos(y, rePunto) > RE_FUERA) { reDeja(i, "he left that place"); continue; } if (!reLlego[i] && lejos(donde(e), rePunto) < RE_SITIO) { reLlego[i] = t; nota("Whistle: soldier %d got there, %.1f s", i, (t - RE[i].t) / 1000.); } if (reLlego[i] && t - reLlego[i] > 4500) reDeja(i, "he had a look"); }
  if (siSono && siSono != visto) { visto = siSono; rePunto = y; reOido = t; reFin = 0; reN = 0; n = hostiles(c, RE_LEJOS, v, 32); for (i = 0; i < n && reN < 16; i++) { Q h; if (combate(v[i]) || gMia(v[i]) || fabsf(donde(v[i]).z - y.z) > 12 || !leeq(v[i] + 0x108, &h) || !h) continue; reC[reN].h = h; reC[reN++].d = lejos(donde(v[i]), y); } nota("Whistle: %d enemies within %.0f m, %d of them calm", n, RE_LEJOS, reN); return; }
  if (reOido && t - reOido > 1500) { int q = 0; reOido = 0; reSolos = 0; for (i = 0; i < reN; i++) { Q e = datosDe(reC[i].h); if (!e || CAIDO(e) || combate(e)) { reC[i].h = 0; continue; } if (lejos(donde(e), rePunto) < reC[i].d - 1.2f) { reSolos++; continue; } q++; } if (peleando(c) || lejos(y, rePunto) > RE_FUERA) { if (reN) nota("Whistle: %d came by themselves, nobody sent (%s)", reSolos, peleando(c) ? "they are after him already" : "he left that place"); return; }
    reVan = 0; for (j = reFaltan(reSolos, q); j > 0; j--) { int m = -1; for (i = 0; i < reN; i++) if (reC[i].h) { Q e = datosDe(reC[i].h); if (e && lejos(donde(e), rePunto) >= reC[i].d - 1.2f && (m < 0 || reC[i].d < reC[m].d)) m = i; } if (m < 0) break; reVan += reManda(c, datosDe(reC[m].h), reC[m].d, t); reC[m].h = 0; }
    if (reN) { nota("Whistle: %d came by themselves, %d sent", reSolos, reVan); if (!reSolos && !reVan) nota("Whistle: nobody comes, with %d calm enemies near", reN); } } }
static void reSigue(Q c, ULONGLONG t) { static ULONGLONG tl; int i, j, n, k = 0; Q v[16]; V4 yo_;
  for (i = 0; i < RE_MAX; i++) if (RE[i].h) { Q e = datosDe(RE[i].h); if (!e || CAIDO(e)) { RE[i].h = 0; continue; } if (combate(e)) { RE[i].h = 0; nota("Whistle: soldier %d saw him", i); } else if (t - RE[i].t > (ULONGLONG)(RE[i].dura ? RE[i].dura : RE_DURA)) reDeja(i, "time"); }
  if (poAhora == PO_COLGADO && t - tl > 400) { tl = t; yo_ = donde(c); n = hostiles(c, RE_LEJOS, v, 16); for (i = 0; i < n; i++) if (!combate(v[i]) && !gMia(v[i]) && fabsf(donde(v[i]).z - yo_.z) < 7) { reHay = t; break; } }
  if (InterlockedExchange(&prHaz, 0)) { nota("Test: whistle standing, asked %d", siHaz(c)); }
  reAtrae(c, t);
  if (!InterlockedExchange(&reclama, 0)) return; if (peleando(c) || poAhora != PO_COLGADO) { nota("Whistle hanging: not now"); return; } if (siHaz(c)) { nota("Whistle hanging: asked"); return; } /* the old way, when the one of the game was not found */ reSuena(); yo_ = donde(c); n = hostiles(c, RE_LEJOS, v, 16);
  for (j = 0; j < 2; j++) { int m = -1; float dm = 1e9f; for (i = 0; i < n; i++) if (v[i]) { float d = lejos(donde(v[i]), yo_); if (!combate(v[i]) && !gMia(v[i]) && fabsf(donde(v[i]).z - yo_.z) < 7 && d < dm) { dm = d; m = i; } } if (m < 0) break;
    { Q e = v[m], ac = actor(e), h = 0, nv; int r; v[m] = 0; for (i = 0; i < RE_MAX && !(RE[i].h && datosDe(RE[i].h) == e); i++); if (i < RE_MAX) { RE[i].t = t; k++; continue; } for (i = 0; i < RE_MAX && RE[i].h; i++); if (i == RE_MAX || !ac || !leeq(e + 0x108, &h) || !h || !(nv = reNavega(ac))) continue; RE[i].modo = ((int (*)(Q))(*(Q **)nv)[0xf8 / 8])(nv); RE[i].h = h; RE[i].t = t; RE[i].dura = 0; r = ve(ac, c, 0, 2, 2); nota("Whistle hanging: soldier %d at %.0f m comes (%d, was %d)", i, dm, r, RE[i].modo); k++; } }
  nota("Whistle hanging: heard by %d", k); }
