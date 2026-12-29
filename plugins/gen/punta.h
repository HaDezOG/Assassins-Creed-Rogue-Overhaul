/* Up on a point: a rail, a post, the tip of a beam, the edge of a crate. MIT License.
 * The game knows it (state 85 of its table, 86 while he turns there, 97 and 95 while he steps up), and there the crouch button climbs down. By the ground alone a wide rail looked like the floor, so the mod crouched him instead: 25 times of 140, seen in
 * the logs of 29 December 2026. Here the button is the game's from the moment he steps up. A tap while he is still settling is ignored by the game, so it is kept and pressed again for him, twice at most. */
enum { PU_NO, PU_SUBE, PU_ESTA };
static int puDe(int e85, int e86, int e95, int e97) { return e85 || e86 ? PU_ESTA : e95 || e97 ? PU_SUBE : PU_NO; }
static Q poTabla; static int puLee(void) { static volatile DWORD tl; static volatile int u; DWORD t = GetTickCount(); Q o; B v[13]; SIZE_T r = 0; if (t - tl < 8) return u; tl = t; if (!poTabla || !leeq(poTabla, &o) || !o || !ReadProcessMemory(GetCurrentProcess(), (void *)(o + 0x108 + 85), v, 13, &r) || r != 13) return u = PU_NO; return u = puDe(v[0], v[1], v[10], v[12]); }
#define PU_ESPERA 380
#define PU_PULSO 90
static struct { const void *de; int abajo, veces, limpio; DWORD t, tp; } pu; static volatile LONG puOtra, puBien, puMal; static volatile DWORD puMs; /* for the log, written from the thread of the game */
/* punta: where he is. baja: the button now. otro: another button, or a fight. Returns -1 when this is not his business, 0 as it is, 3 pressed for him */
/* de: which controller, they are asked one after another. ya: the button was down before he got there, so it isn't for this */
static int puBoton(const void *de, int punta, int ya, int baja, int otro, DWORD t) {
  if (pu.de && pu.de != de) return -1; if (baja < 0) { memset(&pu, 0, sizeof pu); return -1; } if (!pu.abajo && !pu.tp) { pu.de = 0; if (!punta || !baja || ya) return -1; pu.de = de; }
  if (pu.tp && !punta) { puMs = t - pu.tp; InterlockedIncrement(&puBien); pu.tp = 0; } /* he is on his way down */
  if (baja) { if (!pu.abajo) { pu.abajo = 1; pu.t = t; pu.veces = 0; pu.tp = 0; pu.limpio = !otro; } if (otro) pu.limpio = 0; return 0; }
  if (pu.abajo) { pu.abajo = 0; if (pu.limpio && punta && t - pu.t < 300) { pu.tp = pu.t; } return 0; }
  if (!pu.tp) return 0; if (otro) { pu.tp = 0; return 0; }
  { DWORD d = t - pu.tp; int k = d / PU_ESPERA; if (k > 2) { pu.tp = 0; InterlockedIncrement(&puMal); return 0; } if (k > pu.veces) { pu.veces = k; InterlockedIncrement(&puOtra); } return k && d - k * PU_ESPERA < PU_PULSO ? 3 : 0; } }
static void puCuenta(void) { static LONG a, b, m; if (a != puOtra) { a = puOtra; nota("Point: the tap came too early for the game, pressed again"); } if (b != puBien) { b = puBien; nota("Point: he climbs down, %u ms after the tap", (unsigned)puMs); } if (m != puMal) { m = puMal; nota("Point: he doesn't climb down there"); } }
