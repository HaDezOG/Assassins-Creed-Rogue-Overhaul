/* A start that learns. MIT License.
 * Two players see the game close a moment after this file says "Ready" (28 and 29 December 2026), one of them with a newer ACC.exe than the one this was made with. Until it is known why, the mod notes that it is starting,
 * and if that start never got to a picture that lasts, the next one asks less of the game: first without what touches the world, and then without anything at all. That way the game always opens, and the file says which part it was. */
static int arrNivel; static char arrF[MAX_PATH]; static volatile LONG arrListo;
static void arrPon(char estado) { char z[80]; int n; DWORD k; HANDLE h; if (!arrF[0]) return; n = wsprintfA(z, "%s %d %c\r\n", VERSION_MENU, arrNivel, estado); h = CreateFileA(arrF, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, 0, 0); if (h == INVALID_HANDLE_VALUE) return; WriteFile(h, z, n, &k, 0); FlushFileBuffers(h); CloseHandle(h); }
static void arrEmpieza(void) { char v[40] = "", e = 0; int n = 0; FILE *f; snprintf(arrF, sizeof arrF, "%sAC-Rogue-Start.txt", dir); arrNivel = 0; if ((f = fopen(arrF, "rb"))) { if (fscanf(f, "%39s %d %c", v, &n, &e) == 3 && !strcmp(v, VERSION_MENU) && n >= 0 && n <= 2) { arrNivel = n; if (e == 's' && n < 2) arrNivel++; } fclose(f); }
  if (arrNivel == 1) nota("Safe start 1: the last start never got to the game. The world is left alone: the menu opens, most options are off"); if (arrNivel == 2) nota("Safe start 2: it didn't get there without the world either. Nothing is touched this time. Delete AC-Rogue-Start.txt to try everything again"); arrPon('s'); }
/* e: o it got there, c closed normally before */
static void arrLlega(void) { if (!InterlockedExchange(&arrListo, 1)) { arrPon('o'); nota("Start: it got to the game (level %d)", arrNivel); } }
