/* The language option against copies of the two localization.lang seen in real installs, and the registry of Wine */
#define CARPETA_J L"Z:\\tmp\\tt\\jg"
#define main main_
#include "gen/trucos.c"
#undef main
#include <assert.h>
static void pon_(const wchar_t *f,const void*b,int n){ wchar_t z[MAX_PATH]; DWORD k; rutaJ(z,f); SetFileAttributesW(z,FILE_ATTRIBUTE_NORMAL); HANDLE h=CreateFileW(z,GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0); WriteFile(h,b,n,&k,0); CloseHandle(h); }
static void quita(const wchar_t*f){ wchar_t z[MAX_PATH]; rutaJ(z,f); DeleteFileW(z); }
int main(void){ static const unsigned char ASIA[14]={'L','A','N','G',1,0,0,0x0a,0x42,0,0,2,2,1},OCC[14]={'L','A','N','G',1,0,0x34,0x23,0x3e,0,4,3,0x2e,1}; unsigned char b[32]; static char forja[9<<20]; int i;
 memcpy(forja+0x1b782,"LocalizationPackage_Spanish(Spain)",35); memcpy(forja+0x1bcc2,"LocalizationPackage_Korean",27); memcpy(forja+0x1c000,"LocalizationPackage_Italian_Subtitles",38); pon_(L"DataPC.forge",forja,sizeof forja); pon_(L"sounddata\\PC_DX11\\sounds_spa.pck","x",1);
 RegDeleteKeyA(HKEY_CURRENT_USER,CLAVE_J); quita(L"localization.lang.ro-original"); assert(idiomaJ(-1)==0&&idiomaJ(9)==9); puts("ok sin nada escrito: el que usa el juego");
 pon_(L"localization.lang",ASIA,14); assert(ponIdiomaJ(1)&&idiomaJ(0)==1); assert(leeF(L"localization.lang",b,32)==14&&gordo(b+5)==0xa4a&&gordo(b+9)==0x20a&&b[13]==1&&!memcmp(b,"LANG\1",5)); assert(leeF(L"localization.lang.ro-original",b,32)==14&&!memcmp(b,ASIA,14)); puts("ok edicion asiatica: espanol permitido con voces, original guardado");
 { char z[64]; DWORD l=64; HKEY k; RegOpenKeyExA(HKEY_CURRENT_USER,CLAVE_J,0,KEY_READ,&k); assert(!RegQueryValueExA(k,"SubtitlesLanguage",0,0,(BYTE*)z,&l)&&!strcmp(z,"Spanish")&&l==8); RegCloseKey(k); } puts("ok subtitulos tambien");
 assert(ponIdiomaJ(10)); leeF(L"localization.lang.ro-original",b,32); assert(!memcmp(b,ASIA,14)); puts("ok otro cambio no pisa el original");
 assert(!ponIdiomaJ(4)&&idiomaJ(0)==10); puts("ok un idioma sin instalar se rechaza y no cambia nada");
 pon_(L"localization.lang",OCC,14); quita(L"localization.lang.ro-original"); assert(ponIdiomaJ(1)); leeF(L"localization.lang",b,32); assert(!memcmp(b,OCC,14)&&leeF(L"localization.lang.ro-original",b,32)==-1); puts("ok edicion occidental: el archivo no se toca");
 pon_(L"localization.lang","LANG\2raro",9); assert(!ponIdiomaJ(10)&&idiomaJ(0)==1); leeF(L"localization.lang",b,32); assert(!memcmp(b,"LANG\2raro",9)); puts("ok un archivo desconocido se deja como esta");
 quita(L"localization.lang"); assert(ponIdiomaJ(1)); puts("ok sin archivo, solo registro"); for(i=0;i<NI;i++) assert(DEL_JUEGO[IDI[i].id]==i); puts("ok los 12 idiomas casan con los del juego"); RegDeleteKeyA(HKEY_CURRENT_USER,CLAVE_J); return 0; }
