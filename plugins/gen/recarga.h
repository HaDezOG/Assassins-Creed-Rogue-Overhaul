/* Loading the pistols faster. MIT License.
 * The button that loads (LB / L1) was pressed: for a moment his animations run faster, with the game's own function, the one that is also used for running crouched. His steps on the ground don't get longer with it.
 * The game doesn't say when the loading ends, so it lasts what a slow one would take at that speed, and it ends before if he does something else with his hands. */
#define CARGA_MS 8000
static volatile LONG cargaV = 2; static const float CARGA_F[4] = { 1, 1.5f, 2, 3 }; static volatile ULONGLONG tAccion; /* a button for something else: hit, jump, take, let go, shoot */
static ULONGLONG cargaDe; static int cargaMas; /* pressed again while it was going on */ static volatile LONG cargando;
/* The arms load on layer 1 while he walks and on layer 0 when he stands still. With the stick pushed layer 0 are his steps, and those are left alone. It comes in and goes out little by little, without a jump */
static void cargaPon(Q h, float f, int anda) { Q o, g; int k; if (!leeq(h - 0x1f0 + 0x1e8, &o) || !o || !(g = ((Q (*)(Q))agaF[0])(o))) return; for (k = anda; k < 2; k++) if (fabsf(((float (*)(Q, int, int))agaF[2])(g, k, 0) - f) > .004f) ((void (*)(Q, float, int, int, int))agaF[1])(g, f, k, 0, 0); }
/* puede: on his feet or hanging, in the world, no scene, no helm. Returns 1 while it lasts */
static int cargaSigue(Q h, int puede, ULONGLONG t) { static ULONGLONG visto, tl; static Q hh; static int dice; ULONGLONG p = tL1; float f = CARGA_F[cargaV & 3]; const char *por = 0; int k; Q o, g;
  if (p && p != visto) { visto = p; if (puede && f > 1 && h && t - p < 500 && agaF[0] && agaF[1] && agaF[2]) { if (!cargaDe) nota("Loading: faster, x%.1f", f); cargaMas = cargaDe != 0; cargaDe = p; hh = h; tl = 0; } }
  if (!cargaDe) return 0;
  if (!puede || h != hh) por = "not the moment"; else if (tAccion > cargaDe + 150) por = "another button"; else if (tApunta > cargaDe + 400) por = "aiming"; else if (f <= 1) por = "turned off"; else if (t - cargaDe > CARGA_MS / f) por = "time";
  if (por) { nota("Loading: normal again after %d ms (%s)", (int)(t - cargaDe), por); cargaDe = 0; if (h && h == hh) agaPonVel(h, 1); cargando = 0; return 0; }
  if (dice < 60 && t - tl > 400 && leeq(h - 0x1f0 + 0x1e8, &o) && o && (g = ((Q (*)(Q))agaF[0])(o))) { float v[2]; tl = t; dice++; for (k = 0; k < 2; k++) v[k] = ((float (*)(Q, int, int))agaF[2])(g, k, 0); nota("Loading: +%d ms, layers were x%.2f x%.2f", (int)(t - cargaDe), v[0], v[1]); }
  { float r = (t - cargaDe) / 160.f, q = (cargaDe + CARGA_MS / f - t) / 220.f; if (cargaMas) r = 1; if (q < r) r = q; if (r > 1) r = 1; if (r < 0) r = 0; cargaPon(h, 1 + (f - 1) * r, t - agaPalanca < 200); } cargando = 1; return 1; }
