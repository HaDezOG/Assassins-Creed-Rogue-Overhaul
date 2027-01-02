// HaDezOG Adaptive Controller System: what the hand feels. Resistance of the triggers of a DualSense, and vibration for any. It knows nothing of any game: each one says what has happened (an Event) and this decides what reaches the controller.
// The bytes of each effect follow what is public about the DualSense (the Linux driver hid-playstation for the report; the description of the effects by Nielk1, MIT, for the modes). This code is our own. MIT, HaDezOG
#pragma once
#include <cstring>
#include <cstdint>
namespace fw::hacs {
typedef unsigned char B8; struct Fx { B8 b[11]; bool operator==(const Fx &o) const { return !memcmp(b, o.b, 11); } };
constexpr int TOPE = 6; // of 8: no effect asks for more, whatever it is told
inline int fuerza(int f, int pct) { f = (f * pct + 50) / 100; return f < 0 ? 0 : f > TOPE ? TOPE : f; }
inline Fx suelto() { return {{5}}; }
// the same resistance from one tenth of the way (0 to 9) on
inline Fx resiste(int desde, int f) { Fx x = suelto(); if (f <= 0 || desde < 0 || desde > 9) return x; if (f > TOPE) f = TOPE; unsigned z = 0, v = 0; for (int i = desde; i < 10; i++) { z |= 1u << i; v |= (unsigned)(f - 1) << (3 * i); } x = {{0x21, (B8)z, (B8)(z >> 8), (B8)v, (B8)(v >> 8), (B8)(v >> 16), (B8)(v >> 24)}}; return x; }
// harder and harder, from a to b
inline Fx crece(int desde, int hasta, int a, int b) { Fx x = suelto(); if (desde < 0 || hasta > 9 || desde >= hasta || b <= 0) return x; if (b > TOPE) b = TOPE; if (a < 1) a = 1; if (a > b) a = b; unsigned z = 0, v = 0; for (int i = desde; i < 10; i++) { int f = i >= hasta ? b : a + (b - a) * (i - desde) / (hasta - desde); z |= 1u << i; v |= (unsigned)(f - 1) << (3 * i); } x = {{0x21, (B8)z, (B8)(z >> 8), (B8)v, (B8)(v >> 8), (B8)(v >> 16), (B8)(v >> 24)}}; return x; }
// a point that holds and then gives way at once: a trigger. From 2 to 7, until 8 at most
inline Fx salta(int desde, int hasta, int f) { Fx x = suelto(); if (f <= 0 || desde < 2 || desde > 7 || hasta <= desde || hasta > 8) return x; if (f > TOPE) f = TOPE; unsigned z = 1u << desde | 1u << hasta; x = {{0x25, (B8)z, (B8)(z >> 8), (B8)(f - 1)}}; return x; }
// it shakes under the finger, times a second
inline Fx tiembla(int desde, int f, int hz) { Fx x = suelto(); if (f <= 0 || hz <= 0 || desde < 0 || desde > 9) return x; if (f > TOPE) f = TOPE; if (hz > 60) hz = 60; unsigned z = 0, v = 0; for (int i = desde; i < 10; i++) { z |= 1u << i; v |= (unsigned)(f - 1) << (3 * i); } x = {{0x26, (B8)z, (B8)(z >> 8), (B8)v, (B8)(v >> 8), (B8)(v >> 16), (B8)(v >> 24), 0, 0, (B8)hz}}; return x; }
// ---- what is going on, and for how long ----
struct Perfil { const char *n; int gat, vib; }; // %
inline const Perfil PERFILES[] = {{"Original", 0, 0}, {"Suave", 25, 30}, {"Equilibrado", 45, 50}, {"Inmersivo", 65, 70}, {"Cinematografico", 50, 60}};
struct Golpe { int prio; B8 grande, chico; uint64_t hasta; }; struct Sale { B8 grande = 0, chico = 0; Fx l = suelto(), r = suelto(); bool operator==(const Sale &o) const { return grande == o.grande && chico == o.chico && l == o.l && r == o.r; } };
class Mezcla { static constexpr int N = 8; Golpe g[N]; int n = 0; Fx l = suelto(), r = suelto(); uint64_t hl = 0, hr = 0; public: bool parado = false;
  // nothing lasts more than this by itself: 20 s the resistance, 1.5 s the vibration. Who wants it longer says it again
  void gatillo(bool der, const Fx &f, uint64_t t, unsigned ms = 20000) { if (ms > 20000) ms = 20000; (der ? r : l) = f; (der ? hr : hl) = t + ms; }
  void golpe(int prio, int grande, int chico, uint64_t t, unsigned ms) { if (ms > 1500) ms = 1500; auto c = [](int v) { return (B8)(v < 0 ? 0 : v > 255 ? 255 : v); }; Golpe x{prio, c(grande), c(chico), t + ms}; if (n < N) { g[n++] = x; return; } int k = 0; for (int i = 1; i < N; i++) if (g[i].prio < g[k].prio) k = i; if (g[k].prio <= prio) g[k] = x; }
  void nada() { n = 0; l = r = suelto(); hl = hr = 0; }
  // what has to reach the controller now. Of what shakes, only what matters most
  Sale ahora(uint64_t t) { Sale s; if (parado) { nada(); return s; } int p = -1, k = 0; for (int i = 0; i < n; i++) if (g[i].hasta > t) { g[k++] = g[i]; if (g[i].prio > p) p = g[i].prio; } n = k; for (int i = 0; i < n; i++) if (g[i].prio == p) { if (g[i].grande > s.grande) s.grande = g[i].grande; if (g[i].chico > s.chico) s.chico = g[i].chico; } if (hl > t) s.l = l; if (hr > t) s.r = r; return s; }
  uint64_t proximo(uint64_t t) const { uint64_t m = ~0ull; for (int i = 0; i < n; i++) if (g[i].hasta > t && g[i].hasta < m) m = g[i].hasta; if (hl > t && hl < m) m = hl; if (hr > t && hr < m) m = hr; return m; } }; // when it has to be looked at again
}
