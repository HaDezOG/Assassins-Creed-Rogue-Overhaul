// Mods que cambian archivos .forge, sin AnvilToolkit y sin rehacer el archivo.
// Lo nuevo se escribe al final y el indice apunta alli: los datos originales no se tocan nunca. Antes se guarda como estaba el indice, y quitarlo deja el archivo identico, byte a byte.
// El formato (contenedor "scimitar" 27, bloques LZO1X y suma tipo Adler) es el mismo que ya usa el traje templario de este mod.
typedef unsigned long long U64;
static const BYTE FMAG[8] = { 0x33, 0xaa, 0xfb, 0x57, 0x99, 0xfa, 0x04, 0x10 };
template <class V> static V at_(const string &s, size_t p) { V v = 0; if (p + sizeof v <= s.size()) memcpy(&v, &s[p], sizeof v); return v; }
template <class V> static void put_(string &s, size_t p, V v) { memcpy(&s[p], &v, sizeof v); }
static DWORD fsum(const BYTE *b, size_t n) { DWORD x = 0, y = 0; for (size_t i = 0; i < n;) { size_t f = std::min(n, i + 3800); for (; i < f; i++) { x += b[i]; y += x; } x %= 65521; y %= 65521; } return y << 16 | x; }
static bool lzoOut(const BYTE *s, size_t ns, BYTE *o, size_t no) { // LZO1X
  size_t i = 0, p = 0, n = 0, t, d, st = 0, e; if (ns < 3) return false; auto more = [&](size_t b) { n = 0; while (i < ns && !s[i]) { n += 255; i++; } if (i >= ns) return false; n += b + s[i++]; return true; }; auto lit = [&](size_t k) { if (i + k > ns || p + k > no) return false; memcpy(o + p, s + i, k); p += k; i += k; return true; }; auto cop = [&](size_t dd, size_t k) { if (dd > p || p + k > no) return false; while (k--) { o[p] = o[p - dd]; p++; } return true; };
  if (s[0] > 17) { t = s[0] - 17; i = 1; if (!lit(t)) return false; st = t < 4 ? t : 4; }
  for (;;) { if (i + 3 > ns) return false; t = s[i++];
    if (t < 16) { if (!st) { if (!t) { if (!more(15)) return false; t = n; } if (!lit(t + 3)) return false; st = 4; continue; } if (st < 4) { d = 1 + (t >> 2) + (s[i++] << 2); n = 2; } else { d = 2049 + (t >> 2) + (s[i++] << 2); n = 3; } if (!cop(d, n)) return false; st = t & 3; if (!lit(st)) return false; continue; }
    if (t >= 64) { d = 1 + ((t >> 2) & 7) + (s[i++] << 3); if (!cop(d, (t >> 5) + 1)) return false; st = t & 3; if (!lit(st)) return false; continue; }
    bool far_ = t < 32; n = far_ ? t & 7 : t & 31; if (!n && !more(far_ ? 7 : 31)) return false; if (i + 2 > ns) return false; e = s[i] | s[i + 1] << 8; i += 2; d = e >> 2; if (far_) { d += (t & 8) << 11; if (!d) break; d += 16384; } else d++; if (!cop(d, n + 2)) return false; st = e & 3; if (!lit(st)) return false; }
  return p == no; }
static string lzoIn(const BYTE *s, size_t ns) { // LZO1X, voraz, para trozos de hasta 32 KB
  string o; o.reserve(ns + ns / 16 + 64); static WORD tab[1 << 14]; memset(tab, 0, sizeof tab); size_t i = 0, a = 0; auto w = [&](size_t v) { o += (char)(BYTE)v; };
  auto lits = [&](size_t t) { if (!t) return; if (o.empty() && t <= 238) w(17 + t); else if (!o.empty() && t <= 3) o[o.size() - 2] |= (char)t; else if (t <= 18) w(t - 3); else { size_t k = t - 18; w(0); while (k > 255) { k -= 255; w(0); } w(k); } o.append((const char *)s + a, t); };
  while (i + 4 <= ns) { DWORD v; memcpy(&v, s + i, 4); DWORD h = (v * 2654435761u) >> 18; size_t m = tab[h]; tab[h] = (WORD)(i + 1); DWORD u = 0; if (m) memcpy(&u, s + m - 1, 4); if (!m || u != v) { i++; continue; } m--; size_t d = i - m, n = 4; while (i + n < ns && s[m + n] == s[i + n]) n++; lits(i - a);
    if (n <= 8 && d <= 0x800) { size_t k = d - 1; w((n - 1) << 5 | (k & 7) << 2); w(k >> 3); }
    else { size_t k, b, z; if (d <= 0x4000) { k = d - 1; b = 32; z = 33; } else { k = d - 0x4000; b = 16 | (k >> 11 & 8); z = 9; k &= 0x3fff; } if (n <= z) w(b | (n - 2)); else { size_t q = n - z; w(b); while (q > 255) { q -= 255; w(0); } w(q); } w((k << 2) & 255); w(k >> 6); }
    for (size_t q = i + 1; q < i + n && q + 4 <= ns; q += n > 64 ? 7 : 1) { memcpy(&v, s + q, 4); tab[(v * 2654435761u) >> 18] = (WORD)(q + 1); } i += n; a = i; }
  lits(ns - a); w(17); w(0); w(0); return o; }

