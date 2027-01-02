/* ---- Another mod that never stops ---- MIT License.
   Found on 1 January 2027 in a session with sudden drops: another mod went over the whole memory of the game, three times, byte by byte, waited two and a half seconds and began again, for as long as the game was open. It was a whole core of the
   processor, to find again what it had found at the beginning. Its file is not touched and nothing of what it does is changed: what it calls to wait comes here, and while he is playing, once it has gone over the memory twice since the last loading, its wait
   lasts until the next loading, pause or menu. [Performance] RestOthers=0 leaves it as it was. This first half is tried on its own (descanso_prueba.c) */
#define DS_PASES 2
typedef struct { int pases, mundo; } DsEstado;
/* mundo: a number that changes with each loading. juega: playing, not in a pause. Called when a pass has just ended: 1 if it may rest */
static int dsPuede(DsEstado *s, int mundo, int juega, int si) { if (mundo != s->mundo) { s->mundo = mundo; s->pases = 0; } else if (s->pases < 1000) s->pases++; return si && juega && s->pases >= DS_PASES; }
