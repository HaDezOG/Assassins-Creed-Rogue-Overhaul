/* ---- A loading that doesn't end ---- MIT License.
   The game says of itself when it shows a loading and when everything is there. If it takes far too long this writes down what there was at that moment; it doesn't hurry it, jump it or stop anything of the game. Only what is ours and was waiting
   is let go. In the Developer edition it also leaves a picture of what each part of the program was waiting for, on his disk and nowhere else */
typedef struct { unsigned long long desde, ult, leido, lee0; int veces, hecho; } VcEst;
/* cargando: the game shows a loading and isn't ready. leido: bytes read so far. 1 a line for the log, 2 it is probably stuck (once each loading) */
static int vcMira(VcEst *e, int cargando, unsigned long long leido, unsigned long long t) { unsigned long long d; if (!cargando) { memset(e, 0, sizeof *e); return 0; } if (!e->desde) { e->desde = e->ult = t; e->leido = e->lee0 = leido; return 0; } if (t - e->desde < 20000 || t - e->ult < 10000) return 0; d = leido - e->leido; e->leido = leido; e->ult = t; if (!e->hecho && t - e->desde >= 40000 && d < 5000000) { e->hecho = 1; return 2; } return ++e->veces <= 12 ? 1 : 0; }
#ifndef SOLO_PURO
static volatile LONG vcAviso; static VcEst vcE;
static int vcPiden(Q *cual) { int i, n = 0; for (i = 0; i < 128 && idP[i]; i++) if (*(volatile B *)&cgP[i].pend) { if (!n++) *cual = idP[i]; } return n; }
static void vcPasa(ULONGLONG t) { IO_COUNTERS io = { 0 }; int k; static ULONGLONG c0, tc; static LONG f0; GetProcessIoCounters(GetCurrentProcess(), &io); k = vcMira(&vcE, !etFin && etIdx >= 2 && !etReady, io.ReadTransferCount, t); { static ULONGLONG hd; static int ya; if (!juego || etFin || !IsHungAppWindow(juego)) hd = ya = 0; else if (!hd) hd = t; else if (!ya && t - hd > 6000) { ya = 1; nota("STUCK: the window of the game hasn't answered for %d s | %s | audio %d, beat %d ms ago", (int)((t - hd) / 1000) + 5, ET_Q[etAhora], auEstado(), moVivo ? (int)((DWORD)t - (DWORD)moVivo) : -1);
    } } if (!vcE.desde) { c0 = tc = 0; f0 = nCuadro; return; } if (k) { FILETIME a, b, c, d; ULONGLONG u; Q id = 0; DWORD_PTR z; int n = vcPiden(&id), viva = !juego || SendMessageTimeoutW(juego, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 400, &z);
    GetProcessTimes(GetCurrentProcess(), &a, &b, &c, &d); u = ((ULONGLONG)c.dwHighDateTime << 32 | c.dwLowDateTime) + ((ULONGLONG)d.dwHighDateTime << 32 | d.dwLowDateTime);
    nota("Loading: %s%d s | read %.1f MB | processor %d%% | pictures %ld | window %s | asked for by this and not here: %d (%llu) | ship put together again %d s ago, crew %d | audio %d, engines %ld, quanta lost %ld, given up %ld, beat %d ms ago | another mod resting %ld", k == 2 ? "PROBABLY STUCK, " : "", (int)((t - vcE.desde) / 1000), (io.ReadTransferCount - vcE.lee0) / 1048576., tc ? (int)((u - c0) / 100. / (t - tc)) : -1, (long)nCuadro - f0, viva ? "answers" : "DOESN'T ANSWER", n, id, vcRehecho ? (int)((t - vcRehecho) / 1000) : -1, crPuesto, auEstado(), moMotores, moPerdidas, moAband, moVivo ? (int)((DWORD)t - (DWORD)moVivo) : -1,
      0L
      ); c0 = u; tc = t; if (k == 2) { baPend = 0; InterlockedExchange(&baPide, 0);
      InterlockedExchange(&vcAviso, 1); } } }
static DWORD WINAPI vcHilo(void *q) { ULONGLONG t, fin = 0; (void)q; CoInitializeEx(0, COINIT_MULTITHREADED); SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
  for (;;) { Sleep(500); t = GetTickCount64(); if (etFin) { if (!fin) { fin = t; nota("End: the game is closing"); } if (t - fin > 8000) { nota("End: 8 s later it is still here | audio %d", auEstado());
      return 0; } continue; } auMira(t); vcPasa(t); } }
#endif
