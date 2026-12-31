/* The keys and buttons that can be chosen for the hood and the neckerchief: see botones.h */
static const int BO_K[] = { 0, 35, 36, 37, 34, 49, 48, 21, 22, 38, 24, 20, 45, 44 }; static const wchar_t *BO_KN[] = { L"-", L"H", L"J", L"K", L"G", L"N", L"B", L"Y", L"U", L"L", L"O", L"T", L"X", L"Z" };
static const DWORD BO_X[] = { 0, 1, 2, 4, 8, 0x40, 0x80 }, BO_S[] = { 0, 0x10, 0x40, 0x80, 0x20, 2, 4 }; static const wchar_t *BO_XN[] = { L"-", L"\x2191", L"\x2193", L"\x2190", L"\x2192", L"L3", L"R3" };
#define BO_NK ((int)(sizeof BO_K / sizeof *BO_K))
#define BO_NX ((int)(sizeof BO_X / sizeof *BO_X))
