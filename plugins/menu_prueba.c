/* Draws the Settings page as the game would, then chooses Spanish and exits, with the same code the controller uses */
#define CARPETA_J L"Z:\\tmp\\tt\\jg"
#define main main_
#define PRUEBA_HUD
#include "gen/trucos.c"
#undef main
#include <assert.h>
static int cierres; static LRESULT CALLBACK vent(HWND w,UINT m,WPARAM a,LPARAM b){ if(m==WM_CLOSE){ cierres++; return 0; } return DefWindowProcW(w,m,a,b); }
static void bombea(void){ MSG m; while(PeekMessageW(&m,0,0,0,PM_REMOVE)) DispatchMessageW(&m); }
static void foto(ID3D11Device*d,IDXGISwapChain*c,const char*f){ ID3D11DeviceContext*x; ID3D11Texture2D*b,*s; D3D11_TEXTURE2D_DESC q; D3D11_MAPPED_SUBRESOURCE m; ID3D11Device_GetImmediateContext(d,&x); IDXGISwapChain_GetBuffer(c,0,&IID_ID3D11Texture2D,(void**)&b); ID3D11Texture2D_GetDesc(b,&q); q.Usage=D3D11_USAGE_STAGING;q.BindFlags=0;q.CPUAccessFlags=D3D11_CPU_ACCESS_READ; ID3D11Device_CreateTexture2D(d,&q,0,&s); ID3D11DeviceContext_CopyResource(x,(void*)s,(void*)b); ID3D11DeviceContext_Map(x,(void*)s,0,D3D11_MAP_READ,0,&m); FILE*o=fopen(f,"wb"); for(UINT y=0;y<q.Height;y++) fwrite((char*)m.pData+y*m.RowPitch,4,q.Width,o); fclose(o); }
#ifndef AH
#define AH 1080
#endif
#ifndef AN
#define AN 1920

