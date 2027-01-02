/* one per controller. b: what the game is about to see; crudo_: what is really pressed. Returns what the game should see */
typedef struct { BYTE abajo[BO_N], fuera[BO_N], hecho[BO_N], eco[BO_N]; DWORD t[BO_N], cruz, l1; BYTE lq; } BoMando; static BoMando boP[4], boPS;
/* of two together, only the cross is kept from the game: L1 was already its own when the other came, and taking it away would be letting go of it */
/* L1 loads the pistols. So when it may be the first half of one of these, it waits a fifth of a second: with the cross, the game never sees it; alone, it gets it, whole if it was a tap */
#define BO_ESPERA 200
static DWORD boPrimero(BoMando *s, DWORD b, DWORD crudo_, DWORD t) { DWORD L = 0; int i, si; for (i = 0; i < BO_N; i++) if (boX[i] & 15 && boX[i] & ~15u) L |= boX[i] & ~15u; if (!L || L & (L - 1) || L & 0xf000) { s->lq = 0; return b; } si = (crudo_ & L) != 0;
  if (si) { if (!s->lq || s->lq == 4) { s->lq = boPuede() && !(crudo_ & ~L & ~15u) ? 1 : 2; s->l1 = t; } if (s->lq == 1) { if (crudo_ & 15) s->lq = 3; else if (t - s->l1 >= BO_ESPERA || crudo_ & ~L) s->lq = 2; } return s->lq == 2 ? b : b & ~L; }
  if (s->lq == 1) { s->lq = 4; s->l1 = t; } else if (s->lq != 4) s->lq = 0; if (s->lq == 4) { if (t - s->l1 < 90) b |= L; else s->lq = 0; } return b; }
#define boNuestro(k) ((k) & 15 && (k) & ~15u ? (k) & 15 : (k))
static DWORD boPad(BoMando *s, DWORD b, DWORD crudo_, DWORD t) { int i, j, cruz = (crudo_ & 15) && !(crudo_ & 0x30300), ya = s->cruz && t - s->cruz < CX_RUEDA_MS; if (cruz) s->cruz = t; b = boPrimero(s, b, crudo_, t); for (i = 0; i < BO_N; i++) { DWORD k = boX[i]; int si, otro; for (j = 0; j < i && boX[j] != boX[i]; j++); if (!k || j < i) { s->abajo[i] = s->eco[i] = 0; continue; } si = (crudo_ & k) == k; otro = (crudo_ & ~k) != 0;
    if (si) { if (!s->abajo[i]) { s->abajo[i] = 1; s->hecho[i] = s->eco[i] = 0; s->t[i] = t; s->fuera[i] = otro || !boPuede() || (ya && !(k & ~15u)) /* the cross alone, and he was using it: it is the game's */; } if (s->fuera[i]) continue; if (!s->hecho[i]) { if (otro || !boPuede()) { s->fuera[i] = 1; continue; } if (t - s->t[i] >= (DWORD)boMs[i]) { s->hecho[i] = 1; boDa(i, boManten ? 1 : 0); } } b &= ~boNuestro(k); continue; }
    if (s->abajo[i]) { s->abajo[i] = 0; if (!s->fuera[i]) { if (!s->hecho[i]) { s->eco[i] = 1; s->t[i] = t; } else if (boManten) boDa(i, 2); } } /* only a tap: it was the game's */
    if (s->eco[i]) { if (t - s->t[i] < 110) b |= boNuestro(k); else s->eco[i] = 0; } } return b; }
