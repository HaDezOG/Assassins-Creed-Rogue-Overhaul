/* The start with an overlay that only knows the factories it saw, as the Ubisoft one seems to do. SIMULATED: no real overlay here. With -DVIEJO, what was done until revision 31 */
#define main trucos_main
#include "gen/trucos.c"
#undef main
#include <assert.h>
typedef HRESULT (WINAPI *Cs)(IDXGIFactory *, IUnknown *, DXGI_SWAP_CHAIN_DESC *, IDXGISwapChain **);
static void **vistaV; static Cs vistaO; static int pasos, nulos;
static HRESULT WINAPI capa(IDXGIFactory *f, IUnknown *d, DXGI_SWAP_CHAIN_DESC *q, IDXGISwapChain **c) { Cs o = *(void ***)f == vistaV ? vistaO : NULL; pasos++; if (!o) { nulos++; return E_FAIL; } return o(f, d, q, c); }
static HRESULT (WINAPI *deVerdad)(REFIID, void **);
static HRESULT WINAPI fabCapa(REFIID r, void **o) { HRESULT h = deVerdad(r, o); if (SUCCEEDED(h) && !vistaV) { DWORD p; vistaV = *(void ***)*o; vistaO = (Cs)vistaV[10]; VirtualProtect(vistaV + 10, 8, PAGE_READWRITE, &p); vistaV[10] = capa; } return h; }
static int prueba(REFIID r, const char *n) {
  IDXGIFactory *f = NULL; IDXGIFactory2 *f2 = NULL; IUnknown *u = NULL; IDXGIAdapter *a = NULL; ID3D11Device *d = NULL; IDXGISwapChain *c = NULL; DXGI_SWAP_CHAIN_DESC q = { 0 }; HWND w = CreateWindowExW(0, L"STATIC", L"", WS_POPUP, 0, 0, 640, 480, 0, 0, 0, 0), g = 0; HRESULT h; int i; long antes = enganchado;
  assert(SUCCEEDED(hFab(r, (void **)&f)));
#ifdef VIEJO
  { static void *t[200]; IDXGIFactory *real = ((Suplente *)f)->f ? (void *)((Suplente *)f)->f : 0; memcpy(t, *(void ***)real, 24 * 8); *(void ***)real = t; }
#endif
  assert(SUCCEEDED(IDXGIFactory_QueryInterface(f, &IID_IUnknown, (void **)&u)) && (void *)u == (void *)f); assert(u->lpVtbl->Release(u) == 1);
  if (SUCCEEDED(IDXGIFactory_QueryInterface(f, &IID_IDXGIFactory2, (void **)&f2))) { assert((void *)f2 != (void *)f); IDXGIFactory2_Release(f2); }
  assert(IDXGIFactory_EnumAdapters(f, 0, &a) != E_INVALIDARG); SUELTA(a); assert(SUCCEEDED(IDXGIFactory_MakeWindowAssociation(f, w, 0))); IDXGIFactory_GetWindowAssociation(f, &g);
  h = D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &d, NULL, NULL); if (FAILED(h)) h = D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_WARP, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &d, NULL, NULL); assert(d);
  q.BufferCount = 1; q.BufferDesc.Width = 640; q.BufferDesc.Height = 480; q.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM; q.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; q.OutputWindow = w; q.SampleDesc.Count = 1; q.Windowed = TRUE;
  h = IDXGIFactory_CreateSwapChain(f, (IUnknown *)d, &q, &c); printf("%s: chain %lx, overlay %d, empty address %d, taken %ld\n", n, h, pasos, nulos, (long)enganchado);
  if (FAILED(h)) return 1; assert((*(void ***)c)[8] == (void *)hPr); assert(IDXGIFactory_Release(f) == 0); IDXGISwapChain_Release(c); ID3D11Device_Release(d); return nulos != 0; }
int main(void) { int r; setbuf(stdout, NULL); deVerdad = (void *)GetProcAddress(LoadLibraryA("dxgi.dll"), "CreateDXGIFactory"); oFab = fabCapa; r = prueba(&IID_IDXGIFactory, "IDXGIFactory"); if (!r) { deVerdad = (void *)GetProcAddress(GetModuleHandleA("dxgi.dll"), "CreateDXGIFactory1"); oPr = 0; oP1 = 0; r = prueba(&IID_IDXGIFactory1, "IDXGIFactory1"); } puts(r ? "FAIL" : "PASS: the real factory is left as it was"); return r; }
