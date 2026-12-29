/* Climbing anything. MIT License.
 * The game only holds on to edges that were marked when the map was made, so a bare rock or a wall over the water stops him. Here, when he runs (free run held) against something for a moment and the game does nothing with it, he is taken up along it,
 * at the pace of a climb, at a hand from the wall. The moment the game finds an edge of its own it takes over; at the top he is left standing. There is no limit of height. Letting go of the free run button drops him, and he isn't hurt.
 * Only the world is asked, with the same rays the game uses. mundo: is there something from a, that way, that near? */
typedef int (*TrRayo)(V4 a, V4 d, float dist, V4 *da); enum { TR_NADA, TR_SUBE, TR_ARRIBA, TR_JUEGO, TR_SUELTA };
#define TR_PASO 2.4f
#define TR_PEGADO .45f
static struct { int on, era2; ULONGLONG t, t0, quieto, tm; V4 p, m, d; float z0, fuera; } tr; static volatile ULONGLONG trCorre, trAnda; /* free run held */
static V4 trGira(V4 d, float a) { V4 r = { d.x * cosf(a) - d.y * sinf(a), d.x * sinf(a) + d.y * cosf(a), 0, 0 }; return r; }
/* the wall in front, the nearest of three looks */
static int trPared(TrRayo f, V4 p, V4 d, float alto, float dist, V4 *dir, V4 *hit) { static const float A[3] = { 0, .5f, -.5f }; int i, si = 0; float m = 1e9f; V4 a = p; a.z += alto; for (i = 0; i < 3; i++) { V4 q = trGira(d, A[i]), h; float l; if (!f(a, q, dist, &h)) continue; l = sqrtf((h.x - a.x) * (h.x - a.x) + (h.y - a.y) * (h.y - a.y)); if (l < m - (i ? .15f : 0)) { m = l; *dir = q; *hit = h; si = 1; } } return si; }
/* standing room on top, a step beyond the edge */
static int trCima(TrRayo f, V4 p, V4 d, V4 *da) { static const float L[3] = { .6f, .9f, 1.3f }; V4 abajo = { 0, 0, -1, 0 }, arriba = { 0, 0, 1, 0 }; int i; for (i = 0; i < 3; i++) { V4 a = p, g, x; a.x += d.x * L[i]; a.y += d.y * L[i]; a.z += 1.9f; if (!f(a, abajo, 1.95f, &g) || g.z < p.z - .02f) continue; g.w = p.w; x = g; x.z += .3f; if (f(x, arriba, 1.5f, &x)) continue; g.z += .05f; *da = g; return 1; } return 0; }
/* p: where he is. mira: where he looks. pide: free run and stick. agarra: free run alone. puede: nothing against it. dos: the game holds him itself. espera: how long against it before helping */
static int trTic(TrRayo f, V4 p, V4 mira, int pide, int agarra, int puede, int dos, int espera, ULONGLONG t, V4 *da) { float dt; V4 h, a, dir, arriba = { 0, 0, 1, 0 };
  if (!tr.on) { if (!puede || !pide) { tr.quieto = 0; return TR_NADA; } if (!tr.quieto || t - tr.t > 400) { tr.quieto = tr.tm = t; tr.m = p; tr.t = t; return TR_NADA; } tr.t = t;
    { float x = p.x - tr.m.x, y = p.y - tr.m.y, z = p.z - tr.m.z; if (x * x + y * y > .09f || z > .2f || z < -.2f) { tr.quieto = t; tr.m = p; return TR_NADA; } } if ((int)(t - tr.quieto) < espera) return TR_NADA;
    if (!trPared(f, p, mira, .9f, 1.2f, &dir, &h) && !trPared(f, p, mira, .3f, 1.2f, &dir, &h)) { tr.quieto = t; return TR_NADA; }
    tr.on = 1; tr.fuera = 0; tr.d = dir; tr.p = p; tr.t = tr.t0 = t; tr.era2 = dos; tr.z0 = p.z; *da = p; return TR_SUBE; }
  if (!agarra || !puede) { tr.on = 0; tr.quieto = 0; return TR_SUELTA; } if (!dos) tr.era2 = 0; else if (!tr.era2 && t - tr.t0 > 150) { tr.on = 0; tr.quieto = 0; return TR_JUEGO; }
  dt = (t - tr.t) / 1000.f; tr.t = t; if (dt > .05f) dt = .05f; { float x = p.x - tr.p.x, y = p.y - tr.p.y, z = p.z - tr.p.z; if (x * x + y * y + z * z > 9) { tr.on = 0; tr.quieto = 0; return TR_SUELTA; } } /* something else moved him: a scene, a trip */
  a = tr.p; if (pide) { V4 c = a; c.z += 1.3f; if (!f(c, arriba, .65f, &h)) a.z += TR_PASO * dt; else { /* something over his head: a bit outwards, if there it is clear */ int i; for (i = 1; i <= 3; i++) { V4 q = c; q.x -= tr.d.x * i * .3f; q.y -= tr.d.y * i * .3f; if (!f(q, arriba, .65f, &h)) { if (tr.fuera < .9f) tr.fuera += 1.5f * dt; break; } } } }
  { static const float ALTO[4] = { .1f, .9f, 1.6f, -.6f }; float m = 1e9f, l[4]; int i, cual = -1; V4 dd[4], hh[4]; for (i = 0; i < 4; i++) { l[i] = 1e9f; if (i == 3 && cual >= 0) break; if (trPared(f, a, tr.d, ALTO[i], 1.5f, &dd[i], &hh[i])) { l[i] = sqrtf((hh[i].x - a.x) * (hh[i].x - a.x) + (hh[i].y - a.y) * (hh[i].y - a.y)); if (l[i] < m) { m = l[i]; cual = i; } } }
    /* the chest is past the edge and the feet aren't: a ledge, and he stands on it if there is room */
    if (pide && l[1] > m + .5f && trCima(f, a, tr.d, &h)) { *da = h; tr.on = 0; tr.quieto = 0; return TR_ARRIBA; }
    if (cual < 0) { tr.on = 0; tr.quieto = 0; return TR_SUELTA; } /* nothing to hold on to */
    if (cual != 3) { float x, y, n, k = 3 * dt, g; if (cual == 2) tr.fuera = 0; dir = dd[cual]; h = hh[cual]; x = h.x - dir.x * (TR_PEGADO + tr.fuera) - a.x; y = h.y - dir.y * (TR_PEGADO + tr.fuera) - a.y; n = sqrtf(x * x + y * y); if (n > k && n > 0) { x *= k / n; y *= k / n; } a.x += x; a.y += y; g = atan2f(dir.y, dir.x) - atan2f(tr.d.y, tr.d.x); if (g > 3.1416f) g -= 6.2832f; if (g < -3.1416f) g += 6.2832f; if (g > .02f) g = .02f; if (g < -.02f) g = -.02f; tr.d = trGira(tr.d, g); } }
  tr.p = a; *da = a; return TR_SUBE; }
