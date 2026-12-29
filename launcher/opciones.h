// Pantalla de opciones: cada fila es un ajuste que ya existe en los .ini del mod. Aqui solo se leen y se escriben; lo que no se conoce no se toca.
struct Val { const wchar_t *v; int txt; const wchar_t *name; }; // lo que se escribe y como se llama
struct Opt { int name, part; vector<Val> v; };
static const vector<Opt> &opts() { static const vector<Opt> o = {
  { O_RED, 1, { { L"0", W_OFF, 0 }, { L"2", W_ALL, 0 }, { L"1", W_SHAY, 0 } } },
  { O_FPS, 6, { { L"-1", W_GAME, 0 }, { L"60", 0, L"60 FPS" }, { L"100", 0, L"100 FPS" }, { L"120", 0, L"120 FPS" }, { L"144", 0, L"144 FPS" }, { L"0", W_FREE, 0 } } },
  { O_MAP, 2, { { L"0", W_GAME, 0 }, { L"1", W_SEA, 0 }, { L"2", W_DARK, 0 }, { L"3", W_CLAS, 0 } } },
  { O_HUD, 2, { { L"0", W_OFF, 0 }, { L"1", W_ON, 0 } } }, { O_TIT, 2, { { L"0", W_OFF, 0 }, { L"1", W_ON, 0 } } }, { O_PAU, 2, { { L"0", W_OFF, 0 }, { L"1", W_ON, 0 } } },
  { O_BTN, 1, { { L"0", W_AUTO, 0 }, { L"1", 0, L"Xbox" }, { L"2", 0, L"DualSense" }, { L"3", 0, L"PlayStation" }, { L"4", 0, L"Nintendo" } } },
  { O_PTR, 2, { { L"0", W_OFF, 0 }, { L"1", W_ON, 0 } } }, { O_AUTO, 0, { { L"0", W_OFF, 0 }, { L"1", W_ON, 0 } } } }; return o; }
enum { NOPT = 9, NSW = 7 };
static const wchar_t *CHI = L"plugins\\AC-Rogue-Cheats.ini", *BGI = L"plugins\\AC-Rogue-Menu-Background.ini", *PFI = L"plugins\\AC.Rogue.PatchFix.ini";
static wstring iniG(const wchar_t *f, const wchar_t *s, const wchar_t *k, const wchar_t *d) { wchar_t z[64]; GetPrivateProfileStringW(s, k, d, z, 64, (game + L"\\" + f).c_str()); wstring w = z; while (!w.empty() && w.back() == L' ') w.pop_back(); return w; }
static bool iniS(const wchar_t *f, const wchar_t *s, const wchar_t *k, const wstring &v) { return !!WritePrivateProfileStringW(s, k, v.c_str(), (game + L"\\" + f).c_str()); }
static bool yes(const wstring &w) { wstring l = low(w); return l == L"true" || l == L"1" || l == L"yes" || l == L"on"; }
static wstring optGet(int name) {
  switch (name) { case O_AUTO: return autoOn() ? L"1" : L"0"; case O_RED: return _wtoi(iniG(BGI, L"Weapons", L"RedBlades", L"0").c_str()) > 1 ? L"2" : _wtoi(iniG(CHI, L"Menu", L"RedBlades", L"0").c_str()) ? L"1" : L"0"; case O_FPS: return yes(iniG(PFI, L"Hooks", L"FPSUnlock", L"false")) ? std::to_wstring(_wtoi(iniG(PFI, L"FPS", L"Target", L"0").c_str())) : wstring(L"-1");
    case O_BTN: return _wtoi(iniG(CHI, L"Menu", L"Follow", L"1").c_str()) ? wstring(L"0") : std::to_wstring(_wtoi(iniG(CHI, L"Menu", L"Buttons", L"0").c_str())); case O_MAP: return std::to_wstring(_wtoi(iniG(BGI, L"HUD", L"ChartMinimap", L"2").c_str()));
    default: { const wchar_t *s = name == O_HUD ? L"HUD" : L"Menu", *k = name == O_HUD ? L"Colours" : name == O_TIT ? L"RedEmblem" : name == O_PAU ? L"PauseMenu" : L"TemplarPointer"; return _wtof(iniG(BGI, s, k, L"1").c_str()) > 0 ? L"1" : L"0"; } } }
static bool optSet(int name, const wstring &v) {
  switch (name) { case O_AUTO: sset(L"Auto", v); return true; case O_RED: return iniS(CHI, L"Menu", L"RedBlades", v == L"1" ? L"1" : L"0") && iniS(BGI, L"Weapons", L"RedBlades", v == L"2" ? L"2" : L"0"); case O_FPS: if (v == L"-1") return iniS(PFI, L"Hooks", L"FPSUnlock", L"false"); return iniS(PFI, L"FPS", L"Target", v) && iniS(PFI, L"Hooks", L"FPSUnlock", L"true");
    case O_BTN: return iniS(CHI, L"Menu", L"Follow", v == L"0" ? L"1" : L"0") && iniS(CHI, L"Menu", L"Buttons", v); case O_MAP: return iniS(BGI, L"HUD", L"ChartMinimap", v);
    default: return iniS(BGI, name == O_HUD ? L"HUD" : L"Menu", name == O_HUD ? L"Colours" : name == O_TIT ? L"RedEmblem" : name == O_PAU ? L"PauseMenu" : L"TemplarPointer", v); } }
static int optAt(const Opt &o) { wstring g = optGet(o.name); for (size_t i = 0; i < o.v.size(); i++) if (g == o.v[i].v) return (int)i; return -1; }
static wstring optText(const Opt &o) { int i = optAt(o); if (i < 0) return optGet(o.name); return o.v[i].txt ? T(o.v[i].txt) : o.v[i].name; }
static bool optCan(const Opt &o) { return !o.part || (st.part[o.part] != S_MISS && isFile(game + L"\\" + (o.part == 1 ? CHI : o.part == 6 ? PFI : BGI))); }
static bool optNext(int k) { auto &o = opts()[k]; int i = (optAt(o) + 1) % (int)o.v.size(); bool ok = optSet(o.name, o.v[i].v) && optGet(o.name) == o.v[i].v; note("Option " + u8(o.name < NULTIMO ? T6[0][o.name - NTODO] : T7[0][o.name - NULTIMO]) + " = " + u8(optGet(o.name)) + (ok ? "" : ", not written")); return ok; }
// interruptores de lo instalado: 1 a 6 son plugins (se renombran a .ro-off), 7 es el inicio rapido
static wstring swRel(int p) { for (auto &f : FILES) if (f.part == p && ends(f.rel, L".asi")) return f.rel; return L""; }
static bool swHas(int p) { if (p == NMOD) return !intro(false).empty() || !intro(true).empty(); wstring r = game + L"\\" + swRel(p); return isFile(r) || isFile(r + OFFX); }
static bool swOn(int p) { return p == NMOD ? intro(false).empty() && !intro(true).empty() : isFile(game + L"\\" + swRel(p)); }
static int swFlip(int p) { if (!swHas(p)) { msg = T(M_NOTHING); return 2; } Tx t; bool ok = t.begin(), on = swOn(p); if (p == NMOD) { for (auto &v : intro(on)) if (ok) { wstring b = on ? v.substr(0, v.size() - wcslen(OFFX)) : v + OFFX; ok = there(game + L"\\" + b) ? t.take(v) : t.move(v, b); } } else { wstring r = swRel(p); if (ok) ok = on ? t.move(r, r + OFFX) : t.move(r + OFFX, r); } return result(t, ok); }
