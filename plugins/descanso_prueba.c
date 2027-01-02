/* The rest of the other mod: twice over the memory after each loading, and then quiet while he plays */
#define DS_SOLO
#include "gen/descanso.h"
#include <assert.h>
#include <stdio.h>
int main(void) { DsEstado e = { 0, -1 }; assert(!dsPuede(&e, 1, 1, 1)); assert(!dsPuede(&e, 1, 1, 1)); assert(dsPuede(&e, 1, 1, 1)); puts("ok tras cargar, dos pasadas enteras y a descansar"); assert(!dsPuede(&e, 1, 0, 1)); puts("ok en la pausa trabaja como siempre"); assert(dsPuede(&e, 1, 1, 1)); assert(!dsPuede(&e, 2, 1, 1) && !dsPuede(&e, 2, 1, 1) && dsPuede(&e, 2, 1, 1)); puts("ok otra carga, otras dos pasadas"); assert(!dsPuede(&e, 2, 1, 0)); puts("ok apagado, no descansa nunca"); puts("TODO OK"); return 0; }
