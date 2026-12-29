/* The language of the game itself, and leaving it. MIT License.
 * The game keeps its language in HKEY_CURRENT_USER\SOFTWARE\Ubisoft\Assassin's Creed Rogue ("Language" for menus and voices, "SubtitlesLanguage"),
 * looks there first when it starts, and only then where the store wrote it. That is the same for every store, so that is what is written here.
 * localization.lang, next to ACC.exe, says which languages this edition offers: "LANG", 1, texts (32 bits, big endian), voices (the same), 1.
 * Some editions leave out languages whose files are installed. Only then its bit is added, and the first file is kept next to it. */
#define CLAVE_J "SOFTWARE\\Ubisoft\\Assassin's Creed Rogue"
/* same order as IDIOMAS: number in the game, name it has there, its texts in DataPC.forge, its voices */
static const struct { int id; const char *n, *p; const wchar_t *voz; } IDI[NI] = { { 1, "English", "English", L"eng" }, { 3, "Spanish", "Spanish(Spain)", L"spa" }, { 5, "German", "German", L"ger" }, { 2, "French", "French", L"fre" }, { 8, "Italian", "Italian", L"ita" }, { 12, "Russian", "Russian", L"rus" }, { 18, "Brazil", "Brazil", L"bra" }, { 4, "Polish", "Polish", 0 }, { 13, "Dutch", "Dutch", 0 }, { 9, "Japanese", "Japanese", L"jap" }, { 11, "Korean", "Korean", 0 }, { 6, "ChineseTrad", "Chinese(PRC)", 0 } };
#ifndef CARPETA_J
static void rutaJ(wchar_t *z, const wchar_t *f) { wchar_t *b; GetModuleFileNameW(NULL, z, MAX_PATH - 80); b = wcsrchr(z, L'\\'); wcscpy(b ? b + 1 : z, f); }
#else
static void rutaJ(wchar_t *z, const wchar_t *f) { _snwprintf(z, MAX_PATH, L"%ls\\%ls", CARPETA_J, f); }
#endif
static int leeF(const wchar_t *f, void *b, DWORD k) { wchar_t z[MAX_PATH]; HANDLE h; DWORD n = 0; rutaJ(z, f); h = CreateFileW(z, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, 0, NULL); if (h == INVALID_HANDLE_VALUE) return -1; if (!ReadFile(h, b, k, &n, NULL)) n = 0; CloseHandle(h); return (int)n; }
/* are its texts installed? The names are in the index, at the beginning of the file */
static int hayTextos(int i) { enum { K = 4 << 20 }; char w[64]; int n, l, j, si = 0; char *b = malloc(K); if (!b) return 0; n = leeF(L"DataPC.forge", b, K); l = snprintf(w, 64, "LocalizationPackage_%s", IDI[i].p) + 1; for (j = 0; j + l <= n && !si; j++) si = b[j] == 'L' && !memcmp(b + j, w, l); free(b); return si; }
static int hayVoz(int i) { wchar_t z[MAX_PATH], f[64]; if (!IDI[i].voz) return 0; _snwprintf(f, 64, L"sounddata\\PC_DX11\\sounds_%ls.pck", IDI[i].voz); rutaJ(z, f); return GetFileAttributesW(z) != INVALID_FILE_ATTRIBUTES; }
static unsigned gordo(const unsigned char *b) { return (unsigned)b[0] << 24 | b[1] << 16 | b[2] << 8 | b[3]; }
static void ponGordo(unsigned char *b, unsigned v) { b[0] = v >> 24; b[1] = v >> 16; b[2] = v >> 8; b[3] = v; }
/* 1 it can be chosen, 0 it could not be allowed */
static int permite(int i) { unsigned char b[32], v[14]; wchar_t f[MAX_PATH], g[MAX_PATH], t[MAX_PATH]; unsigned x, s, x2, s2; HANDLE h; DWORD n = 0; int k = leeF(L"localization.lang", b, 32), ok;
  if (k < 0) return 1; /* without it, the game offers them all */ if (k != 14 || memcmp(b, "LANG\1", 5)) { nota("localization.lang is not one I know (%d bytes): left alone", k); return 0; }
  x = gordo(b + 5); s = gordo(b + 9); x2 = x | 1u << IDI[i].id; s2 = hayVoz(i) ? s | 1u << IDI[i].id : s; if (x == x2 && s == s2) return 1;
  rutaJ(f, L"localization.lang"); rutaJ(g, L"localization.lang.ro-original"); rutaJ(t, L"localization.lang.ro-new"); if (!CopyFileW(f, g, TRUE) && GetLastError() != ERROR_FILE_EXISTS) { nota("localization.lang: no copy could be kept (%lu), left alone", GetLastError()); return 0; }
  memcpy(v, b, 14); ponGordo(v + 5, x2); ponGordo(v + 9, s2); h = CreateFileW(t, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL); if (h == INVALID_HANDLE_VALUE) return 0; ok = WriteFile(h, v, 14, &n, NULL) && n == 14 && FlushFileBuffers(h); CloseHandle(h);
  if (ok) { SetFileAttributesW(f, FILE_ATTRIBUTE_NORMAL); ok = MoveFileExW(t, f, MOVEFILE_REPLACE_EXISTING); } if (!ok) DeleteFileW(t); nota("localization.lang: texts %x -> %x, voices %x -> %x, %s", x, x2, s, s2, ok ? "done" : "refused"); return ok; }
static int ponIdiomaJ(int i) { HKEY k; const char *n = IDI[i].n; DWORD l = strlen(n) + 1; int r; if (!hayTextos(i)) { nota("Game language: %s is not installed", n); return 0; } if (!permite(i)) return 0; if (RegCreateKeyExA(HKEY_CURRENT_USER, CLAVE_J, 0, NULL, 0, KEY_READ | KEY_WRITE, NULL, &k, NULL)) return 0;
  r = !RegSetValueExA(k, "Language", 0, REG_SZ, (const BYTE *)n, l) && !RegSetValueExA(k, "SubtitlesLanguage", 0, REG_SZ, (const BYTE *)n, l); RegCloseKey(k); nota("Game language: %s for the next start, %s", n, r ? "saved" : "refused"); return r; }
/* the one it will start with: what is written, or the one it is using */
static int idiomaJ(int ahora) { HKEY k; char z[64] = ""; DWORD l = 63, t = 0; int i; if (!RegOpenKeyExA(HKEY_CURRENT_USER, CLAVE_J, 0, KEY_READ, &k)) { if (RegQueryValueExA(k, "Language", NULL, &t, (BYTE *)z, &l) || t != REG_SZ) z[0] = 0; RegCloseKey(k); } for (i = 0; i < NI; i++) if (!_stricmp(z, IDI[i].n)) return i; return ahora >= 0 && ahora < NI ? ahora : 0; }
