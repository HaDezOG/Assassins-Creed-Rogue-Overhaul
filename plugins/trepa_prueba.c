/* Climbing, against walls made by hand: boxes, and rays that hit the nearest face */
#define main main_
#include "gen/trucos.c"
#undef main
#include <assert.h>
static struct { float x0,y0,z0,x1,y1,z1; } K[8]; static int nK;
static int mundo(V4 a, V4 d, float dist, V4 *da) { float m = dist; int i, si = 0; for (i = 0; i < nK; i++) { float lo = 0, hi = m; const float A[3] = { a.x, a.y, a.z }, D_[3] = { d.x, d.y, d.z }, L[3] = { K[i].x0, K[i].y0, K[i].z0 }, H[3] = { K[i].x1, K[i].y1, K[i].z1 }; int e, no = 0; for (e = 0; e < 3; e++) { if (fabsf(D_[e]) < 1e-6f) { if (A[e] < L[e] || A[e] > H[e]) no = 1; } else { float u = (L[e] - A[e]) / D_[e], v = (H[e] - A[e]) / D_[e]; if (u > v) { float w = u; u = v; v = w; } if (u > lo) lo = u; if (v < hi) hi = v; } } if (no || lo > hi || lo <= 0) continue; m = lo; si = 1; } if (si) { da->x = a.x + d.x * m; da->y = a.y + d.y * m; da->z = a.z + d.z * m; da->w = 1; } return si; }
static V4 P; static ULONGLONG T = 1000; static int fin;
static int dentroCaja(void) { int i; for (i = 0; i < nK; i++) if (P.x > K[i].x0 && P.x < K[i].x1 && P.y > K[i].y0 - .3f && P.y < K[i].y1 && P.z + .1f > K[i].z0 && P.z + .1f < K[i].z1) return 1; return 0; }
/* ms of trying. With no help he stays where he is, as against a bare wall */
static int anda(int ms, int pide, int agarra, int puede, int dos) { int i, r = 0, n = 0; V4 q, mira = { 0, 1, 0, 0 }; fin = 0; for (i = 0; i < ms; i += 16) { r = trTic(mundo, P, mira, pide, agarra, puede, dos, 450, T += 16, &q); if (r == TR_SUBE || r == TR_ARRIBA) { P = q; n++; if (r == TR_SUBE) assert(!dentroCaja()); } if (r != TR_SUBE && r != TR_NADA) { fin = r; break; } } return n; }
static void pone(float x, float y, float z) { memset(&tr, 0, sizeof tr); P.x = x; P.y = y; P.z = z; P.w = 1; T += 5000; }
#define CAJA(...) K[nK++] = (typeof(K[0])){ __VA_ARGS__ }
int main(void) { int n; float z;
 nK = 0; CAJA(-50, 1, -5, 50, 20, 40); pone(0, .5f, 0); n = anda(400, 1, 1, 1, 0); assert(!n); puts("ok espera un momento: primero, lo que haga el juego"); anda(30000, 1, 1, 1, 0); assert(fin == TR_ARRIBA && fabsf(P.z - 40.05f) < .02f && P.y > 1.05f); puts("ok una pared lisa de 40 m, desde el agua, y acaba de pie arriba");
 pone(0, .5f, 0); z = 0; anda(2450, 1, 1, 1, 0); assert(P.z > 4 && P.z < 5.2f && fabsf(P.y - .55f) < .02f); z = P.z; n = anda(1000, 0, 1, 1, 0); assert(n > 50 && P.z == z); puts("ok a su paso, pegado; sin mover la palanca se queda agarrado"); anda(100, 1, 0, 1, 0); assert(fin == TR_SUELTA && !tr.on); puts("ok al soltar, cae");
 pone(0, .5f, 0); anda(1500, 1, 1, 1, 0); assert(tr.on); anda(100, 1, 1, 1, 1); assert(fin == TR_JUEGO && !tr.on); puts("ok si el juego se agarra a un borde suyo, manda el juego"); pone(0, .5f, 0); anda(1500, 1, 1, 1, 1); assert(tr.on); puts("ok y si ya colgaba y no habia mas, sigue subiendo"); anda(50, 1, 1, 0, 0); assert(fin == TR_SUELTA); puts("ok escena, pelea o menu: se deja");
 nK = 0; CAJA(-50, 1, -5, 50, 20, 6); CAJA(-50, -5, 4, 50, 1, 5); pone(0, .5f, 0); anda(6000, 1, 1, 1, 0); assert(tr.on && P.z < 2.8f && P.z > 1.5f); puts("ok un techo encima lo para, no lo atraviesa");
 nK = 0; CAJA(-50, 1, -5, 50, 20, 6); CAJA(-50, -5, 6.8f, 50, 30, 9); pone(0, .5f, 0); anda(9000, 1, 1, 1, 0); assert(fin != TR_ARRIBA); puts("ok arriba sin sitio para estar de pie: no lo mete dentro");
 nK = 0; CAJA(-50, 1, -5, 50, 20, 3); CAJA(-50, 2, 3, 50, 20, 9); pone(0, .5f, 0); anda(9000, 1, 1, 1, 0); assert(fin == TR_ARRIBA && fabsf(P.z - 3.05f) < .02f); pone(P.x, 1.5f, 3.05f); anda(9000, 1, 1, 1, 0); assert(fin == TR_ARRIBA && fabsf(P.z - 9.05f) < .02f); puts("ok por escalones, repisa a repisa");
 nK = 0; CAJA(-50, 1.6f, -5, 50, 20, 3); CAJA(-50, 1.1f, 3, 50, 20, 9); pone(0, 1, 0); anda(9000, 1, 1, 1, 0); assert(fin == TR_ARRIBA && P.z > 9); puts("ok con un saliente");
 nK = 0; pone(0, 0, 0); n = anda(5000, 1, 1, 1, 0); assert(!n); CAJA(-50, 1, -5, 50, 20, 40); pone(0, .5f, 0); { int i; V4 q, m = { 0, 1, 0, 0 }; for (i = 0; i < 300; i++) { P.x += .05f; assert(trTic(mundo, P, m, 1, 1, 1, 0, 450, T += 16, &q) == TR_NADA); } } puts("ok sin pared, o avanzando, no hace nada");
 { V4 q, m = { 0, 1, 0, 0 }; pone(0, .5f, 0); anda(1500, 1, 1, 1, 0); assert(tr.on); P.x += 80; assert(trTic(mundo, P, m, 1, 1, 1, 0, 450, T += 16, &q) == TR_SUELTA); puts("ok si algo lo lleva a otro sitio, no lo trae de vuelta"); }
 puts("TODO OK"); return 0; }