static int vivo(void); static volatile LONG abierto; static Q trMundo; static int trRayo_(V4 a, V4 d, float dist, V4 *da) { return rayo(trMundo, a, d, dist, da); }
static int cine(int); static void trepaJuego(Q c, ULONGLONG t) { V4 p = donde(c), mira = { 0, 0, 0, 0 }, da; float *f = (float *)(c + 0x30), l; Q at = 0; B dos = 0; Q o; int r, corre = t - trCorre < 200, puede; static float z0; if (!leeq(c + 0x70, &trMundo) || !trMundo) return; mira.x = f[0]; mira.y = f[1]; l = sqrtf(mira.x * mira.x + mira.y * mira.y); if (l < .2f) return; mira.x /= l; mira.y /= l;
  if (poTabla && leeq(poTabla, &o) && o) { SIZE_T k; if (!ReadProcessMemory(GetCurrentProcess(), (void *)(o + 0x108 + 2), &dos, 1, &k)) dos = 0; } if (!leeq(c + 0x18, &at)) at = 0;
  puede = (tr.on || !at) && !agachado && !peleando(c) && cine(0) <= 0 && poAhora != PO_CAMAROTE && !poAlTimon && vivo() && !abierto; if (!tr.on) z0 = p.z;
  r = trTic(trRayo_, p, mira, corre && (t - agaPalanca < 200 || t - trAnda < 200), corre, puede, dos != 0, poAhora == PO_COLGADO || dos ? 700 : 450, t, &da); if (r == TR_NADA) return; tSalvo = t + 5000; /* the fall doesn't hurt */
  if (r == TR_SUBE || r == TR_ARRIBA) pon4(c, da); if (r == TR_SUBE && tr.t == tr.t0) nota("Climb: up a wall with no edges, from %s", poAhora == PO_AGUA ? "the water" : dos ? "an edge" : "the ground"); if (r != TR_SUBE) nota("Climb: %s, %.1f m up", r == TR_ARRIBA ? "on top" : r == TR_JUEGO ? "the game holds him now" : "let go", p.z - z0); }
