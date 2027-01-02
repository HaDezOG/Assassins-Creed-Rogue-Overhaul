// Lo que el jugador eligio no se pierde: sus ajustes y los mods que tenia encendidos se guardan en Documentos\RogueOverhaul\Settings, y vuelven al instalar de nuevo.
// Y lo nuestro que falte o sea de otra revision se repone antes de jugar.
static wstring keepDir() { return baseDir() + L"\\Settings"; }
static wstring pget(const wchar_t *k) { wchar_t z[600]; GetPrivateProfileStringW(L"Setup", k, L"", z, 600, pf().c_str()); return z; }
static void pset(const wchar_t *k, const wstring &v) { WritePrivateProfileStringW(L"Setup", k, v.c_str(), pf().c_str()); }
static void saveProfile() { if (game.empty()) return; mkdirs(keepDir()); for (auto &f : FILES) if (f.keep && ends(f.rel, L".ini") && isFile(game + L"\\" + f.rel)) { string d; if (readAll(game + L"\\" + f.rel, d, 1 << 20) && !d.empty()) writeAll(keepDir() + L"\\" + leaf(f.rel), d.data(), d.size()); } }
static bool ownIni(const File &f, string &d) { return f.keep && ends(f.rel, L".ini") && readAll(keepDir() + L"\\" + leaf(f.rel), d, 1 << 20) && !d.empty(); }
static int modFlip(const wstring &slug); static void loadMods();
static void setParts(bool on) { int m = low(pget(L"Game")) == low(game) ? _wtoi(pget(L"Parts").c_str()) : 0; m &= ~(1 << FUERA | 1 << PUNT); for (int i = 0; i < NMOD; i++) if (!fuera_(i) && (sel[i] || (on && !i))) m = on ? m | 1 << i : m & ~(1 << i); pset(L"Parts", std::to_wstring(m)); pset(L"Game", game); }