/* un bloque: cabecera de 17 bytes, tabla de tamanos y los trozos. La suma no se exige: AnvilToolkit escribe otra y el juego no la mira; lo que vale es que se descomprima entero */
struct Blk { size_t p = 0, end = 0; int n = 0; string d; };
static bool blkRead(const string &b, size_t p, Blk &k) { if (p + 17 > b.size() || memcmp(&b[p], FMAG, 8)) return false; k.p = p; k.n = at_<WORD>(b, p + 15); size_t q = p + 17 + k.n * 4, tot = 0; for (int i = 0; i < k.n; i++) tot += at_<WORD>(b, p + 17 + i * 4); k.d.resize(tot); size_t x = 0; for (int i = 0; i < k.n; i++) { size_t u = at_<WORD>(b, p + 17 + i * 4), c = at_<WORD>(b, p + 19 + i * 4); if (q + 4 + c > b.size()) return false; if (u == c) memcpy(&k.d[x], &b[q + 4], c); else if (!lzoOut((const BYTE *)&b[q + 4], c, (BYTE *)&k.d[x], u)) return false; x += u; q += 4 + c; } k.end = q; return true; }
static void blkSums(string &b, const Blk &k) { size_t q = k.p + 17 + k.n * 4; for (int i = 0; i < k.n; i++) { size_t c = at_<WORD>(b, k.p + 19 + i * 4); put_<DWORD>(b, q, fsum((const BYTE *)&b[q + 4], c)); q += 4 + c; } }
static bool blkMake(const string &b, const Blk &k, const string &d, string &o) { // los trozos que no cambian se copian como estan
  const size_t Z = 0x8000; size_t n = (d.size() + Z - 1) / Z, h = o.size(); if (n > 65535) return false; o.append(b, k.p, 15); WORD c2 = (WORD)n; o.append((const char *)&c2, 2); size_t tab = o.size(); o.append(n * 4, 0); size_t q = k.p + 17 + k.n * 4, x = 0; bool same = true; (void)h;
  for (size_t i = 0; i < n; i++) { size_t u = std::min(Z, d.size() - i * Z); size_t ou = 0, oc = 0; if ((int)i < k.n) { ou = at_<WORD>(b, k.p + 17 + i * 4); oc = at_<WORD>(b, k.p + 19 + i * 4); } if (x != i * Z) same = false; bool keep = same && ou == u && !memcmp(&d[i * Z], &k.d[x], u); WORD t[2] = { (WORD)u, 0 };
    if (keep) { t[1] = (WORD)oc; o.append(b, q, 4 + oc); } else { string c = lzoIn((const BYTE *)&d[i * Z], u); if (c.size() >= u) c.assign(d, i * Z, u); DWORD s = fsum((const BYTE *)c.data(), c.size()); t[1] = (WORD)c.size(); o.append((const char *)&s, 4); o += c; } memcpy(&o[tab + i * 4], t, 4); if ((int)i < k.n) { q += 4 + oc; x += ou; } }
  return true; }

