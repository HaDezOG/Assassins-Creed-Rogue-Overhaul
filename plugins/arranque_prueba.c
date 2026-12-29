/* The careful start, step by step. SIMULATED: only the file, no game */
#define main trucos_main
#include "gen/trucos.c"
#undef main
#include <assert.h>
static int empieza_(void) { arrListo = 0; arrEmpieza(); return arrNivel; }
int main(void) { InitializeCriticalSection(&cs); GetTempPathA(sizeof dir, dir); DeleteFileA(strcat(strcpy(cajaF, dir), "AC-Rogue-Start.txt")); cajaF[0] = 0;
  assert(empieza_() == 0); arrPon('c'); assert(empieza_() == 0); /* the store opens it, closes it and opens it again */ arrLlega(); assert(empieza_() == 0);
  /* it closes twice */ assert(empieza_() == 1); assert(empieza_() == 2); arrLlega(); /* works: a second chance with everything */ assert(empieza_() == 0 && arrOtra == 1); arrPon('c'); assert(empieza_() == 0 && arrOtra == 1); arrLlega(); assert(empieza_() == 0 && arrOtra == 0);
  /* and if the second chance fails, no more chances */ assert(empieza_() == 1); arrLlega(); assert(empieza_() == 0 && arrOtra == 1); assert(empieza_() == 1 && arrOtra == 2); arrLlega(); assert(empieza_() == 1 && arrOtra == 2); arrLlega(); assert(empieza_() == 1);
  { FILE *f = fopen(arrF, "wb"); fprintf(f, "%s 1 o\r\n", VERSION_MENU); fclose(f); } assert(empieza_() == 0); { FILE *f = fopen(arrF, "wb"); fprintf(f, "2.11.5-r31 2 s\r\n"); fclose(f); } assert(empieza_() == 0); DeleteFileA(arrF); puts("ok el arranque prudente: se activa, se recupera solo y no entra en bucle"); return 0; }
