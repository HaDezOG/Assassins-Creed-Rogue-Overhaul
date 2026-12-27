#ifndef ROGUE_RED_BLADES_MODE_H
#define ROGUE_RED_BLADES_MODE_H
/* A single atlas owner is selected at startup. The game may stream an atlas
 * more than once; never stack two tinting hooks on that same texture. */
enum RogueRedOwner { ROGUE_RED_NONE, ROGUE_RED_HUD, ROGUE_RED_STANDALONE, ROGUE_RED_EXPERIMENTAL };
static inline enum RogueRedOwner rogue_red_owner(int debug, int player_only,
                                                int requested, int hud, int standalone) {
    if (!requested) return ROGUE_RED_NONE;
    if (debug && player_only) return ROGUE_RED_EXPERIMENTAL;
    if (hud) return ROGUE_RED_HUD;
    if (standalone) return ROGUE_RED_STANDALONE;
    return ROGUE_RED_NONE;
}
#ifdef _WIN32
#include <windows.h>
#include <wchar.h>
static inline int rogue_sibling(wchar_t *out, size_t cap, const wchar_t *module, const wchar_t *name) {
    const wchar_t *slash = wcsrchr(module,L'\\');
    size_t len = slash ? (size_t)(slash - module + 1) : 0, n = wcslen(name);
    if (len + n >= cap) return 0;
    wmemcpy(out,module,len); wmemcpy(out+len,name,n+1); return 1;
}
static inline enum RogueRedOwner rogue_red_config(const wchar_t *module) {
    wchar_t p[MAX_PATH]; int debug=0, hud=0, standalone=0, only=0, want=0;
    if (rogue_sibling(p,MAX_PATH,module,L"AC-Rogue-Menu-Background.asi")) hud = GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES;
    if (rogue_sibling(p,MAX_PATH,module,L"AC-Rogue-Red-Blades.asi")) standalone = GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES;
    if (rogue_sibling(p,MAX_PATH,module,L"AC-Rogue-Cheats.asi")) debug = GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES;
    if (rogue_sibling(p,MAX_PATH,module,L"AC-Rogue-Menu-Background.ini")) {
        hud = hud && GetPrivateProfileIntW(L"Game",L"Enabled",1,p);
        want = GetPrivateProfileIntW(L"Weapons",L"RedBlades",0,p) || standalone;
    }
    if (debug && rogue_sibling(p,MAX_PATH,module,L"AC-Rogue-Cheats.ini")) {
        only = GetPrivateProfileIntW(L"Compatibility",L"PlayerOnlyRedBlades",0,p);
        want = GetPrivateProfileIntW(L"Menu",L"RedBlades",want,p) != 0;
    }
    return rogue_red_owner(debug,only,want,hud,standalone);
}
#endif
#endif