/* un .data: varios archivos seguidos, con su lista delante */
struct Inner { size_t p, sz, c; DWORD type, len; string name; U64 id; };
struct Data { string raw; Blk a, d; vector<Inner> f; };
static bool dataRead(Data &x) { size_t p = 0; while (p < 64 && (p + 8 > x.raw.size() || memcmp(&x.raw[p], FMAG, 8))) p++; if (p == 64 || !blkRead(x.raw, p, x.a) || !blkRead(x.raw, x.a.end, x.d)) return false; const string &A = x.a.d, &D = x.d.d; size_t n = at_<WORD>(A, 0), q = 0; if (!n || A.size() < 2 + n * 14) return false;
  x.f.clear(); for (size_t i = 0; i < n; i++) { Inner e; e.id = at_<U64>(A, 2 + i * 14); e.sz = at_<DWORD>(A, 10 + i * 14); e.p = q; e.type = at_<DWORD>(D, q); e.len = at_<DWORD>(D, q + 4); DWORD nl = at_<DWORD>(D, q + 8); if (e.sz > D.size() || q + e.sz > D.size() || nl > 512 || 12 + (size_t)nl + e.len > e.sz) return false; e.name = D.substr(q + 12, nl); e.c = q + 12 + nl; x.f.push_back(e); q += e.sz; } return q == D.size(); }
struct Swap { int idx; string name, body; }; // idx < 0: por nombre
static int dataSwap(const Data &x, const vector<Swap> &w, string &out) { // 0 bien, 1 no casa con este juego
  string A = x.a.d, D; std::vector<const Swap *> r(x.f.size(), nullptr); for (auto &s : w) { int k = -1; if (s.idx >= 0 && s.idx < (int)x.f.size() && x.f[s.idx].name == s.name) k = s.idx; else { for (size_t i = 0; i < x.f.size(); i++) if (x.f[i].name == s.name && at_<DWORD>(s.body, 10) == x.f[i].type) { if (k >= 0) return 1; k = (int)i; } } if (k < 0) return 1;
    auto &e = x.f[k]; size_t extra = e.sz - 12 - e.name.size() - e.len; if (s.body.size() < 14 || s.body.size() <= extra || memcmp(&s.body[0], &x.d.d[e.c], extra) || at_<U64>(s.body, extra + 1) != e.id || at_<DWORD>(s.body, extra + 9) != e.type) return 1; r[k] = &s; }
  D.reserve(x.d.d.size() + (1 << 20)); for (size_t i = 0; i < x.f.size(); i++) { auto &e = x.f[i]; if (!r[i]) { D.append(x.d.d, e.p, e.sz); continue; } size_t extra = e.sz - 12 - e.name.size() - e.len, z = D.size(); D.append(x.d.d, e.p, 12 + e.name.size()); put_<DWORD>(D, z + 4, (DWORD)(r[i]->body.size() - extra)); D += r[i]->body; put_<DWORD>(A, 10 + i * 14, (DWORD)(D.size() - z)); }
  out.assign(x.raw, 0, x.a.p); if (!blkMake(x.raw, x.a, A, out) || !blkMake(x.raw, x.d, D, out)) return 1; out.append(x.raw, x.d.end, string::npos); Data v; v.raw = out; return dataRead(v) && v.d.d == D && v.a.d == A ? 0 : 1; }

