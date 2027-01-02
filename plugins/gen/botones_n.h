/* The keys and buttons of the hood and the neckerchief: see botones.h.
 * A key is the number the game itself uses in its DefaultBindings.map: a DirectInput one, or 256 left, 257 right, 258 middle, 259 and 260 the side ones, 265 and 266 the wheel up and down.
 * A button is an XInput mask, with 0x10000 and 0x20000 for the triggers; two or three together are fine. */
#define BO_RAT 256
#define BO_RAR 265
#define BO_RAB 266
static const int BO_MSV[] = { 0, 250, 350, 450, 600, 800, 1000 }; static const wchar_t *BO_MSN[] = { L"0", L"0.25 s", L"0.35 s", L"0.45 s", L"0.6 s", L"0.8 s", L"1 s" };
#define BO_NMS 7
#define BO_MSDE(v) ((v) & ((v) - 1) ? 0 : 450) /* how long it has to be held: together with another, nothing; alone, so that a tap stays the game's */
static const int BO_X0[3] = { 0x101, 0x102, 0 }; /* L1 with the cross up, L1 with the cross down, none */
/* what the game does something with on foot, in its two arrangements for keyboard and mouse */
static int boDelJuego(int c) { static const short U[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 25, 26, 27, 29, 30, 31, 32, 33, 42, 46, 47, 57, 200, 203, 205, 208, 256, 257, 258, 259, 260, 265, 266 }; int i; for (i = 0; i < (int)(sizeof U / sizeof *U); i++) if (U[i] == c) return 1; return 0; }