#endif
int main(int n,char**v){ WNDCLASSW w={0}; w.lpfnWndProc=vent; w.lpszClassName=L"P"; RegisterClassW(&w); HWND h=CreateWindowW(L"P",L"P",WS_POPUP|WS_VISIBLE,0,0,AN,AH,0,0,0,0); DXGI_SWAP_CHAIN_DESC q={0}; q.BufferDesc.Width=AN;q.BufferDesc.Height=AH;q.BufferDesc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;q.SampleDesc.Count=1;q.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;q.BufferCount=1;q.OutputWindow=h;q.Windowed=1; ID3D11Device*d;ID3D11DeviceContext*x;IDXGISwapChain*c; assert(SUCCEEDED(D3D11CreateDeviceAndSwapChain(0,D3D_DRIVER_TYPE_HARDWARE,0,0,0,0,D3D11_SDK_VERSION,&q,&c,&d,0,&x)));
 VirtualProtect(DIR_,sizeof DIR_,PAGE_READWRITE,(DWORD*)&n); for(int i=0;i<NCOSA;i++) DIR_[i]=(Q)CERO_; yo=LoadLibraryExW(L"Z:\\home\\claude\\inst\\payload\\plugins\\AC-Rogue-Cheats.asi",0,LOAD_LIBRARY_AS_DATAFILE); yo=GetModuleHandleW(0); BASE=(Q)yo; lstrcpyW(ini,L"Z:\\tmp\\tt\\jg\\p.ini"); AJUSTES[0].val=2; cat=NC-1; sel[cat]=5; abre(1); int i; for(i=0;i<60;i++){ cuadro(c); bombea(); Sleep(20); } foto(d,c,"Z:\\tmp\\tt\\aj1.raw"); printf("abierto %ld idioma menu %d juego %d falla %d\n",abierto,mi,OPIDIOMA->val,mFalla);
 assert(OPSIGILO->n==N_SIGILO&&OPIDIOMA->n==N_GLANG&&OPAGATEC->n==N_CROUCHK&&OPCARGA->n==N_LOAD&&OPCARA->n==N_LOOK&&OPMAPA->n==N_MAP&&OPCLIMA->n==N_WEATH&&OPDUREZA->n==N_HARD&&OPHORA->n==N_TIME&&SHAY[5].n==N_HEAL&&SHAY[6].n==N_FILL&&CAPA[0].n==N_HOOD&&MUNDO[2].n==N_SPEED&&BARCO[1].n==N_SHID&&BARCO[2].n==N_WIND&&AJUSTES[5].n==N_CROUCH); puts("ok cada parte del menu encuentra su opcion");
 { int cc=cat,ss=sel[cat],g,o_,L; for(L=1;L<=1;L++){ AJUSTES[0].val=L; for(g=0;g<NC;g++){ cat=g; for(o_=0;o_<CATS[g].k;o_++){ sel[g]=o_; int z_; for(z_=0;z_<1;z_++){ cuadro(c); bombea(); } if(L==1&&CATS[g].o[o_].tipo==SINO){ accion(A_SI); cuadro(c); accion(A_SI); cuadro(c); } if(L==1&&(CATS[g].o[o_].tipo==CONF)&&CATS[g].o!=AJUSTES){ int v_=CATS[g].o[o_].val; for(z_=0;z_<CATS[g].o[o_].nl;z_++){ accion(A_DER); cuadro(c); } CATS[g].o[o_].val=v_; } } } } for(g=0;g<NC;g++) sel[g]=0; cat=cc; sel[cat]=ss; AJUSTES[0].val=2; for(g=0;g<20;g++){ cuadro(c); bombea(); } assert(abierto&&!mFalla); puts("ok todas las paginas y opciones del menu se dibujan y se pueden mover"); fflush(stdout); }
#ifdef PAGINAS
 return 0;
#endif

 sel[cat]=8; int k=0; while(OPIDIOMA->val!=1&&k++<13) accion(A_DER); accion(A_SI); assert(idiomaJ(-1)==1); puts("ok espanol elegido desde el menu"); for(i=0;i<25;i++){ cuadro(c); bombea(); Sleep(20);} foto(d,c,"Z:\\tmp\\tt\\aj2.raw");
 sel[cat]=9; accion(A_SI); for(i=0;i<25;i++){ cuadro(c); bombea(); Sleep(20);} foto(d,c,"Z:\\tmp\\tt\\aj3.raw"); assert(!cierres); accion(A_SI); bombea(); assert(cierres==1&&!abierto); puts("ok salir pide confirmacion y luego cierra la ventana con normalidad"); RegDeleteKeyA(HKEY_CURRENT_USER,CLAVE_J);
 quiero[T_ROT]=1; useStance=1; mListo=1; nFalta=0; stanceKey=29; tMando=1000; estilo=2; AJUSTES[1].val=3; char n_[64]; ID3D11RenderTargetView*rv; ID3D11Texture2D*bb; IDXGISwapChain_GetBuffer(c,0,&IID_ID3D11Texture2D,(void**)&bb); ID3D11Device_CreateRenderTargetView(d,(void*)bb,0,&rv); float azul[4]={.33f,.42f,.55f,1};
 for(i=0;i<60;i++){ crouchReady=agaCerca=GetTickCount64(); avi[0]=0; cuadro(c); } assert(rotA==0); puts("ok sin el HUD del juego no hay rotulo: menus, mapa, escenas"); for(int L=0;L<NI;L++) for(int k=0;k<2;k++){ AJUSTES[0].val=L+1; agachado=k; stanceMode=L%3; if(L==3&&k)stanceMode=AGA_LT; if(L==4&&k){tTecla=2000;} else tTecla=0; for(i=0;i<40;i++){ crouchReady=agaCerca=RO_HudP=GetTickCount64(); avi[0]=0; ID3D11DeviceContext_ClearRenderTargetView(x,rv,azul); cuadro(c); bombea(); } sprintf(n_,"Z:\\tmp\\tt\\rot%d_%d.raw",L,k); foto(d,c,n_); } assert(rotA>.9f); Sleep(300); for(i=0;i<60;i++) cuadro(c); assert(rotA==0); puts("ok al abrir un menu se quita"); RO_HudP=GetTickCount64(); agaCerca=0; agachado=0; rotToca(0); for(i=0;i<20;i++) cuadro(c); assert(rotA==0); puts("ok sin nadie cerca no molesta"); agaTapado=1; for(i=0;i<60;i++) cuadro(c); assert(rotA==0); puts("ok el rotulo aparece y se quita"); return 0; }