/* el contenedor */
struct FE { U64 pos, id, tab, nam; DWORD sz; int idx; string name; };
struct Forge {
  HANDLE h = INVALID_HANDLE_VALUE; vector<FE> e; U64 size = 0;
  ~Forge() { shut(); } void shut() { if (h != INVALID_HANDLE_VALUE) CloseHandle(h); h = INVALID_HANDLE_VALUE; }
  bool rd(U64 p, void *b, DWORD n) { LARGE_INTEGER q; q.QuadPart = p; DWORD g; return SetFilePointerEx(h, q, 0, FILE_BEGIN) && ReadFile(h, b, n, &g, 0) && g == n; }
  bool wr(U64 p, const void *b, DWORD n) { LARGE_INTEGER q; q.QuadPart = p; DWORD g; return SetFilePointerEx(h, q, 0, FILE_BEGIN) && WriteFile(h, b, n, &g, 0) && g == n; }
  bool cut(U64 n) { LARGE_INTEGER q; q.QuadPart = n; return SetFilePointerEx(h, q, 0, FILE_BEGIN) && SetEndOfFile(h); }
  bool open(const wstring &p, bool w) { shut(); e.clear(); h = CreateFileW(p.c_str(), GENERIC_READ | (w ? GENERIC_WRITE : 0), FILE_SHARE_READ | (w ? 0 : FILE_SHARE_WRITE), 0, OPEN_EXISTING, 0, 0); if (h == INVALID_HANDLE_VALUE) return false; LARGE_INTEGER z; if (!GetFileSizeEx(h, &z)) return false; size = z.QuadPart; string c(0x500, 0); if (size < 0x500 || !rd(0, &c[0], 0x500) || memcmp(&c[0], "scimitar", 9) || at_<DWORD>(c, 9) != 27) return false; U64 o = at_<U64>(c, 13); if (o > 0x4a0) return false; DWORD tot = at_<DWORD>(c, (size_t)o); if (tot > 200000) return false; U64 s = o + 0x2c; int g = 0;
    for (int k = 0; k < 64 && s && s != ~0ull; k++) { string b(0x30, 0), T, N; if (!rd(s, &b[0], 0x30)) return false; DWORD n = at_<DWORD>(b, 0); U64 t = at_<U64>(b, 8), m = at_<U64>(b, 0x20); if (n > tot) return false; T.resize(n * 20 + 1); N.resize(n * 0xc0 + 1); if (n && (!rd(t, &T[0], n * 20) || !rd(m, &N[0], n * 0xc0))) return false; for (DWORD i = 0; i < n; i++) { FE x; x.pos = at_<U64>(T, i * 20); x.id = at_<U64>(T, i * 20 + 8); x.sz = at_<DWORD>(T, i * 20 + 16); x.tab = t + i * 20; x.nam = m + i * 0xc0; x.idx = g + (int)i; const char *q = &N[i * 0xc0 + 0x2c]; x.name.assign(q, strnlen(q, 0x80)); if (x.pos + x.sz > size) return false; e.push_back(x); } g += n; s = at_<U64>(b, 0x10); }
    return e.size() == tot; }
  int find(int idx, const string &n) { if (idx >= 0 && idx < (int)e.size() && e[idx].name == n) return idx; int k = -1; for (size_t i = 0; i < e.size(); i++) if (e[i].name == n) { if (k >= 0) return -1; k = (int)i; } return k; }
};
/* el camino de vuelta: se escribe antes de tocar nada */
static wstring fUndo(const wstring &f) { return game + L"\\" + BK + L"\\forge\\" + f + L".undo"; }
static bool fRevert(const wstring &f) { // deja el .forge como estaba. Si Steam o Ubisoft lo repusieron mientras, no hay nada que deshacer
  wstring u = fUndo(f); string d; if (!isFile(u)) return true; if (!readAll(u, d) || d.size() < 28 || memcmp(&d[0], "ROFG", 4)) return false; U64 l0 = at_<U64>(d, 8), l1 = at_<U64>(d, 16); DWORD n = at_<DWORD>(d, 24); if (d.size() < 28 + n * 40ull) return false;
  Forge g; if (!g.open(game + L"\\" + f, true)) return !isFile(game + L"\\" + f); for (DWORD i = 0; i < n; i++) { size_t p = 28 + i * 40; U64 tab = at_<U64>(d, p), nam = at_<U64>(d, p + 8), now; if (tab + 20 > g.size || nam + 4 > g.size || !g.rd(tab, &now, 8)) continue; bool es = false; for (auto &x : g.e) es |= x.tab == tab && x.nam == nam; if (!es || now < l0 || now >= l1) continue; if (!g.wr(tab, &d[p + 16], 20) || !g.wr(nam, &d[p + 36], 4)) return false; }
  FlushFileBuffers(g.h); g.shut(); if (!g.open(game + L"\\" + f, true)) return false; bool left = false; for (auto &x : g.e) left |= x.pos >= l0; if (!left && g.size > l0 && g.size <= l1 && !g.cut(l0)) return false; FlushFileBuffers(g.h); g.shut(); return !!MoveFileExW(u.c_str(), (u + L"-done").c_str(), MOVEFILE_REPLACE_EXISTING); }
