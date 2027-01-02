/* Controllers for Assassin's Creed Rogue, PC. MIT, HaDezOG
 * The game only speaks with Xbox controllers (XInput) and with a list of DirectInput ones that ends in the first DualShock 4 (054C:05C4). Anything later, like the DualSense, is "an unknown joystick" with no buttons given.
 * 1. PlayStation controllers are read straight from Windows (mando/hid.h), by cable or Bluetooth, and given to the game as an Xbox one in a place nobody uses. The real Xbox ones, and the adapters that pass for one, keep theirs.
 *    The game moves by itself to the controller that is used last, so both can be connected.
 * 2. While it is given this way, the list of joysticks of the game doesn't show it: it would be there twice.
 * 3. If another program already passes it as an Xbox one (Steam Input, DS4Windows), it is noticed because both press the same, and this one steps aside.
 * 4. Sticks, triggers, vibration and buttons to taste, for each controller. As it comes, nothing is changed.
 * 5. A controller that turns off is looked for again: the game only did it at the instant Windows announces a new device.
 * Nothing is installed, and nothing is written in the controller except the vibration, only by cable unless asked for. Memory only; on an unknown version of the game it changes nothing.
 * Build: x86_64-w64-mingw32-g++ -O2 -s -shared -static -std=c++20 mando.cpp -o AC-Rogue-Controller.asi -lhid -lcfgmgr32 */
#include "mando/mando.h"
typedef unsigned char u8;
/* cmp byte [rax+0Eh],0 / jne poll / test dil,dil / jne poll : only looks again when Windows has just announced a device */
static u8 *busca() { static const short P[] = {0x80, 0x78, 0x0e, 0, 0x75, 0x1c, 0x40, 0x84, 0xff, 0x75, 0x17, 0x48, 0x8b, 0x03, 0x48, 0x8b, 0xcb, 0xff, 0x90}; u8 *b = (u8 *)GetModuleHandleW(nullptr), *r = nullptr; auto *nt = (IMAGE_NT_HEADERS *)(b + ((IMAGE_DOS_HEADER *)b)->e_lfanew); auto *t = IMAGE_FIRST_SECTION(nt); u8 *a = b + t->VirtualAddress, *f = a + t->Misc.VirtualSize - 19; int n = 0; for (; a < f; a++) { int i = 0; if (*a != 0x80) continue; while (i < 19 && a[i] == P[i]) i++; if (i == 19) { r = a; n++; } } return n == 1 ? r : nullptr; }
static void **importa(const char *dll, int ord, const char *fn) {
  u8 *b = (u8 *)GetModuleHandleW(nullptr); auto *nt = (IMAGE_NT_HEADERS *)(b + ((IMAGE_DOS_HEADER *)b)->e_lfanew); auto *d = (IMAGE_IMPORT_DESCRIPTOR *)(b + nt->OptionalHeader.DataDirectory[1].VirtualAddress);
  for (; d->Name; d++) if (!_strnicmp((char *)b + d->Name, dll, strlen(dll))) { auto *o = (IMAGE_THUNK_DATA *)(b + d->OriginalFirstThunk), *p = (IMAGE_THUNK_DATA *)(b + d->FirstThunk); for (; o->u1.Ordinal; o++, p++) if (IMAGE_SNAP_BY_ORDINAL(o->u1.Ordinal) ? ord && (int)IMAGE_ORDINAL(o->u1.Ordinal) == ord : !strcmp((char *)((IMAGE_IMPORT_BY_NAME *)(b + o->u1.AddressOfData))->Name, fn)) return (void **)&p->u1.Function; } return nullptr; }
template <class T> static void cambia(void **t, T *nuevo, T *&viejo) { DWORD o; if (!t || !VirtualProtect(t, 8, PAGE_READWRITE, &o)) return; viejo = (T *)*t; *t = (void *)nuevo; VirtualProtect(t, 8, o, &o); }
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID) {
  if (r != DLL_PROCESS_ATTACH) return TRUE; DisableThreadLibraryCalls(h); wchar_t z[MAX_PATH]; GetModuleFileNameW(h, z, MAX_PATH); std::wstring b = z; size_t k = b.rfind(L'.'); if (k != b.npos) b.resize(k); mando::empieza(b); DeleteFileW((b + L".log").c_str());
  u8 *p = busca(); void **t = importa("xinput", 2, "XInputGetState"); if (!p || !t) { mando::di("unknown game version: nothing changed"); return TRUE; }
  mando::lee_(true); cambia(t, mando::lee, mando::leeX); cambia(importa("xinput", 3, "XInputSetState"), mando::vibra, mando::vibraX); cambia(importa("xinput", 4, "XInputGetCapabilities"), mando::sabe, mando::sabeX); cambia(importa("dinput8", 0, "DirectInput8Create"), mando::creaDI, mando::creaDIx);
  DWORD o; if (VirtualProtect(p + 4, 1, PAGE_EXECUTE_READWRITE, &o)) { p[4] = 0xEB; VirtualProtect(p + 4, 1, o, &o); FlushInstructionCache(GetCurrentProcess(), p, 8); }
  mando::di("ready%s", mando::gl.ps ? "" : ", PlayStation controllers left to the game (off in the ini)"); hid::tick = [] { mando::tacto::cambia(mando::hapticos); mando::tacto::sale(); }; if (mando::gl.ps) hid::start(mando::dicho); return TRUE; }
