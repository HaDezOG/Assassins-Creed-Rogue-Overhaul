/* Rogue Overhaul: compatibility (MIT, HaDezOG).
 * On its own on purpose: it looks for one function of the game, and if it isn't there, once and only once, nothing is touched. No file is changed.
 *
 * What it is for (30 December 2026): when the game opens its window it asks Direct3D for two ways of reading the picture of the screen, the second one with sRGB colours, and it never looks at the answer.
 * With HDR and Windows' Auto HDR on, the second one is refused (E_INVALIDARG), the game uses an empty pointer and closes two seconds after opening (ACC.exe+6E077C), with the mod and without it.
 * Here the answer is looked at: if it was refused, the plain one is given instead, and what the screen said is written in AC-Rogue-Compatibility.log. */
#define COBJMACROS
#define INITGUID
#include <windows.h>
#include <d3d11.h>
#include <dxgi1_6.h>
#include <stdio.h>
#ifndef VERSION_RO
#define VERSION_RO "2.11.8-r35"
#endif
static wchar_t base[MAX_PATH]; static CRITICAL_SECTION cs; static LONG lineas, malas;
static void di(const char *f, ...) { wchar_t p[MAX_PATH]; FILE *h; if (InterlockedIncrement(&lineas) > 200) return; swprintf(p, MAX_PATH, L"%ls.log", base); EnterCriticalSection(&cs); if ((h = _wfopen(p, L"a"))) { SYSTEMTIME t; va_list a; GetLocalTime(&t); fprintf(h, "%02d:%02d:%02d ", t.wHour, t.wMinute, t.wSecond); va_start(a, f); vfprintf(h, f, a); va_end(a); fputc('\n', h); fclose(h); } LeaveCriticalSection(&cs); }
/* what Windows does with the screens: only read, never changed */
static void windowsDice(void) { static const wchar_t *K = L"Software\\Microsoft\\DirectX\\UserGpuPreferences"; wchar_t v[512], yo[MAX_PATH]; DWORD n = sizeof v; const wchar_t *e; GetModuleFileNameW(NULL, yo, MAX_PATH);
  if (!RegGetValueW(HKEY_CURRENT_USER, K, L"DirectXUserGlobalSettings", RRF_RT_REG_SZ, NULL, v, &n)) di("Windows, graphics for everybody: %ls", v); else di("Windows, graphics for everybody: nothing chosen"); n = sizeof v; e = !RegGetValueW(HKEY_CURRENT_USER, K, yo, RRF_RT_REG_SZ, NULL, v, &n) ? v : L"nothing chosen"; di("Windows, graphics for this game: %ls", e); }
static void pantallas(void) { IDXGIFactory1 *f = NULL; IDXGIAdapter1 *a; IDXGIOutput *o; UINT i, j; HMODULE d = GetModuleHandleW(L"dxgi.dll"); HRESULT (WINAPI *cr)(REFIID, void **) = d ? (void *)GetProcAddress(d, "CreateDXGIFactory1") : NULL; if (!cr || FAILED(cr(&IID_IDXGIFactory1, (void **)&f))) return;
  for (i = 0; IDXGIFactory1_EnumAdapters1(f, i, &a) == S_OK; i++) { for (j = 0; IDXGIAdapter1_EnumOutputs(a, j, &o) == S_OK; j++) { IDXGIOutput6 *s = NULL; DXGI_OUTPUT_DESC1 q; if (SUCCEEDED(IDXGIOutput_QueryInterface(o, &IID_IDXGIOutput6, (void **)&s))) { if (SUCCEEDED(IDXGIOutput6_GetDesc1(s, &q))) di("screen %u.%u: %ldx%ld at %ld,%ld, %u bits, HDR %s, %.0f nits", i, j, q.DesktopCoordinates.right - q.DesktopCoordinates.left, q.DesktopCoordinates.bottom - q.DesktopCoordinates.top, q.DesktopCoordinates.left, q.DesktopCoordinates.top, q.BitsPerColor, q.ColorSpace == DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020 ? "ON" : "off", q.MaxLuminance); IDXGIOutput6_Release(s); } IDXGIOutput_Release(o); } IDXGIAdapter1_Release(a); } IDXGIFactory1_Release(f); }
