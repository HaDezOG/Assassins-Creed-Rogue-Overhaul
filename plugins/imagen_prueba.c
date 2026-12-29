/* How the menu gets to the picture since revision 32. SIMULATED (Wine): a stand-in for the call of ACC.exe, an overlay that only accepts objects with their own table, and another menu that comes later. With the path of an ACC.exe, it also looks for the place in it */
#define main trucos_main
#include "gen/trucos.c"
#undef main
#include <assert.h>
typedef HRESULT (WINAPI *Pr)(IDXGISwapChain *, UINT, UINT);
static void **real; static Pr prDe; static int nCapa, ajenos_, tarde_, veces1; static Pr prAntes;
static HRESULT WINAPI laCapa(IDXGISwapChain *c, UINT a, UINT f) { nCapa++; if (*(void ***)c != real) { ajenos_++; return E_FAIL; } return prDe(c, a, f); }
static HRESULT WINAPI otroMenu(IDXGISwapChain *c, UINT a, UINT f) { tarde_++; return prAntes(c, a, f); }
static Q listaDe(Q g) { veces1++; return g; }
static void escribe(void **t, void *v) { DWORD p; VirtualProtect(t, 8, PAGE_READWRITE, &p); *t = v; }
int main(int na, char **va) {
  ID3D11Device *d = NULL; IDXGISwapChain *c = NULL; DXGI_SWAP_CHAIN_DESC q = { 0 }; HWND w; HRESULT h; Q g[8] = { 0 }; int i; DWORD o; setbuf(stdout, NULL); setvbuf(stderr, NULL, _IONBF, 0); InitializeCriticalSection(&cs);
  for (i = 1; i < na; i++) { FILE *f = fopen(va[i], "rb"); static B cab[4096]; IMAGE_NT_HEADERS64 *n; IMAGE_SECTION_HEADER *s; B *t, *l; assert(f); fread(cab, 1, 4096, f); n = (void *)(cab + ((IMAGE_DOS_HEADER *)cab)->e_lfanew); s = IMAGE_FIRST_SECTION(n); t = malloc(s->SizeOfRawData); fseek(f, s->PointerToRawData, SEEK_SET); fread(t, 1, s->SizeOfRawData, f); fclose(f); l = dondeImagen(t, s->SizeOfRawData); assert(l && *l == 0xe8); printf("ACC.exe %d (date %08lx): the call is at +%llx\n", i, n->FileHeader.TimeDateStamp, (Q)(l - t) + s->VirtualAddress); free(t); }
  w = CreateWindowExW(0, L"STATIC", L"", WS_POPUP, 0, 0, 640, 480, 0, 0, 0, 0); q.BufferCount = 1; q.BufferDesc.Width = 640; q.BufferDesc.Height = 480; q.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM; q.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; q.OutputWindow = w; q.SampleDesc.Count = 1; q.Windowed = TRUE;
  h = D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &q, &c, &d, NULL, NULL); if (FAILED(h)) h = D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_WARP, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &q, &c, &d, NULL, NULL); assert(c);
  real = *(void ***)c; prDe = real[8]; escribe(real + 8, laCapa); g[2] = (Q)c;
  { B *p = VirtualAlloc((void *)0x141000000ull, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE), k[] = { 0x48, 0x83, 0xec, 0x28, 0xe8, 0x17, 0, 0, 0, 0x48, 0x83, 0xc4, 0x28, 0xc3 }; Q r; assert(p); memcpy(p, k, sizeof k); p[0x20] = 0x48; p[0x21] = 0xb8; *(void **)(p + 0x22) = listaDe; p[0x2a] = 0xff; p[0x2b] = 0xe0; VirtualProtect(p, 0x1000, PAGE_EXECUTE_READ, &o);
    assert(((Q (*)(Q))p)((Q)g) == (Q)g && veces1 == 1 && !enganchado); assert(ponLlamada(p + 4, hLista)); r = ((Q (*)(Q))p)((Q)g); assert(r == (Q)g && veces1 == 2 && enganchado); }
  assert(*(void ***)c != real && (*(void ***)c)[8] == (void *)hPr); mFalla = 1; for (i = 0; i < 50; i++) assert(SUCCEEDED(IDXGISwapChain_Present(c, 0, 0)));
  assert(nCapa == 50 && !ajenos_ && (*(void ***)c)[8] == (void *)hPr); prAntes = (Pr)real[8]; escribe(real + 8, otroMenu); for (i = 0; i < 50; i++) assert(SUCCEEDED(IDXGISwapChain_Present(c, 0, 0)));
  assert(nCapa == 100 && tarde_ == 50 && !ajenos_ && (*(void ***)c)[8] == (void *)hPr); hLista((Q)g); assert((*(void ***)c)[8] == (void *)hPr);
  IDXGISwapChain_Release(c); ID3D11Device_Release(d); puts("PASS: 100 pictures, the overlay always got the object with its own table, and the other menu was called too"); return 0; }