static bool fLive(const wstring &f) { string d; if (!readAll(fUndo(f), d) || d.size() < 68) return false; U64 l0 = at_<U64>(d, 8), l1 = at_<U64>(d, 16), now = 0; Forge g; g.h = CreateFileW((game + L"\\" + f).c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0); return g.h != INVALID_HANDLE_VALUE && g.rd(at_<U64>(d, 28), &now, 8) && now >= l0 && now < l1; }
struct FJob { int idx; string name; string whole; vector<Swap> in; }; // un .data entero, o archivos de dentro
static int fApply(const wstring &f, vector<FJob> &jobs) { // 0 bien, 1 no se pudo escribir, 2 no casa con este juego. Parte siempre del original
  if (!fRevert(f)) return 1; if (jobs.empty()) return 0; Forge g; if (!g.open(game + L"\\" + f, true)) return 1; U64 l0 = g.size, p = (l0 + 15) & ~15ull; vector<std::pair<int, string>> w;
  for (auto &j : jobs) { int k = g.find(j.idx, j.name); if (k < 0) return 2; Data x; x.raw.resize(g.e[k].sz); if (!g.rd(g.e[k].pos, &x.raw[0], g.e[k].sz)) return 1; if (!j.whole.empty()) { Data y; y.raw = j.whole; if (!dataRead(y) || y.f.empty() || y.f[0].id != g.e[k].id) return 2; blkSums(y.raw, y.a); blkSums(y.raw, y.d); x.raw = y.raw; } string o; if (!j.in.empty()) { if (!dataRead(x) || dataSwap(x, j.in, o)) return 2; } else o = x.raw; w.push_back({ k, o }); }
  U64 q = p; for (auto &x : w) q = (q + x.second.size() + 15) & ~15ull; string u = "ROFG"; u.append(4, 0); u.append((char *)&l0, 8); u.append((char *)&q, 8); DWORD n = (DWORD)w.size(); u.append((char *)&n, 4); for (auto &x : w) { auto &e = g.e[x.first]; string t(20, 0); if (!g.rd(e.tab, &t[0], 20)) return 1; u.append((char *)&e.tab, 8); u.append((char *)&e.nam, 8); u += t; string m(4, 0); if (!g.rd(e.nam, &m[0], 4)) return 1; u += m; }
  ULARGE_INTEGER fr; if (GetDiskFreeSpaceExW(game.c_str(), &fr, 0, 0) && fr.QuadPart < q - l0 + (16 << 20)) return 1; mkdirs(parent(fUndo(f))); if (!writeAll(fUndo(f), u.data(), u.size())) return 1;
  bool ok = true; U64 r = p; vector<U64> at; for (auto &x : w) { at.push_back(r); ok = ok && g.wr(r, x.second.data(), (DWORD)x.second.size()); r = (r + x.second.size() + 15) & ~15ull; } ok = ok && g.cut(q) && FlushFileBuffers(g.h); for (size_t i = 0; ok && i < w.size(); i++) { string b(w[i].second.size(), 0); ok = g.rd(at[i], &b[0], (DWORD)b.size()) && b == w[i].second; }
  for (size_t i = 0; ok && i < w.size(); i++) { auto &e = g.e[w[i].first]; string t(20, 0); DWORD z = (DWORD)w[i].second.size(); put_<U64>(t, 0, at[i]); put_<U64>(t, 8, e.id); put_<DWORD>(t, 16, z); ok = g.wr(e.tab, t.data(), 20) && g.wr(e.nam, &z, 4); } FlushFileBuffers(g.h); g.shut(); if (ok) { ok = g.open(game + L"\\" + f, false); g.shut(); } if (!ok) { fRevert(f); return 1; } return 0; }

/* lo que hay ahora mismo en un .forge, para reconocer un mod puesto a mano con otra herramienta */
static DWORD crc_(const string &d);
struct FP { Forge g; int last = -1; Data x;
  bool print(int di, const string &dn, int ii, const string &in, DWORD &len, DWORD &crc) { int k = g.find(di, dn); if (k < 0 || g.e[k].sz > 80u << 20) return false; if (last != k) { last = -1; x = Data(); x.raw.resize(g.e[k].sz); if (!g.rd(g.e[k].pos, &x.raw[0], g.e[k].sz) || !dataRead(x)) return false; last = k; }
    if (in.empty()) { len = (DWORD)x.d.d.size(); crc = crc_(x.d.d); return true; } int q = -1; if (ii >= 0 && ii < (int)x.f.size() && x.f[ii].name == in) q = ii; else for (size_t i = 0; i < x.f.size(); i++) if (x.f[i].name == in) { if (q >= 0) return false; q = (int)i; } if (q < 0) return false; auto &e = x.f[q]; string b = x.d.d.substr(e.c, e.sz - 12 - e.name.size()); len = (DWORD)b.size(); crc = crc_(b); return true; } };