/* the game's own: (picture, device, resource, format, levels, first) . It leaves what it made at +90 of the picture, and in rax what Direct3D answered */
typedef LONG_PTR (*Lee)(BYTE *, BYTE *, ID3D11Resource *, UINT, UINT, UINT); static Lee vieja;
static LONG_PTR lee(BYTE *p, BYTE *d, ID3D11Resource *r, UINT f, UINT a, UINT b) { LONG_PTR h; D3D11_RESOURCE_DIMENSION k; D3D11_TEXTURE2D_DESC q; UINT otro;
  h = vieja(p, d, r, f, a, b); if (*(void **)(p + 0x90) || !r) return h; ID3D11Resource_GetType(r, &k); if (k != D3D11_RESOURCE_DIMENSION_TEXTURE2D) return h; ID3D11Texture2D_GetDesc((ID3D11Texture2D *)r, &q); if (!(q.BindFlags & D3D11_BIND_SHADER_RESOURCE)) return h; /* never meant to be read */
  otro = f == DXGI_FORMAT_R8G8B8A8_UNORM_SRGB ? DXGI_FORMAT_R8G8B8A8_UNORM : f == DXGI_FORMAT_B8G8R8A8_UNORM_SRGB ? DXGI_FORMAT_B8G8R8A8_UNORM : 0;
  if (InterlockedIncrement(&malas) <= 8) { di("Direct3D refused to read a picture: answer %08lx, %ux%u, its format %u, asked as %u, for %x", (unsigned long)h, q.Width, q.Height, q.Format, f, q.BindFlags); if (malas == 1) pantallas(); }
  if (otro) h = vieja(p, d, r, otro, a, b); if (!*(void **)(p + 0x90)) h = vieja(p, d, r, q.Format, a, b);
  if (malas <= 8) { ID3D11ShaderResourceView *v = *(ID3D11ShaderResourceView **)(p + 0x90); if (v) { D3D11_SHADER_RESOURCE_VIEW_DESC z; ID3D11ShaderResourceView_GetDesc(v, &z); di("  given as %u instead: the game goes on", z.Format); } else di("  and there is no other way: answer %08lx", (unsigned long)h); } return h; }
static const BYTE FIRMA[] = { 0x48, 0x89, 0x5C, 0x24, 0x18, 0x48, 0x89, 0x54, 0x24, 0x10, 0x55, 0x56, 0x57, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57, 0x48, 0x8B, 0xEC, 0x48, 0x83, 0xEC, 0x50, 0x4C, 0x8B, 0xE1, 0x48, 0x8B, 0x89, 0x90, 0, 0, 0 };
static void salto(BYTE *p, const void *a) { p[0] = 0xFF; p[1] = 0x25; memset(p + 2, 0, 4); memcpy(p + 6, &a, 8); }
static int pon(void) { BYTE *m = (BYTE *)GetModuleHandleW(NULL), *a = NULL, *t; IMAGE_NT_HEADERS *n = (IMAGE_NT_HEADERS *)(m + ((IMAGE_DOS_HEADER *)m)->e_lfanew); IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(n); int i, k = 0; DWORD o;
  for (i = 0; i < n->FileHeader.NumberOfSections; i++, s++) { BYTE *p = m + s->VirtualAddress, *f = p + s->Misc.VirtualSize; if (memcmp(s->Name, ".text", 6) || s->Misc.VirtualSize < sizeof FIRMA) continue; for (f -= sizeof FIRMA; p <= f && (p = memchr(p, FIRMA[0], f - p + 1)); p++) if (!memcmp(p, FIRMA, sizeof FIRMA)) { a = p; k++; } }
  di("game: %lu bytes of picture, date %08lx, the function was found %d time(s)%s", (unsigned long)n->OptionalHeader.SizeOfImage, (unsigned long)n->FileHeader.TimeDateStamp, k, k == 1 ? "" : ": this version is another one, nothing is touched"); if (k != 1) return 0;
  if (!(t = VirtualAlloc(NULL, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE))) return 0; memcpy(t, a, 15); salto(t + 15, a + 15); vieja = (Lee)t; FlushInstructionCache(GetCurrentProcess(), t, 64); VirtualProtect(t, 64, PAGE_EXECUTE_READ, &o);
  if (!VirtualProtect(a, 15, PAGE_EXECUTE_READWRITE, &o)) return 0; salto(a, lee); a[14] = 0x90; VirtualProtect(a, 15, o, &o); FlushInstructionCache(GetCurrentProcess(), a, 15); di("screen guard in place at ACC.exe+%lx", (unsigned long)(a - m)); return 1; }
BOOL WINAPI DllMain(HINSTANCE h, DWORD r, LPVOID x) { wchar_t *e, i[MAX_PATH]; (void)x; if (r != DLL_PROCESS_ATTACH) return TRUE; DisableThreadLibraryCalls(h); InitializeCriticalSection(&cs); GetModuleFileNameW(h, base, MAX_PATH); if ((e = wcsrchr(base, L'.'))) *e = 0; swprintf(i, MAX_PATH, L"%ls.log", base); DeleteFileW(i);
  swprintf(i, MAX_PATH, L"%ls.ini", base); di("Rogue Overhaul " VERSION_RO ", compatibility"); if (!GetPrivateProfileIntW(L"Compatibility", L"ScreenGuard", 1, i)) { di("screen guard: off in the settings"); return TRUE; } windowsDice(); pon(); return TRUE; }
