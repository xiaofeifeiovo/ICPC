#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

#ifndef TIME_LIMIT_SEC
#define TIME_LIMIT_SEC 4.35
#endif
#if defined(__GNUC__) && !defined(__clang__)
#define NOINL __attribute__((noinline, noclone))
#elif defined(__GNUC__)
#define NOINL __attribute__((noinline))
#else
#define NOINL
#endif

namespace sol {
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using u32 = uint32_t;
using i32 = int32_t;
using Clock = chrono::steady_clock;
using VI = vector<int>;
using VD = vector<double>;
using VP = vector<pair<int, int>>;
using VPD = vector<pair<double, int>>;
using VVI = vector<vector<int>>;

constexpr int MAXN = 500, WORDS = 8, MAXK = 64;
using Arr = array<int, MAXN + 2>;
template <class T> inline int vsz(const T& v) { return (int)v.size(); }
inline void topk(VPD& v, int k, bool s = false) {
  int n = vsz(v); if (k < n) nth_element(v.begin(), v.begin() + k, v.end());
  if (s) sort(v.begin(), v.begin() + min(k, n));
}
Clock::time_point G_START;
constexpr double TL = (double)TIME_LIMIT_SEC;
inline double elapsed_sec() { return chrono::duration<double>(Clock::now() - G_START).count(); }
inline double cap_add(double c, double d) { return min(c, elapsed_sec() + d); }

struct FastIn {
  static constexpr size_t SZ = 1 << 20;
  char b[SZ]; size_t i = 0, n = 0;
  inline char gc() { if (i >= n) { n = fread(b, 1, SZ, stdin); i = 0; if (!n) return 0; } return b[i++]; }
  inline i64 i64n() {
    char c = gc(); while (c && c <= ' ') c = gc();
    i64 v = 0; while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v;
  }
  inline i32 milli() {
    char c = gc(); while (c && c <= ' ') c = gc();
    i32 v = 0, f = 0; int d = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    if (c == '.') {
      c = gc();
      while (c >= '0' && c <= '9') { if (d < 3) { f = f * 10 + (c - '0'); ++d; } c = gc(); }
    }
    while (d < 3) { f *= 10; ++d; }
    return v * 1000 + f;
  }
};

struct Rng {
  u64 s[4];
  explicit Rng(u64 seed = 0x9e3779b97f4a7c15ULL) {
    auto sm = [](u64& x) { u64 z = (x += 0x9e3779b97f4a7c15ULL); z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL; return z ^ (z >> 31); };
    for (int i = 0; i < 4; ++i) s[i] = sm(seed);
  }
  static inline u64 rotl(u64 x, int k) { return (x << k) | (x >> (64 - k)); }
  inline u64 u64n() {
    const u64 r = rotl(s[1] * 5, 7) * 9, t = s[1] << 17;
    s[2] ^= s[0]; s[3] ^= s[1]; s[1] ^= s[2]; s[0] ^= s[3]; s[2] ^= t; s[3] = rotl(s[3], 45);
    return r;
  }
  inline int ri(int n) { return (int)(((u32)u64n() * (u64)n) >> 32); }
  inline int rr(int lo, int hi) { return lo + ri(hi - lo + 1); }
  inline double r01() { return (u64n() >> 11) * (1.0 / 9007199254740992.0); }
  inline double rlog() { double u = r01(); return log(u < 1e-18 ? 1e-18 : u); }
  // One draw: the high half picks the rank band, the low half the rank.
  inline int pick_cand(int cnt) {
    u64 x = u64n(); u32 r = (u32)(((x >> 32) * 100) >> 32);
    return (int)(((x & 0xFFFFFFFFULL) * (u32)min(r < 30 ? 1 : (r < 65 ? 4 : (r < 90 ? 12 : cnt)), cnt)) >> 32);
  }
};

struct Bits {
  u64 w[WORDS];
  inline void reset() { memset(w, 0, sizeof(w)); }
  inline void set(int i) { w[i >> 6] |= 1ULL << (i & 63); }
  inline void clr(int i) { w[i >> 6] &= ~(1ULL << (i & 63)); }
  inline bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
  inline void orw(const Bits& o, int nw) { for (int i = 0; i < nw; ++i) w[i] |= o.w[i]; }
  inline bool hit(const Bits& o, int nw) const { for (int i = 0; i < nw; ++i) if (w[i] & o.w[i]) return true; return false; }
  inline bool sub(const Bits& o, int nw) const { u64 a = 0; for (int i = 0; i < nw; ++i) a |= w[i] & ~o.w[i]; return a == 0; }
  inline int pop(int nw) const { int c = 0; for (int i = 0; i < nw; ++i) c += __builtin_popcountll(w[i]); return c; }
};

int N, M, NW;
i64 L0, B, C0, totO, totP, smith_cost = 0, dag_pair_lb = 0, Q_s = 0, U_s = 0;
double invB = 0.0, mu_lam = 0.0;
inline double cur_mu() { return (1.0 + mu_lam) * invB; }
i32 Q_i[MAXN + 1], S_mat[MAXN + 1][MAXN + 1];
int16_t R_mat[MAXN + 1][MAXN + 1];
i64 O[MAXN + 1], P[MAXN + 1], Pout[MAXN + 1], forced_ex[MAXN];
int origL[MAXN], origR[MAXN], L[MAXN], R[MAXN];
VP orig_edges;

Bits anc[MAXN], desc_[MAXN];
bool forbid_adj[MAXN][MAXN], is_pinned[MAXN], pos_pinned[MAXN + 2];
VI tout[MAXN], tin[MAXN], topo, unpinned_pos;
VP unpinned_spans;
int smith_ord[MAXN], smith_rk[MAXN], sidney_rk[MAXN], dag_lvl[MAXN], sid_ord[MAXN];
double pavO[MAXN];
bool has_pav_diff = false;
i64 sm_prefO[MAXN + 1], sm_prefP[MAXN + 1];
float meet_cost[MAXN][MAXN];
u64 zob[MAXN], zob2[MAXN];

double sym_ratio = 0.0, w_spread = 0.0, top_edge_gain = 0.0;
bool has_dag = false, intervals_tight = false, no_constraints = false, no_win = false, has_pinned = false, dense_pins = false, cost_matters = false, proved_exact = false;
int avg_win = 0, max_active = 0, pinned_cnt = 0;

int cand_out_cnt[MAXN], cand_in_cnt[MAXN];
int cand_out[MAXN][MAXK], cand_in[MAXN][MAXK];

bool has_best = false;
Arr best_pi;
i64 best_G = -1, best_E = 0, best_cost = numeric_limits<i64>::max();
long double best_pts = -1.0L;
double best_fast = -1e30;

int cd_two = 0, cd_cyc3 = 0, cd_3opt = 0;

NOINL long double compute_pts(i64 g, i64 e, i64 c) {
  if (U_s == 0) return 100.0L * expl(-(long double)c / (long double)B) * expl(-2.0e-6L * (long double)e);
  if (Q_s + g <= 0) return 0.0L;
  return 100.0L * ((long double)(Q_s + g) / (long double)U_s)
       * expl(-(long double)c / (long double)B) * expl(-2.0e-6L * (long double)e);
}
inline double fast_obj(i64 g, i64 e, i64 c) {
  i64 qg = Q_s + g;
  return (qg > 0 ? log((double)qg) : -30.0) - invB * c - 2.0e-6 * e;
}
NOINL bool better_val(i64 g1, i64 e1, i64 c1, i64 g0, i64 e0, i64 c0) {
  long double p1 = compute_pts(g1, e1, c1), p0 = compute_pts(g0, e0, c0);
  if (p1 > p0 + 1e-18L) return true;
  if (p1 + 1e-18L < p0) return false;
  if (g1 != g0) return g1 > g0;
  if (c1 != c0) return c1 < c0;
  return e1 < e0;
}
NOINL bool better_feas(i64 g, i64 e, i64 c) { return c <= B && (!has_best || better_val(g, e, c, best_G, best_E, best_cost)); }
inline i64 fB(double f) { return (i64)((long double)B * (long double)f); }
inline bool has_ew() { return w_spread > 1e-12 || top_edge_gain > 1e-9; }
inline double g_alpha(i64 g) { return 1.0 / max(1.0, (double)(Q_s + g)); }
inline double e_val(int u, int v, double al) { return al * S_mat[u][v] - 2.0e-6 * R_mat[u][v]; }
inline bool acc_cand(i64 g, i64 e, i64 c, i64 bg, i64 be, i64 bc, bool pc) { return pc ? (c < bc) : (c <= B && (bc > B || better_val(g, e, c, bg, be, bc))); }
inline void copy_pi(int* d, const int* s) { d[0] = d[N + 1] = N; memcpy(d + 1, s + 1, sizeof(int) * N); }
inline void sh_rng(int a, int b, int c, int& x, int& y, int& z) { x = c > b ? a : c; y = c > b ? b : a - 1; z = c > b ? c : b; }
inline int bit_id(int w, u64 m) { return (w << 6) | __builtin_ctzll(m); }

inline void eval_raw(const int* pi, i64& og, i64& oe, i64& oc) {
  i64 x = L0, c = 0, g = 0, e = 0;
  for (int k = 1; k <= N; ++k) {
    int a = pi[k]; c += P[a] * x + Pout[a] * O[a]; x += O[a];
    if (k < N) { g += S_mat[a][pi[k + 1]]; e += R_mat[a][pi[k + 1]]; }
  }
  og = g; oe = e; oc = c;
}
NOINL bool eval_orig(const int* pi, i64& og, i64& oe, i64& oc, bool& ok_ip) {
  static int seen[MAXN], pp[MAXN], st = 0; ++st;
  ok_ip = true;
  for (int k = 1; k <= N; ++k) {
    int a = pi[k];
    if (a < 0 || a >= N || seen[a] == st) { ok_ip = false; return false; }
    seen[a] = st; pp[a] = k;
    if (k < origL[a] || k > origR[a]) ok_ip = false;
  }
  for (auto [u, v] : orig_edges) if (pp[u] >= pp[v]) ok_ip = false;
  eval_raw(pi, og, oe, oc);
  return ok_ip && oc <= B;
}
NOINL void try_best_slow(const int* pi, i64 g, i64 e, i64 c) {
  if (!better_feas(g, e, c)) return;
  i64 vg, ve, vc; bool ok;
  if (!eval_orig(pi, vg, ve, vc, ok) || !better_feas(vg, ve, vc)) return;
  has_best = true; copy_pi(best_pi.data(), pi);
  best_G = vg; best_E = ve; best_cost = vc; best_pts = compute_pts(vg, ve, vc);
  best_fast = fast_obj(vg, ve, vc);
}
inline void try_best(const int* pi, i64 g, i64 e, i64 c) {
  if (c > B) return;
  if (!has_best || best_pts <= 0.0L || fast_obj(g, e, c) >= best_fast - 1e-6) try_best_slow(pi, g, e, c);
}
NOINL bool try_best_chk(const int* pi) {
  i64 g, e, c; bool ok;
  if (!eval_orig(pi, g, e, c, ok)) return false;
  bool imp = better_feas(g, e, c);
  if (imp) try_best_slow(pi, g, e, c);
  return imp;
}
inline bool smith_less(int a, int b) {
  i64 l = O[a] * P[b], r = O[b] * P[a];
  if (l != r) return l < r;
  return P[a] != P[b] ? P[a] > P[b] : a < b;
}

NOINL void build_tc(const VVI& adj, bool& ok) {
  ok = true;
  VI ind(N, 0);
  for (int u = 0; u < N; ++u) for (int v : adj[u]) ++ind[v];
  topo.clear(); VI q; q.reserve(N);
  for (int u = 0; u < N; ++u) if (!ind[u]) q.push_back(u);
  for (int h = 0; h < vsz(q); ++h) { int u = q[h]; topo.push_back(u); for (int v : adj[u]) if (!--ind[v]) q.push_back(v); }
  if (vsz(topo) != N) { ok = false; return; }
  for (int u = 0; u < N; ++u) { anc[u].reset(); desc_[u].reset(); }
  for (int u : topo) for (int v : adj[u]) { anc[v].set(u); anc[v].orw(anc[u], NW); }
  for (int i = N - 1; i >= 0; --i) { int u = topo[i]; for (int v : adj[u]) { desc_[u].set(v); desc_[u].orw(desc_[v], NW); } }
}

NOINL void rebuild_tred() {
  for (int u = 0; u < N; ++u) { tout[u].clear(); tin[u].clear(); is_pinned[u] = (L[u] == R[u]); }
  memset(pos_pinned, 0, sizeof(bool) * (N + 2));
  has_dag = false; pinned_cnt = 0;
  for (int u = 0; u < N; ++u) {
    if (is_pinned[u]) { ++pinned_cnt; if (L[u] >= 1 && L[u] <= N) pos_pinned[L[u]] = true; }
    for (int w = 0; w < NW; ++w) for (u64 m = desc_[u].w[w]; m; m &= m - 1) {
      int v = bit_id(w, m);
      if (!desc_[u].hit(anc[v], NW)) { tout[u].push_back(v); tin[v].push_back(u); has_dag = true; }
    }
  }
  has_pinned = (pinned_cnt > 0);
  dense_pins = (pinned_cnt >= max(8, N / 20));
  unpinned_pos.clear(); unpinned_spans.clear();
  for (int k = 1; k <= N; ) {
    if (pos_pinned[k]) { ++k; continue; }
    int s = k;
    while (k <= N && !pos_pinned[k]) { unpinned_pos.push_back(k); ++k; }
    unpinned_spans.emplace_back(s, k - 1);
  }
  for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v)
    forbid_adj[u][v] = (u == v || anc[u].test(v) || L[u] + 1 > R[v] || R[u] + 1 < L[v] || (desc_[u].test(v) && desc_[u].hit(anc[v], NW)));
  memset(dag_lvl, 0, sizeof(int) * N);
  for (int u : topo) for (int v : tout[u]) if (dag_lvl[v] < dag_lvl[u] + 1) dag_lvl[v] = dag_lvl[u] + 1;
}

NOINL void compute_cost_lb() {
  dag_pair_lb = smith_cost;
  for (int u = 0; u < N; ++u) {
    i64 fe = 0;
    for (int w = 0; w < NW; ++w) for (u64 m = desc_[u].w[w]; m; m &= m - 1) {
      int v = bit_id(w, m);
      if (smith_rk[v] < smith_rk[u]) fe += O[u] * P[v] - O[v] * P[u];
    }
    forced_ex[u] = fe;
    dag_pair_lb += fe;
  }
}

NOINL void propagate(bool dtb, double tcap) {
  VVI adj(N);
  for (int u = 0; u < N; ++u) adj[u] = tout[u];
  for (int it = 0; it < 16 && (it == 0 || elapsed_sec() < tcap); ++it) {
    bool ok = true; build_tc(adj, ok); if (!ok) break;
    bool ch = false;
    for (int u : topo) for (int v : adj[u]) if (L[v] < L[u] + 1) { L[v] = L[u] + 1; ch = true; }
    for (int i = N - 1; i >= 0; --i) { int u = topo[i]; for (int v : adj[u]) if (R[u] > R[v] - 1) { R[u] = R[v] - 1; ch = true; } }
    static int cn[MAXN + 2];
    for (int d = 0; d < 2; ++d) for (int v = 0; v < N; ++v) {
      int l = N + 1, r = 0;
      const Bits& s = d ? desc_[v] : anc[v];
      const int* p = d ? R : L;
      for (int w = 0; w < NW; ++w) for (u64 m = s.w[w]; m; m &= m - 1) { int k = p[bit_id(w, m)]; ++cn[k]; l = min(l, k); r = max(r, k); }
      if (r >= l) {
        if (!d) { int c = 0; for (int k = l; k <= r; ++k) if (cn[k]) { c = max(c, k - 1) + cn[k]; cn[k] = 0; } if (L[v] < c + 1) { L[v] = c + 1; ch = true; } }
        else { int c = N + 1; for (int k = r; k >= l; --k) if (cn[k]) { c = min(c, k + 1) - cn[k]; cn[k] = 0; } if (R[v] > c - 1) { R[v] = c - 1; ch = true; } }
      }
    }
    static int p2[MAXN + 2][MAXN + 2];
    for (int a = 1; a <= N + 1; ++a) memset(p2[a], 0, sizeof(int) * (N + 2));
    for (int i = 0; i < N; ++i) ++p2[L[i]][R[i]];
    for (int a = N; a >= 1; --a) for (int b = 1; b <= N; ++b)
      p2[a][b] += p2[a + 1][b] + p2[a][b - 1] - p2[a + 1][b - 1];
    for (int a = 1; a <= N; ++a) for (int b = a; b <= N; ++b) {
      int c = p2[a][b];
      if (c == b - a + 1 && c < N && (p2[1][b] - p2[1][a - 1] > c || p2[a][N] - p2[b + 1][N] > c))
        for (int j = 0; j < N; ++j) if (L[j] < a || R[j] > b) {
          if (L[j] >= a && L[j] <= b) { L[j] = b + 1; ch = true; }
          if (R[j] >= a && R[j] <= b) { R[j] = a - 1; ch = true; }
        }
    }
    bool ad = false;
    for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v)
      if (u != v && R[u] <= L[v] && !anc[v].test(u)) { adj[u].push_back(v); anc[v].set(u); anc[v].orw(anc[u], NW); ad = true; }
    if (!ad) {
      i64 lb = C0;
      for (int u = 0; u < N; ++u) for (int v = u + 1; v < N; ++v)
        lb += anc[v].test(u) ? O[u] * P[v] : (anc[u].test(v) ? O[v] * P[u] : min(O[u] * P[v], O[v] * P[u]));
      i64 sl = B - lb;
      if (sl >= 0) {
        for (int u = 0; u < N; ++u) for (int v = u + 1; v < N; ++v) if (!anc[v].test(u) && !anc[u].test(v)) {
          i64 d = O[u] * P[v] - O[v] * P[u];
          if (d > sl) { adj[v].push_back(u); ad = true; }
          else if (-d > sl) { adj[u].push_back(v); ad = true; }
        }
        if (!ad && (dtb || sl <= B / 200) && sl < B / 5 + 1) {
          for (int u = 0; u < N && elapsed_sec() < tcap; ++u) {
            Bits A = anc[u]; A.set(u);
            for (int v = 0; v < N; ++v) if (u != v && !anc[v].test(u) && !anc[u].test(v)) {
              Bits D = desc_[v]; D.set(v);
              i64 e = 0; bool bd = false;
              for (int i = 0; i < NW && !bd; ++i) for (u64 m = A.w[i]; m && !bd; m &= m - 1) {
                int a = bit_id(i, m);
                for (int j = 0; j < NW; ++j) for (u64 x = D.w[j] & ~desc_[a].w[j] & ~anc[a].w[j]; x; x &= x - 1) {
                  int b = bit_id(j, x); i64 d = O[a] * P[b] - O[b] * P[a];
                  if (d > 0 && (e += d) > sl) { bd = true; break; }
                }
              }
              if (bd) { adj[v].push_back(u); ad = true; }
            }
          }
        }
      }
    }
    if (ad) {
      ch = true; build_tc(adj, ok); if (!ok) break;
      for (int u = 0; u < N; ++u) adj[u].clear();
      for (int u = 0; u < N; ++u) for (int w = 0; w < NW; ++w) for (u64 m = desc_[u].w[w]; m; m &= m - 1) {
        int v = bit_id(w, m); if (!desc_[u].hit(anc[v], NW)) adj[u].push_back(v);
      }
    }
    if (!ch) break;
  }
  bool ok = true; build_tc(adj, ok); rebuild_tred();
}

NOINL void compute_meet_cost() {
  static int o[MAXN], r[MAXN];
  for (int i = 0; i < N; ++i) { o[i] = no_constraints ? smith_ord[i] : sid_ord[i]; r[o[i]] = i; }
  sm_prefO[0] = sm_prefP[0] = 0;
  for (int i = 0; i < N; ++i) { int u = o[i]; sm_prefO[i + 1] = sm_prefO[i] + O[u]; sm_prefP[i + 1] = sm_prefP[i] + P[u]; }
  auto f = [&](int u, int k) -> i64 { return P[u] * sm_prefO[k] + O[u] * (totP - sm_prefP[k]); };
  static i64 bs[MAXN];
  for (int u = 0; u < N; ++u) bs[u] = f(u, clamp(r[u], L[u] - 1, R[u] - 1));
  for (int u = 0; u < N; ++u) {
    meet_cost[u][u] = 0.0f;
    for (int v = 0; v < N; ++v) if (u != v) {
      int a = max(L[u], L[v] - 1) - 1, b = min(R[u], R[v] - 1) - 1;
      i64 bd;
      if (no_constraints) {
        i64 x = O[u] + O[v], y = P[u] + P[v]; int l = 0, h = N;
        while (l < h) { int m = (l + h) >> 1; if (x * P[o[m]] <= y * O[o[m]]) h = m; else l = m + 1; }
        bd = max(0LL, f(u, l) - bs[u]) + max(0LL, f(v, l) - bs[v]);
      } else {
        int cd[5] = {r[u], r[v], (r[u] + r[v]) >> 1, a, b}; bd = 1LL << 62;
        for (int l : cd) {
          l = a <= b ? clamp(l, max(0, a), min(N, b)) : clamp(l, 0, N);
          bd = min(bd, max(0LL, f(u, l) - bs[u]) + max(0LL, f(v, l) - bs[v]));
        }
      }
      meet_cost[u][v] = (float)((bd + max(0LL, O[u] * P[v] - O[v] * P[u]) / 2) * invB);
    }
  }
}

struct Dinic {
  struct E { int to, rev; i64 cap; };
  vector<vector<E>> g; VI lvl, it, q;
  explicit Dinic(int n) : g(n), lvl(n), it(n) { q.reserve(n); }
  void add(int u, int v, i64 c) { g[u].push_back({v, vsz(g[v]), c}); g[v].push_back({u, vsz(g[u]) - 1, 0}); }
  NOINL bool bfs(int s, int t) {
    fill(lvl.begin(), lvl.end(), -1); q.clear(); lvl[s] = 0; q.push_back(s);
    for (int h = 0; h < vsz(q); ++h) { int u = q[h]; for (auto& e : g[u]) if (e.cap > 0 && lvl[e.to] < 0) { lvl[e.to] = lvl[u] + 1; q.push_back(e.to); } }
    return lvl[t] >= 0;
  }
  NOINL i64 dfs(int u, int t, i64 f) {
    if (u == t || !f) return f;
    for (int& i = it[u]; i < vsz(g[u]); ++i) {
      auto& e = g[u][i];
      if (e.cap > 0 && lvl[e.to] == lvl[u] + 1) if (i64 p = dfs(e.to, t, min(f, e.cap))) { e.cap -= p; g[e.to][e.rev].cap += p; return p; }
    }
    return 0;
  }
  NOINL i64 flow(int s, int t) { i64 f = 0; while (bfs(s, t)) { fill(it.begin(), it.end(), 0); while (i64 p = dfs(s, t, 1LL << 60)) f += p; } return f; }
};

NOINL void sidney_rec(const VI& nd, VI& loc, int& nr, double tcap) {
  int k = vsz(nd); if (!k) return;
  if (k == 1 || elapsed_sec() > tcap) {
    auto t = nd; sort(t.data(), t.data() + t.size(), smith_less);
    for (int u : t) sidney_rk[u] = nr++;
    return;
  }
  i64 ot = 0, pt = 0;
  for (int i = 0; i < k; ++i) { loc[nd[i]] = i; ot += O[nd[i]]; pt += P[nd[i]]; }
  VI lf, rt;
  {
    Dinic d(k + 2); int S = k, T = k + 1; i64 ps = 0;
    for (int i = 0; i < k; ++i) {
      int u = nd[i]; i64 a = P[u] * ot - O[u] * pt;
      if (a > 0) { d.add(S, i, a); ps += a; } else if (a < 0) d.add(i, T, -a);
      for (int v : tout[u]) if (loc[v] >= 0) d.add(loc[v], i, 10000000000000000LL);
    }
    i64 mf = d.flow(S, T);
    if (ps - mf > 0) for (int i = 0; i < k; ++i) (d.lvl[i] >= 0 ? lf : rt).push_back(nd[i]);
  }
  for (int u : nd) loc[u] = -1;
  if (lf.empty() || rt.empty()) {
    auto t = nd; sort(t.data(), t.data() + t.size(), smith_less);
    for (int u : t) sidney_rk[u] = nr++;
    return;
  }
  sidney_rec(lf, loc, nr, tcap); sidney_rec(rt, loc, nr, tcap);
}

NOINL void compute_sidney(double tcap) {
  int nr = 0; VI loc(N, -1), all(N); iota(all.begin(), all.end(), 0);
  sidney_rec(all, loc, nr, tcap);
}

NOINL bool edf_check(int ks, bool fwd, const Bits& used, const int* deg0) {
  static int deg[MAXN], av[MAXN]; int ac = 0;
  for (int i = 0; i < N; ++i) if (!used.test(i)) { deg[i] = deg0[i]; if (!deg[i]) av[ac++] = i; }
  for (int k = ks; fwd ? (k <= N) : (k >= 1); k += fwd ? 1 : -1) {
    int bi = -1, bv = fwd ? (N + 1) : 0;
    for (int i = 0; i < ac; ++i) {
      int u = av[i];
      if (fwd ? (L[u] <= k && R[u] < bv) : (R[u] >= k && L[u] > bv)) { bv = fwd ? R[u] : L[u]; bi = i; }
    }
    if (bi < 0 || (fwd ? (bv < k) : (bv > k))) return false;
    int u = av[bi]; av[bi] = av[--ac];
    for (int v : (fwd ? tout[u] : tin[u])) if (!used.test(v) && !--deg[v]) av[ac++] = v;
  }
  return true;
}

using EdfFn = double (*)(int, int, int, void*);
NOINL bool build_edf(int* pi, bool fwd, EdfFn fn, void* ctx, int mc = 48, double tcap = 1e9) {
  Bits us; us.reset(); static int dg[MAXN];
  for (int u = 0; u < N; ++u) dg[u] = (int)(fwd ? tin[u].size() : tout[u].size());
  pi[0] = pi[N + 1] = N; VPD sc; sc.reserve(N);
  bool sk = no_constraints || no_win;
  for (int s = 0; s < N; ++s) {
    int k = fwd ? (s + 1) : (N - s), eu = -1, rf = fwd ? pi[k - 1] : pi[k + 1]; sc.clear();
    for (int u = 0; u < N; ++u) if (!us.test(u) && !dg[u] && (fwd ? L[u] <= k : R[u] >= k)) {
      sc.emplace_back(-fn(u, rf, k, ctx), u);
      if (eu < 0 || (fwd ? (R[u] < R[eu] || (R[u] == R[eu] && smith_less(u, eu))) : (L[u] > L[eu] || (L[u] == L[eu] && smith_less(eu, u))))) eu = u;
    }
    if (eu < 0) return false;
    int ch = -1;
    if (mc > 0 && vsz(sc) > 1) {
      if (sk) { ch = min_element(sc.begin(), sc.end())->second; us.set(ch); for (int v : (fwd ? tout[ch] : tin[ch])) --dg[v]; }
      else {
        sort(sc.begin(), sc.end()); int ck = 0;
        for (auto [sv, u] : sc) {
          (void)sv; if (u == eu) { ch = u; break; }
          if ((ck & 3) == 0 && elapsed_sec() > tcap) { mc = 0; break; }
          if (ck++ >= mc) break;
          us.set(u); for (int v : (fwd ? tout[u] : tin[u])) --dg[v];
          if (edf_check(k + (fwd ? 1 : -1), fwd, us, dg)) { ch = u; break; }
          for (int v : (fwd ? tout[u] : tin[u])) ++dg[v];
          us.clr(u);
        }
      }
    }
    if (ch < 0 || (ch == eu && !sk)) { ch = eu; us.set(ch); for (int v : (fwd ? tout[ch] : tin[ch])) --dg[v]; }
    pi[k] = ch;
  }
  return true;
}

NOINL bool hungarian_rect(int nr, int nc, const VD& ad, VI& r2c, double tcap = 1e9,
                          VD* du = nullptr, VD* dv = nullptr) {
  if (nr <= 0 || nc < nr) return false;
  double mn = 1e30, mx = -1e30;
  for (double x : ad) if (x < 1e16) { mn = min(mn, x); mx = max(mx, x); }
  if (mn > mx) return false;
  double sp = max(1e-12, mx - mn); constexpr i64 SC = 10000000000LL, FB = 100000000000000LL, IF = 1LL << 60;
  vector<i64> a(nr * nc), u(nr + 1, 0), v(nc + 1, 0), mv(nc + 1);
  for (int i = 0; i < vsz(ad); ++i) a[i] = (ad[i] >= 1e16) ? FB : (i64)llround((ad[i] - mn) / sp * SC);
  VI p(nc + 1, 0), wy(nc + 1, 0); vector<char> us(nc + 1);
  for (int i = 1; i <= nr; ++i) {
    if ((i & 31) == 0 && elapsed_sec() > tcap) return false;
    p[0] = i; int j0 = 0; fill(mv.begin(), mv.end(), IF); fill(us.begin(), us.end(), 0);
    do {
      us[j0] = 1; int i0 = p[j0], j1 = 0; i64 dl = IF, ui = u[i0]; const i64* rw = &a[(i0 - 1) * nc];
      for (int j = 1; j <= nc; ++j) if (!us[j]) {
        i64 c = rw[j - 1] - ui - v[j];
        if (c < mv[j]) { mv[j] = c; wy[j] = j0; }
        if (mv[j] < dl) { dl = mv[j]; j1 = j; }
      }
      if (!j1) return false;
      for (int j = 0; j <= nc; ++j) { if (us[j]) { u[p[j]] += dl; v[j] -= dl; } else mv[j] -= dl; }
      j0 = j1;
    } while (p[j0]);
    do { int j1 = wy[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
  }
  r2c.assign(nr, -1);
  for (int j = 1; j <= nc; ++j) if (p[j] >= 1 && p[j] <= nr) r2c[p[j] - 1] = j - 1;
  for (int i = 0; i < nr; ++i) if (r2c[i] < 0 || ad[i * nc + r2c[i]] >= 1e16) return false;
  if (du) { du->resize(nr); for (int i = 0; i < nr; ++i) (*du)[i] = mn + (double)u[i + 1] / SC * sp; }
  if (dv) { dv->resize(nc); for (int j = 0; j < nc; ++j) (*dv)[j] = (double)v[j + 1] / SC * sp; }
  return true;
}

NOINL void rebuild_candidates(double alpha) {
  double cb = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb) * invB;
  double cp = (cb > 0.65) ? min(3.5, 0.85 * sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))) : ((cb > 0.10) ? 0.35 : 0.02);
  int k1 = min(N - 1, 40), k2 = min(N - 1, 24);
  VPD tv; tv.reserve(N); VD vs; vs.reserve(N);
  static int mk[MAXN], st = 0; double sg = 0; int cg = 0;
  for (int d = 0; d < 2; ++d) for (int u = 0; u < N; ++u) {
    ++st; int c = 0; tv.clear(); vs.clear();
    for (int v = 0; v < N; ++v) {
      int a = d ? v : u, b = d ? u : v;
      if (a == b || forbid_adj[a][b]) continue;
      double w = e_val(a, b, alpha) - cp * meet_cost[a][b];
      tv.emplace_back(-w, v); if (!d) vs.push_back(w);
    }
    if (!d && !vs.empty()) { int m = vsz(vs) / 2; nth_element(vs.begin(), vs.begin() + m, vs.end()); sg += *max_element(vs.begin() + m, vs.end()) - vs[m]; ++cg; }
    int* dst = d ? cand_in[u] : cand_out[u]; int t1 = min(k1, vsz(tv));
    if (t1 > 0) {
      topk(tv, t1, true);
      for (int i = 0; i < t1; ++i) { mk[tv[i].second] = st; dst[c++] = tv[i].second; }
    }
    if (k2 > 0 && vsz(tv) > t1 && cp > 0.01) {
      for (auto& kv : tv) { int v = kv.second; kv.first = -e_val(d ? v : u, d ? u : v, alpha); }
      int lm = min(vsz(tv), t1 + k2); topk(tv, lm, true);
      for (int i = 0; i < lm && c < MAXK; ++i) if (mk[tv[i].second] != st) { mk[tv[i].second] = st; dst[c++] = tv[i].second; }
    }
    (d ? cand_in_cnt[u] : cand_out_cnt[u]) = c;
  }
  if (cg > 0) top_edge_gain = sg / cg;
}

struct State {
  int pi[MAXN + 2], pos[MAXN + 1];
  i64 pO[MAXN + 2], pP[MAXN + 2], pOP[MAXN + 2], pD[MAXN + 2], pRG[MAXN + 2], pRE[MAXN + 2];
  i64 G = 0, E = 0, cost = 0;
  bool rev_dirty = false;
  NOINL void init(const int* a) { copy_pi(pi, a); rebuild_all(); }
  NOINL void rebuild_all() {
    pO[0] = pP[0] = pOP[0] = pD[0] = pRG[0] = pRG[1] = pRE[0] = pRE[1] = 0;
    eval_raw(pi, G, E, cost); rebuild_from(1);
  }
  NOINL void rebuild_from(int lo) {
    for (int k = max(1, lo); k <= N; ++k) {
      int a = pi[k]; pos[a] = k; i64 oa = O[a], pa = P[a];
      pOP[k] = pOP[k - 1] + oa * pP[k - 1]; pD[k] = pD[k - 1] + oa * pa;
      pO[k] = pO[k - 1] + oa; pP[k] = pP[k - 1] + pa;
      if (k > 1) { int p = pi[k - 1]; pRG[k] = pRG[k - 1] + S_mat[a][p] - S_mat[p][a]; pRE[k] = pRE[k - 1] + R_mat[a][p] - R_mat[p][a]; }
    }
    rev_dirty = false;
  }
  inline void ensure_rev() { if (rev_dirty) rebuild_from(1); }
  NOINL void rebuild_range(int lo, int hi) {
    for (int k = max(1, lo), e = min(N, hi); k <= e; ++k) { int a = pi[k]; pos[a] = k; pO[k] = pO[k - 1] + O[a]; pP[k] = pP[k - 1] + P[a]; }
    rev_dirty = true;
  }
  inline void rev_int(int a, int b, i64& dg, i64& de, i64& dc) const {
    if (!rev_dirty) {
      dg = pRG[b] - pRG[a]; de = pRE[b] - pRE[a];
      dc = 2 * (pOP[b] - pOP[a - 1]) + (pD[b] - pD[a - 1]) - (pP[a - 1] + pP[b]) * (pO[b] - pO[a - 1]);
      return;
    }
    dg = de = 0; i64 oc = 0, nc = 0, ro = 0, rn = 0;
    for (int k = a; k <= b; ++k) {
      int u = pi[k], v = pi[a + b - k];
      oc += ro * P[u]; ro += O[u]; nc += rn * P[v]; rn += O[v];
      if (k < b) { int w = pi[k + 1]; dg += S_mat[w][u] - S_mat[u][w]; de += R_mat[w][u] - R_mat[u][w]; }
    }
    dc = nc - oc;
  }
  inline bool can_swap1(int a, int b) const {
    int u = pi[a], v = pi[b];
    if (b < L[u] || b > R[u] || a < L[v] || a > R[v]) return false;
    for (int w : tout[u]) if (pos[w] <= b) return false;
    for (int w : tin[v]) if (pos[w] >= a) return false;
    return true;
  }
  NOINL bool can_shift_r(int a, int b, int c) const {
    if (no_constraints) return true;
    int lx = b - a + 1, ly = c - b;
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    if (lx <= ly) { for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; } }
    else { for (int k = b + 1; k <= c; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= a && pw <= b) return false; } }
    return true;
  }
  NOINL bool can_rev(int a, int b) const {
    if (no_constraints) return true;
    for (int k = a; k <= b; ++k) { int np = a + b - k; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) if (pos[w] <= b) return false;
    return true;
  }
  NOINL bool can_rev_shift(int a, int b, int c) const {
    int lx = b - a + 1, ns = c > b ? c - lx + 1 : c;
    for (int t = 0; t < lx; ++t) { int u = pi[b - t]; if (ns + t < L[u] || ns + t > R[u]) return false; }
    if (c > b) {
      for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
      for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) if (pos[w] <= c) return false;
    } else {
      for (int k = c; k < a; ++k) if (k + lx > R[pi[k]]) return false;
      for (int k = a; k <= b; ++k) {
        for (int w : tout[pi[k]]) if (pos[w] <= b) return false;
        for (int w : tin[pi[k]]) if (pos[w] >= c && pos[w] < a) return false;
      }
    }
    return true;
  }
  inline void commit(i64 dg, i64 de, i64 dc, int lo, int hi) { G += dg; E += de; cost += dc; rebuild_range(lo, hi); }
  NOINL void app_swap1(int a, int b, i64 dg, i64 de, i64 dc) { swap(pi[a], pi[b]); commit(dg, de, dc, a, b); }
  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) { rotate(pi + a, pi + b + 1, pi + c + 1); commit(dg, de, dc, a, c); }
  NOINL void app_rev(int a, int b, i64 dg, i64 de, i64 dc) { reverse(pi + a, pi + b + 1); commit(dg, de, dc, a, b); }
  NOINL void app_rev_shift(int a, int b, int c, i64 dg, i64 de, i64 dc) {
    reverse(pi + a, pi + b + 1);
    if (c > b) rotate(pi + a, pi + b + 1, pi + c + 1);
    else rotate(pi + c, pi + a, pi + b + 1);
    commit(dg, de, dc, min(a, c), max(b, c));
  }
};

inline void ade(int a, int b, int c, int d, i64& g, i64& e) { g += S_mat[a][b] - S_mat[c][d]; e += R_mat[a][b] - R_mat[c][d]; }
inline void ev_swap1(const State& s, int a, int b, i64& g, i64& e, i64& c) {
  const int* pi = s.pi; int u = pi[a], v = pi[b];
  c = (O[v] - O[u]) * (s.pP[b - 1] - s.pP[a]) + (P[u] - P[v]) * (s.pO[b - 1] - s.pO[a]) + O[v] * P[u] - O[u] * P[v]; g = e = 0;
  ade(pi[a - 1], v, pi[a - 1], u, g, e); ade(u, pi[b + 1], v, pi[b + 1], g, e);
  if (a + 1 == b) ade(v, u, u, v, g, e);
  else { ade(v, pi[a + 1], u, pi[a + 1], g, e); ade(pi[b - 1], u, pi[b - 1], v, g, e); }
}
inline void ev_shift_r(const State& s, int a, int b, int c, i64& g, i64& e, i64& k) {
  const int* pi = s.pi; g = e = 0;
  k = (s.pO[c] - s.pO[b]) * (s.pP[b] - s.pP[a - 1]) - (s.pO[b] - s.pO[a - 1]) * (s.pP[c] - s.pP[b]);
  ade(pi[a - 1], pi[b + 1], pi[a - 1], pi[a], g, e); ade(pi[c], pi[a], pi[b], pi[b + 1], g, e); ade(pi[b], pi[c + 1], pi[c], pi[c + 1], g, e);
}
inline void ev_rev(const State& s, int a, int b, i64& g, i64& e, i64& k) {
  const int* pi = s.pi; s.rev_int(a, b, g, e, k);
  ade(pi[a - 1], pi[b], pi[a - 1], pi[a], g, e); ade(pi[a], pi[b + 1], pi[b], pi[b + 1], g, e);
}
inline void ev_rev_shift(const State& s, int a, int b, int c, i64& g, i64& e, i64& k) {
  const int* pi = s.pi; s.rev_int(a, b, g, e, k);
  i64 x = s.pO[b] - s.pO[a - 1], y = s.pP[b] - s.pP[a - 1];
  if (c > b) {
    k += (s.pO[c] - s.pO[b]) * y - x * (s.pP[c] - s.pP[b]);
    ade(pi[a - 1], pi[b + 1], pi[a - 1], pi[a], g, e); ade(pi[c], pi[b], pi[b], pi[b + 1], g, e); ade(pi[a], pi[c + 1], pi[c], pi[c + 1], g, e);
  } else {
    k += x * (s.pP[a - 1] - s.pP[c - 1]) - (s.pO[a - 1] - s.pO[c - 1]) * y;
    ade(pi[c - 1], pi[b], pi[c - 1], pi[c], g, e); ade(pi[a], pi[c], pi[a - 1], pi[a], g, e); ade(pi[a - 1], pi[b + 1], pi[b], pi[b + 1], g, e);
  }
}
// 2-Way Symmetric / Balanced Cost-Aware AP-Blend Reduced Edge Weights (exact constant-sum potential)
inline void try_st(const State& s) { if (s.cost <= B) try_best(s.pi, s.G, s.E, s.cost); }
inline bool imp_d(const State& s, i64 g, i64 e, i64 c, double al) {
  return s.cost + c <= B && (Q_s + s.G <= 0 || al * g - 2.0e-6 * e - invB * c > 1e-13) && better_val(s.G + g, s.E + e, s.cost + c, s.G, s.E, s.cost);
}
static double rw_gl[MAXN + 1][MAXN + 1], ap_ru[MAXN + 1], ap_cv[MAXN + 1];
static float drwT[MAXN + 1][MAXN + 1];
static bool ap_cached = false, ap_bwd_flag = false;
NOINL void build_reduced_w(double alpha, double beta, double mw = 0.0, int am = 0, double tcap = 1e9, bool bwd = false) {
  static double r1[MAXN + 1], c1[MAXN + 1], r2[MAXN + 1], c2[MAXN + 1], ru[MAXN + 1], cv[MAXN + 1];
  for (int i = 0; i <= N; ++i) r1[i] = c1[i] = r2[i] = c2[i] = -1e18;
  auto ew = [&](int u, int v, double m) { return (u == N || v == N) ? 0.0 : (alpha * S_mat[u][v] - beta * R_mat[u][v] - m * meet_cost[u][v]); };
  auto ok = [&](int u, int v) { return u == N ? (v < N && L[v] <= 1) : (v == N ? (u < N && R[u] >= N) : !forbid_adj[u][v]); };
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) { double w = ew(u, v, mw); r1[u] = max(r1[u], w); c2[v] = max(c2[v], w); }
  for (int i = 0; i <= N; ++i) { if (r1[i] < -1e17) r1[i] = 0.0; if (c2[i] < -1e17) c2[i] = 0.0; }
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) { double w = ew(u, v, mw); c1[v] = max(c1[v], w - r1[u]); r2[u] = max(r2[u], w - c2[v]); }
  for (int i = 0; i <= N; ++i) { ru[i] = 0.5 * (r1[i] + (r2[i] < -1e17 ? 0.0 : r2[i])); cv[i] = 0.5 * ((c1[i] < -1e17 ? 0.0 : c1[i]) + c2[i]); }
  if (am == 1 && N >= 6 && elapsed_sec() < tcap) {
    ap_cached = false; int s = N + 1;
    VD m1(s * s, 1e18), m2(s * s, 1e18), d1, d2, d3, d4; VI r;
    for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) m1[u * s + v] = m2[v * s + u] = -ew(u, v, mw);
    if (hungarian_rect(s, s, m1, r, tcap, &d1, &d2) && hungarian_rect(s, s, m2, r, tcap, &d3, &d4)) {
      bool sn = true;
      for (int i = 0; i < s; ++i) if (max({fabs(d1[i]), fabs(d2[i]), fabs(d3[i]), fabs(d4[i])}) > 1e6) { sn = false; break; }
      if (sn) { ap_cached = true; ap_bwd_flag = bwd; for (int i = 0; i <= N; ++i) { ap_ru[i] = -0.5 * (d1[i] + d4[i]); ap_cv[i] = -0.5 * (d2[i] + d3[i]); } }
    }
  }
  if (am > 0 && ap_cached) {
    bool t = (bwd != ap_bwd_flag);
    for (int i = 0; i <= N; ++i) { ru[i] = 0.5 * (ru[i] + (t ? ap_cv[i] : ap_ru[i])); cv[i] = 0.5 * (cv[i] + (t ? ap_ru[i] : ap_cv[i])); }
  }
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) { double w = ew(u, v, 0.0) - ru[u] - cv[v]; rw_gl[u][v] = w; drwT[v][u] = (float)w; }
}

static VI s_gout_ls[MAXN], s_gin_ls[MAXN];
static Bits s_gin_m[MAXN], s_gout_m[MAXN];
static float spen_in[MAXN], spen_out[MAXN];
i64 sid_cost = 0;

NOINL bool build_strand_masks(double alpha, double beta) {
  int sc = 0; VD vs; VI cs; vs.reserve(N); cs.reserve(N);
  for (int w = 0; w < N; ++w) { s_gin_m[w].reset(); s_gout_m[w].reset(); s_gout_ls[w].clear(); s_gin_ls[w].clear(); spen_in[w] = spen_out[w] = 0.0f; }
  for (int w = 0; w < N; ++w) {
    bool sp = false;
    for (int d = 0; d < 2; ++d) {
      // A free endpoint still needs a good neighbor unless it is the
      // unique first/last vertex. Track its scarce incident edges too.
      vs.clear();
      for (int u = 0; u < N; ++u) { int a = d ? w : u, b = d ? u : w; if (!forbid_adj[a][b]) vs.push_back(alpha * S_mat[a][b] - beta * R_mat[a][b]); }
      int n = vsz(vs); if (n < 12) continue;
      int p = n / 2, q = (4 * n) / 5;
      nth_element(vs.begin(), vs.begin() + q, vs.end());
      double q8 = vs[q], mx = *max_element(vs.begin() + q, vs.end());
      nth_element(vs.begin(), vs.begin() + p, vs.begin() + q);
      double q5 = vs[p], tl = mx - q8;
      if (tl <= 1e-6 || tl <= 2.1 * max(1e-9, q8 - q5)) continue;
      double th = q8 + 0.15 * tl; cs.clear();
      for (int u = 0; u < N; ++u) { int a = d ? w : u, b = d ? u : w; if (!forbid_adj[a][b] && alpha * S_mat[a][b] - beta * R_mat[a][b] >= th) cs.push_back(u); }
      if (!cs.empty() && vsz(cs) <= min(16, n / 5)) {
        Bits& m = d ? s_gout_m[w] : s_gin_m[w];
        for (int u : cs) { m.set(u); (d ? s_gin_ls[u] : s_gout_ls[u]).push_back(w); }
        (d ? spen_out[w] : spen_in[w]) = (float)(0.95 * (mx - q5)); sp = true;
      }
    }
    sc += sp;
  }
  return sc >= max(8, N / 4);
}

NOINL void build_pav_from_sid() {
  i64 rO = 0, sc = C0;
  for (int i = 0; i < N; ++i) { int u = sid_ord[i]; sc += P[u] * rO; rO += O[u]; }
  sid_cost = sc;
  static int bl[MAXN], br[MAXN]; static double bO[MAXN], bP[MAXN]; int top = 0;
  for (int i = 0; i < N; ++i) {
    int u = sid_ord[i]; bl[top] = br[top] = i; bO[top] = O[u]; bP[top] = P[u]; ++top;
    while (top >= 2 && bO[top - 2] * bP[top - 1] > bO[top - 1] * bP[top - 2]) { br[top - 2] = br[top - 1]; bO[top - 2] += bO[top - 1]; bP[top - 2] += bP[top - 1]; --top; }
  }
  bool diff = false;
  for (int t = 0; t < top; ++t) {
    double rat = bP[t] > 0.0 ? bO[t] / bP[t] : 0.0;
    for (int i = bl[t]; i <= br[t]; ++i) {
      int u = sid_ord[i]; pavO[u] = bP[t] > 0.0 ? rat * P[u] : (double)O[u];
      if (fabs(pavO[u] - O[u]) > 1e-6 * max(1.0, (double)O[u])) diff = true;
    }
  }
  has_pav_diff = diff && (sc > dag_pair_lb + max(1LL, B / 30));
}

NOINL void flip_problem() {
  for (int i = 0; i < N; ++i) {
    int nl = N + 1 - R[i], nr = N + 1 - L[i]; L[i] = nl; R[i] = nr;
    swap(anc[i], desc_[i]); swap(tin[i], tout[i]); swap(O[i], P[i]);
  }
  for (int i = 0; i < N; ++i) for (int j = i + 1; j < N; ++j) {
    swap(S_mat[i][j], S_mat[j][i]); swap(R_mat[i][j], R_mat[j][i]);
    swap(forbid_adj[i][j], forbid_adj[j][i]); swap(meet_cost[i][j], meet_cost[j][i]);
  }
  reverse(smith_ord, smith_ord + N);
  for (int i = 0; i < N; ++i) smith_rk[smith_ord[i]] = i;
  compute_cost_lb();
  reverse(sid_ord, sid_ord + N);
  if (!no_constraints && cost_matters) build_pav_from_sid();
}

struct U64Map {
  int sz = 0, st = 0, cnt = 0;
  vector<u64> hk; VI hv, hts;
  inline int hsh(u64 k) const { return (int)(((k ^ (k >> 30)) * 0xbf58476d1ce4e5b9ULL) & (sz - 1)); }
  void alloc(int s) { sz = s; hk.assign(sz, 0); hv.assign(sz, 0); hts.assign(sz, 0); st = 1; }
  void init(int cap) { int s = 1; while (s < cap) s <<= 1; alloc(s); cnt = 0; }
  void clear() { ++st; cnt = 0; }
  void grow() {
    auto ok = std::move(hk); auto ov = std::move(hv), ot = std::move(hts);
    int osz = sz, ost = st; alloc(sz << 1);
    for (int i = 0; i < osz; ++i) if (ot[i] == ost) { int p = hsh(ok[i]); while (hts[p] == 1) p = (p + 1) & (sz - 1); hts[p] = 1; hk[p] = ok[i]; hv[p] = ov[i]; }
  }
  int get_or_put(u64 key, int nval) {
    if (cnt * 2 + 4 >= sz) grow();
    int p = hsh(key);
    while (hts[p] == st) { if (hk[p] == key) return hv[p]; p = (p + 1) & (sz - 1); }
    hts[p] = st; hk[p] = key; hv[p] = nval; ++cnt; return -1;
  }
};

// Unified Ideal-Grouped Frontier DP / Beam (u64 exact fast path for ma<=64, Bits ideal-grouped path for ma>64)
// Supports AP50(mc) duals, exact telescoping Stranded-Node potential, Hall lookahead, PAV-Sidney cost, and backward isomorphism.
NOINL bool frontier_beam(double alpha, double beta, double mu, int BW, bool hp,
                         int* opi, i64& og, i64& oe, i64& oc, double tcap,
                         bool* uo = nullptr, double mw = 0.0, int am = 0, bool bwd = false, double* bdt = nullptr,
                         const int* guide = nullptr, double penalty = 0.0) {
  if (uo) *uo = false;
  struct FG { bool b; ~FG() { if (b) flip_problem(); } } fg{bwd};
  if (bwd) flip_problem();
  VVI act(N + 2), asd, ar; int ma = 0;
  for (int k = 1; k <= N; ++k) {
    for (int i = 0; i < N; ++i) { int u = smith_ord[i]; if (L[u] <= k && R[u] >= k) act[k].push_back(u); }
    ma = max(ma, vsz(act[k]));
  }
  bool wd = (ma > 64), us = hp && build_strand_masks(alpha, beta);
  // A separate pass restricts the path to standout incoming edges. A
  // missing arc can invalidate this pass only, never the ordinary beam.
  bool strict = am < 0, use_cost = cost_matters && !strict;
  int first = -1;
  if (strict) {
    if (!us || !wd) return false;
    for (int u = 0; u < N; ++u) if (!spen_in[u]) {
      if (first >= 0 || L[u] > 1) return false;
      first = u;
    }
  }
  build_reduced_w(alpha, beta, mw, us ? 0 : am, tcap, bwd);
  double tl = elapsed_sec();
  bool up = hp && use_cost && has_pav_diff, nu = wd || us || up;
  // When the pair bound is very loose, scanning a second Smith-ordered
  // bitmap for every PAV state provides little pruning.
  bool uh = hp && use_cost && B >= dag_pair_lb && (!up || dag_pair_lb >= fB(0.90));
  i64 mi = (B - dag_pair_lb) + (up ? B / 30 : 0);
  static Bits mc[MAXN + 2], acm[MAXN + 2], tm[MAXN], asm_[MAXN + 2], asd_[MAXN + 2]; static bool mh[MAXN + 2];
  static int sp[MAXN], mk[MAXN], mt = 0;
  static i64 smO[MAXN], smP[MAXN], smF[MAXN], sdO[MAXN], sdP[MAXN]; static double sdQ[MAXN];
  static VI to[MAXN + 1];
  Bits am0{}, r0{};
  if (nu) {
    memset(mc, 0, sizeof(Bits) * (N + 2)); memset(acm, 0, sizeof(Bits) * (N + 2));
    memset(mh, 0, sizeof(bool) * (N + 2)); memset(asm_, 0, sizeof(Bits) * (N + 2));
    for (int u = 0; u < N; ++u) {
      am0.set(u); mh[R[u]] = true; int r = smith_rk[u];
      smO[r] = O[u]; smP[r] = P[u]; smF[r] = forced_ex[u];
      for (int k = R[u]; k <= N; ++k) mc[k].set(u);
      for (int k = L[u]; k <= R[u]; ++k) { acm[k].set(u); asm_[k].set(r); }
    }
  }
  if (wd) {
    ar.resize(N + 2);
    for (int u = 0; u < N; ++u) { tm[u].reset(); for (int w : tin[u]) tm[u].set(w); if (tin[u].empty()) r0.set(u); }
    for (int k = 1; k <= N; ++k) { ar[k] = act[k]; sort(ar[k].begin(), ar[k].end(), [](int a, int b) { return R[a] < R[b]; }); }
    VPD tv; tv.reserve(N);
    for (int u = 0; u <= N; ++u) {
      tv.clear(); to[u].clear();
      for (int v = 0; v < N; ++v) if (u == N ? L[v] <= 1 : (u != v && !forbid_adj[u][v])) tv.emplace_back(-rw_gl[u][v], v);
      int t = min(32, vsz(tv));
      topk(tv, t, true);
      for (int i = 0; i < t; ++i) to[u].push_back(tv[i].second);
    }
  }
  if (up) {
    memset(asd_, 0, sizeof(Bits) * (N + 2));
    if (wd) asd.resize(N + 2);
    for (int i = 0; i < N; ++i) {
      int u = sid_ord[i]; sp[u] = i; sdO[i] = O[u]; sdP[i] = P[u]; sdQ[i] = pavO[u];
      for (int k = L[u]; k <= R[u]; ++k) { asd_[k].set(i); if (wd) asd[k].push_back(u); }
    }
  }
  struct FId { u64 m, h; double bs; int o, c, p; int16_t a; };
  struct FEn { double s; i64 v; int16_t l; int n, p; };
  Bits zb{};
  vector<FId> ci = {{0ULL, 0ULL, 0.0, 0, 1, -1, (int16_t)-1}}, ni;
  vector<Bits> cu, nu_, cr, nr_, cs, ns_, cm_, nm_, cd, nd_;
  bool ur = wd && use_cost && (!up || uh);
  if (nu) cu.push_back(zb);
  if (wd) cr.push_back(r0);
  if (us) cs.push_back(zb);
  if (ur) cm_.push_back(am0);
  if (up) cd.push_back(am0);
  vector<FEn> ce = {{0.0, 0, (int16_t)N, -1, -1}}, ne;
  vector<vector<int16_t>> pnd(N + 2); VVI ppr(N + 2);
  U64Map m1; m1.init(max(512, BW * 8));
  static int px[MAXN], cbp[MAXN], ai[MAXN];
  static i64 pOg[MAXN + 1], pPg[MAXN + 1], bO[MAXN], bP[MAXN], dci[MAXN], cbi[MAXN], pOs[MAXN + 1], pPs[MAXN + 1];
  static double pQs[MAXN + 1], dcs[MAXN], cbv[MAXN], es[64];
  int kp = wd ? 4 : (BW >= 2500 ? 6 : 8), mb = wd ? 12 : 64; bool cap = wd;
  VPD cdv, ord, el; cdv.reserve(N);
  // A timed-out beam loses every prefix. Estimate the time for the
  // remaining layers from recent work, trimming only heuristic passes.
  double mark = tl;
  for (int k = 1; k <= N; ++k) {
    if ((k & 7) == 0) {
      double t = elapsed_sec();
      if (t > tcap) return false;
      if ((hp || guide) && !(k & 31)) {
        double f = 28 * (tcap - t) / ((t - mark + 1e-7) * (N - k + 1));
        if (f < 0.96) BW = min(BW, max(16, int(BW * f)));
        mark = t;
      }
    }
    int ak = vsz(act[k]), an = (int)act[k + 1].size(); if (!ak) return false;
    u64 fm = (!wd && ak == 64) ? ~0ULL : (!wd ? ((1ULL << ak) - 1ULL) : 0ULL);
    u64 f1 = 0, f2 = 0, f3 = 0, ahead = 0, amk[64]; int nb[64];
    if (!wd) {
      if (guide) for (int j = 0; j < an; ++j) if (guide[act[k + 1][j]] > k) ahead |= 1ULL << j;
      for (int u : act[k]) px[u] = -1;
      for (int j = 0; j < an; ++j) px[act[k + 1][j]] = j;
      for (int i = 0; i < ak; ++i) {
        int u = act[k][i]; nb[i] = px[u];
        if (R[u] == k) f1 |= 1ULL << i;
        if (R[u] == k + 1) f2 |= 1ULL << i;
        if (R[u] <= k + 2) f3 |= 1ULL << i;
        u64 a = 0; for (int j = 0; j < ak; ++j) if (anc[u].test(act[k][j])) a |= 1ULL << j;
        amk[i] = a;
      }
    } else for (int i = 0; i < ak; ++i) ai[act[k][i]] = i;
    if (use_cost) {
      pOg[0] = pPg[0] = 0;
      for (int i = 0; i < N; ++i) { int u = smith_ord[i]; bool g = L[u] > k; pOg[i + 1] = pOg[i] + (g ? O[u] : 0); pPg[i + 1] = pPg[i] + (g ? P[u] : 0); }
      if (!wd) for (int i = 0; i < ak; ++i) { int r = smith_rk[act[k][i]]; bO[i] = pOg[r]; bP[i] = pPg[r]; }
      if (up) {
        pOs[0] = pPs[0] = 0; pQs[0] = 0.0;
        for (int i = 0; i < N; ++i) {
          int u = sid_ord[i]; bool g = L[u] > k;
          pOs[i + 1] = pOs[i] + (g ? O[u] : 0); pPs[i + 1] = pPs[i] + (g ? P[u] : 0); pQs[i + 1] = pQs[i] + (g ? pavO[u] : 0.0);
        }
      }
    }
    pnd[k - 1].resize(ce.size()); ppr[k - 1].resize(ce.size());
    for (int i = 0; i < vsz(ce); ++i) { pnd[k - 1][i] = ce[i].l; ppr[k - 1][i] = ce[i].p; }
    ni.clear(); ne.clear(); m1.clear();
    int dm = min(wd ? 12 : 3, N - k);
    for (int ii = 0; ii < vsz(ci); ++ii) {
      const auto& id = ci[ii]; int ec = id.c; if (!ec) continue;
      Bits rm, cb;
      if (nu) for (int w = 0; w < NW; ++w) rm.w[w] = am0.w[w] & ~cu[ii].w[w];
      u64 m = id.m, un = 0, cm = 0, bm = 0; bool dd = false; int ht = 0;
      if (!wd) {
        un = fm ^ m; u64 x1 = f1 & un; if (x1 & (x1 - 1)) continue;
        cm = x1 ? x1 : un;
        if (!x1 && k < N) { u64 x2 = f2 & un; int c2 = __builtin_popcountll(x2); if (c2 > 2) continue; if (c2 == 2) cm &= x2; }
        if (!x1 && k + 1 < N) { u64 x3 = f3 & un; int c3 = __builtin_popcountll(x3); if (c3 > 3) continue; if (c3 == 3) cm &= x3; }
        if (!cm) continue;
        for (u64 x = m; x; x &= x - 1) { int i = __builtin_ctzll(x); if (nb[i] >= 0) bm |= 1ULL << nb[i]; }
      } else {
        for (int w = 0; w < NW; ++w) cb.w[w] = acm[k].w[w] & rm.w[w];
        for (int d = 0; d <= dm; ++d) if (d == 0 || ((d <= 3 || !(d & 1)) && mh[k + d])) {
          int c = 0; for (int w = 0; w < NW; ++w) c += __builtin_popcountll(mc[k + d].w[w] & rm.w[w]);
          if (c > d + 1) { dd = true; break; }
          if (c == d + 1) { for (int w = 0; w < NW; ++w) cb.w[w] &= mc[k + d].w[w]; ht = d + 1; break; }
        }
        if (dd) continue;
        int rc = 0; for (int w = 0; w < NW; ++w) { cb.w[w] &= cr[ii].w[w]; rc += __builtin_popcountll(cb.w[w]); }
        if (!rc) continue;
      }
      if (use_cost) {
        if (!up || uh) {
          i64 cO = 0, cP = 0;
          if (!wd) {
            for (u64 x = un; x; x &= x - 1) { int i = __builtin_ctzll(x), u = act[k][i]; dci[i] = O[u] * (bP[i] + cP) - P[u] * (bO[i] + cO) - forced_ex[u]; cO += O[u]; cP += P[u]; }
          } else {
            for (int w = 0; w < NW; ++w) for (u64 x = cm_[ii].w[w] & asm_[k].w[w]; x; x &= x - 1) {
              int r = bit_id(w, x); dci[r] = smO[r] * (pPg[r] + cP) - smP[r] * (pOg[r] + cO) - smF[r]; cO += smO[r]; cP += smP[r];
            }
          }
        }
        if (up) {
          i64 rO = 0, rP = 0; double rQ = 0.0;
          for (int w = 0; w < NW; ++w) for (u64 x = cd[ii].w[w] & asd_[k].w[w]; x; x &= x - 1) {
            int r = bit_id(w, x);
            dcs[r] = 0.55 * (sdO[r] * (pPs[r] + rP) - sdP[r] * (pOs[r] + rO)) + 0.45 * (sdQ[r] * (pPs[r] + rP) - sdP[r] * (pQs[r] + rQ));
            rO += sdO[r]; rP += sdP[r]; rQ += sdQ[r];
          }
        }
      }
      const FEn* ep = &ce[id.o];
      int force[64];
      for (int t = 0; t < ec; ++t) {
        double s = ep[t].s;
        int f = k == 1 ? first : -1;
        if (us && ep[t].l < N) for (int w : s_gout_ls[ep[t].l]) if (cs[ii].test(w) && !s_gin_m[w].hit(rm, NW)) {
          if (!strict) s -= spen_in[w];
          else { if (f >= 0) s = -1e30; f = w; }
        }
        force[t] = f;
        es[t] = s;
      }
      auto evp = [&](int p, double& bv, i64& bi, int& bp) -> bool {
        int u = act[k][p]; i64 du = (use_cost && (!up || uh)) ? dci[wd ? smith_rk[u] : p] : 0;
        double cp = use_cost ? mu * (up ? dcs[sp[u]] : (double)du) : 0.0, dh = 0.0;
        if (strict) {
          // Prefer using vertices whose other high-value predecessors are
          // already gone. Backward shortcuts otherwise obscure the path.
          for (int w : s_gin_ls[u]) if (rm.test(w)) {
            // A common neighbor makes w -> u more likely to be a local
            // link. Also charge more when the prefix can already reach w.
            double loss = 0.30;
            if (!s_gin_m[w].sub(rm, NW)) loss += 0.15;
            if (s_gin_m[w].hit(s_gin_m[u], NW) || s_gout_m[w].hit(s_gout_m[u], NW)) loss += 0.25;
            dh -= loss * top_edge_gain;
            if (R[w] < N) {
              rm.clr(u); bool dead = !s_gout_m[w].hit(rm, NW); rm.set(u);
              if (dead) return false;
            }
          }
        } else if (us) {
          if (cs[ii].test(u)) {
            if (spen_in[u] > 0.0f && !s_gin_m[u].hit(rm, NW)) dh += spen_in[u];
            if (spen_out[u] > 0.0f && !s_gout_m[u].hit(rm, NW)) dh += spen_out[u];
          }
          rm.clr(u);
          for (int w : s_gin_ls[u]) if (rm.test(w) && !s_gout_m[w].hit(rm, NW)) dh -= spen_out[w];
          rm.set(u);
        }
        double ex = (k == N ? rw_gl[u][N] : 0.0) - cp + dh; const float* dr = drwT[u];
        bv = -1e30; bi = 0; bp = -1;
        for (int t = 0; t < ec; ++t) {
          if (strict && ((force[t] >= 0 && force[t] != u) || (k > 1 && !s_gin_m[u].test(ep[t].l)))) continue;
          if (uh && ep[t].v + du > mi) continue;
          double v = es[t] + dr[ep[t].l] + ex;
          if (v > bv) { bv = v; bi = ep[t].v + du; bp = id.o + t; }
        }
        return bp >= 0;
      };
      auto psh = [&](int p, double bv, i64 bi, int bp) {
        int u = act[k][p]; u64 nm = !wd ? (bm | (nb[p] >= 0 ? (1ULL << nb[p]) : 0ULL)) : 0ULL, nh = id.h ^ zob[u];
        int i = m1.get_or_put(!wd ? nm : nh, vsz(ni));
        if (i < 0) { i = vsz(ni); ni.push_back({nm, nh, bv, -1, 0, ii, (int16_t)u}); }
        // Removing u from the new ideal uniquely identifies the old one.
        // evp already maximized over its tails and each u is emitted once.
        int e = vsz(ne); ne.push_back({bv, bi, (int16_t)u, ni[i].o, bp}); ni[i].o = e; ++ni[i].c;
        if (bv > ni[i].bs) ni[i].bs = bv;
      };
      if (!wd) {
        for (u64 x = cm; x; x &= x - 1) {
          int p = __builtin_ctzll(x); if ((m & amk[p]) != amk[p]) continue;
          double bv; i64 bi; int bp; if (evp(p, bv, bi, bp)) psh(p, bv, bi, bp);
        }
      } else {
        cdv.clear(); ++mt;
        auto tu = [&](int u) -> bool {
          if (!cb.test(u) || mk[u] == mt) return false;
          mk[u] = mt; int p = ai[u]; double bv; i64 bi; int bp;
          if (evp(p, bv, bi, bp)) { cbv[p] = bv; cbi[p] = bi; cbp[p] = bp; cdv.emplace_back(-bv, p); return true; }
          return false;
        };
        if (strict && k > 1) {
          for (int t = 0; t < ec; ++t) for (int u : s_gout_ls[ep[t].l]) tu(u);
        } else if (strict || (ht > 0 && ht <= 14)) {
          for (int w = 0; w < NW; ++w) for (u64 x = cb.w[w]; x; x &= x - 1) tu(bit_id(w, x));
        } else {
          int pe = us ? 3 : (ec <= 2 ? 14 : 9);
          auto akf = [&](const VI& v, int l) { int g = 0; for (int u : v) if (tu(u) && ++g >= l) break; };
          for (int t = 0; t < ec; ++t) {
            int l = ep[t].l;
            if (us && l < N) for (int u : s_gout_ls[l]) tu(u);
            akf(to[l], pe);
          }
          if (us) for (int w = 0; w < NW; ++w) for (u64 x = cb.w[w] & cs[ii].w[w]; x; x &= x - 1) tu(bit_id(w, x));
          akf(ar[k], 6);
          if (cost_matters) akf(up ? asd[k] : act[k], 8);
          if (vsz(cdv) < (us ? 3 : mb)) for (int w = 0; w < NW; ++w) for (u64 x = cb.w[w]; x; x &= x - 1) tu(bit_id(w, x));
        }
        int tk = strict && k == 1 ? vsz(cdv) : min(mb, vsz(cdv));
        topk(cdv, tk);
        for (int i = 0; i < tk; ++i) { int p = cdv[i].second; psh(p, cbv[p], cbi[p], cbp[p]); }
      }
    }
    if (ni.empty()) return false;
    bool ov = (vsz(ni) > BW); if (ov) cap = true;
    int kn = ov ? BW : vsz(ni); ord.clear();
    if (ov) {
      // Penalize holes in the reference prefix only when pruning. The
      // transition values and comparisons within an ideal stay unmodified.
      for (int i = 0; i < vsz(ni); ++i)
        ord.emplace_back(-ni[i].bs + (guide ? penalty * __builtin_popcountll(ni[i].m & ahead) : 0.0), i);
      topk(ord, BW);
    }
    ci.clear(); ce.clear(); ci.reserve(kn);
    auto rsv = [&](bool f, vector<Bits>& v) { if (f) { v.clear(); v.reserve(kn); } };
    rsv(nu, nu_); rsv(wd, nr_); rsv(us, ns_); rsv(ur, nm_); rsv(up, nd_);
    for (int t = 0; t < kn; ++t) {
      const auto& s = ni[ov ? ord[t].second : t]; int o0 = vsz(ce);
      if (!ov && !wd) { for (int e = s.o; e >= 0; e = ne[e].n) ce.push_back(ne[e]); }
      else {
        el.clear(); for (int e = s.o; e >= 0; e = ne[e].n) el.emplace_back(-ne[e].s, e);
        int tk = min(vsz(el), kp);
        topk(el, tk);
        for (int j = 0; j < tk; ++j) ce.push_back(ne[el[j].second]);
      }
      ci.push_back({s.m, s.h, s.bs, o0, vsz(ce) - o0, -1, (int16_t)-1});
      if (nu) {
        Bits a = cu[s.p]; a.set(s.a); nu_.push_back(a);
        if (wd) { Bits r = cr[s.p]; r.clr(s.a); for (int v : tout[s.a]) if (tm[v].sub(a, NW)) r.set(v); nr_.push_back(r); }
        if (us) {
          Bits b = cs[s.p], r; b.clr(s.a);
          for (int w = 0; w < NW; ++w) r.w[w] = am0.w[w] & ~a.w[w];
          for (int w : s_gout_ls[s.a]) if (r.test(w) && !b.test(w) && !s_gin_m[w].hit(r, NW)) b.set(w);
          for (int w : s_gin_ls[s.a]) if (r.test(w) && !b.test(w) && !s_gout_m[w].hit(r, NW)) b.set(w);
          ns_.push_back(b);
        }
        if (ur) { Bits r = cm_[s.p]; r.clr(smith_rk[s.a]); nm_.push_back(r); }
        if (up) { Bits r = cd[s.p]; r.clr(sp[s.a]); nd_.push_back(r); }
      }
    }
    if (nu) cu.swap(nu_);
    if (wd) cr.swap(nr_);
    if (us) cs.swap(ns_);
    if (ur) cm_.swap(nm_);
    if (up) cd.swap(nd_);
  }
  if (bdt) *bdt = elapsed_sec() - tl;
  if (ce.empty()) return false;
  if (uo) *uo = !cap;
  ord.clear(); for (int i = 0; i < vsz(ce); ++i) ord.emplace_back(-ce[i].s, i);
  sort(ord.begin(), ord.end());
  if (fg.b) { flip_problem(); fg.b = false; }
  bool ex = !hp && !cap, gt = false; int nc = min(vsz(ord), ex ? 8 : 24);
  long double bp = -1.0L; i64 bc = 1LL << 62; static int pp[MAXN + 2];
  for (int t = 0; t < nc; ++t) {
    int i = ord[t].second, p = ce[i].p;
    pp[0] = pp[N + 1] = N; pp[N] = ce[i].l;
    for (int k = N - 1; k >= 1; --k) { pp[k] = pnd[k][p]; p = ppr[k][p]; }
    if (bwd) reverse(pp + 1, pp + N + 1);
    i64 g, e, c; bool ok; eval_orig(pp, g, e, c, ok); if (!ok) continue;
    if (c <= B) try_best(pp, g, e, c);
    if ((ex && !t) || (!ex && (c <= B ? (!gt || bp < 0 || compute_pts(g, e, c) > bp) : (!gt && c < bc)))) {
      if (c <= B) bp = compute_pts(g, e, c); else bc = c;
      gt = true; copy_pi(opi, pp); og = g; oe = e; oc = c;
    }
  }
  return gt;
}

NOINL bool frontier_dp(double alpha, double beta, double mu, int* opi, i64& og, i64& oe, i64& oc, double tcap) {
  bool ex = false;
  return frontier_beam(alpha, beta, mu, N <= 18 ? 30000 : 4096, false, opi, og, oe, oc, tcap, &ex, 0.0, 0, false) && ex;
}

using DpFn = bool (*)(double, double, double, int*, i64&, i64&, i64&, double);
NOINL bool solve_parametric_dp(DpFn dp_fn, double tcap) {
  int pi[MAXN + 2]; i64 g = 0, e = 0, c = 0; bool any = false;
  if (dp_fn(0.0, 0.0, invB, pi, g, e, c, tcap)) { try_best_chk(pi); any = true; }
  double alpha = g_alpha(has_best ? best_G : 50000LL * (N - 1)), lo = 0.0, hi = 1e9;
  for (int i = 0; i < 9 && elapsed_sec() < tcap; ++i) {
    if (!dp_fn(alpha, 2.0e-6, invB, pi, g, e, c, tcap)) break;
    any = true;
    if (c <= B) {
      try_best_chk(pi);
      if (Q_s + g > 0) {
        double na = g_alpha(g);
        if (fabs(na - alpha) <= alpha * 1e-9) { proved_exact = true; break; }
        (alpha * (Q_s + g) < 1.0 ? lo : hi) = alpha;
        alpha = (na > lo && na < hi) ? na : ((lo > 0.0 && hi < 1e8) ? sqrt(lo * hi) : na);
        if (lo > 0.0 && hi <= lo * (1.0 + 1e-6)) break;
        continue;
      }
    } else {
      double m0 = invB, m1 = invB * 2.0; bool ok = false;
      for (int s = 0; s < 28 && elapsed_sec() < tcap; ++s) {
        if (!dp_fn(alpha, 2.0e-6, m1, pi, g, e, c, tcap)) break;
        if (c <= B) { try_best_chk(pi); ok = true; break; }
        m0 = m1; m1 *= 2.5;
      }
      if (ok) for (int s = 0; s < 12 && elapsed_sec() < tcap; ++s) {
        double m = 0.5 * (m0 + m1);
        if (!dp_fn(alpha, 2.0e-6, m, pi, g, e, c, tcap)) break;
        if (c <= B) { try_best_chk(pi); m1 = m; } else m0 = m;
      }
    }
    double na = g_alpha(has_best ? best_G : g);
    if (fabs(na - alpha) <= alpha * 1e-5) break;
    alpha = (na > lo && na < hi) ? na : ((lo > 0.0 && hi < 1e8) ? sqrt(lo * hi) : na);
  }
  return any;
}

// Hungarian AP cycle cover + Karp-Steele patching (supports fixed entry/exit anchors and meet_cost)
NOINL bool build_ap_path(const VI& nd, double alpha, double mm,
                   VI& out, double tcap,
                   int eu = -1, int xu = -1,
                   VD* du = nullptr, VD* dv = nullptr) {
  int k = vsz(nd); if (!k) { out.clear(); return true; }
  if (k == 1) { out = nd; return true; }
  int s = k + 1; double mw = 1e-6;
  VD m(s * s, 0.0);
  if (eu >= 0 && eu < N) for (int i = 0; i < k; ++i) { double w = e_val(eu, nd[i], alpha); m[k * s + i] = -w; mw = max(mw, fabs(w)); }
  if (xu >= 0 && xu < N) for (int i = 0; i < k; ++i) { double w = e_val(nd[i], xu, alpha); m[i * s + k] = -w; mw = max(mw, fabs(w)); }
  for (int i = 0; i < k; ++i) {
    int u = nd[i];
    for (int j = 0; j < k; ++j) if (i != j && !forbid_adj[u][nd[j]]) {
      double w = e_val(u, nd[j], alpha) - mm * meet_cost[u][nd[j]]; m[i * s + j] = -w; mw = max(mw, fabs(w));
    }
  }
  double fb = mw * 40.0;
  for (int i = 0; i < k; ++i) { m[i * s + i] = 1e18; for (int j = 0; j < k; ++j) if (i != j && forbid_adj[nd[i]][nd[j]]) m[i * s + j] = fb; }
  m[k * s + k] = 1e18;
  VI nx; if (!hungarian_rect(s, s, m, nx, tcap, du, dv)) return false;
  VI id(s, -1); VVI cy;
  for (int i = 0; i < s; ++i) if (id[i] < 0) { VI c; for (int x = i; id[x] < 0; x = nx[x]) { id[x] = 1; c.push_back(x); } cy.push_back(std::move(c)); }
  for (int a = vsz(cy); a > 1 && elapsed_sec() < tcap; --a) {
    int p = -1, q = -1, x = -1, y = -1; double bv = 1e30;
    for (int i = 0; i < vsz(cy); ++i) if (!cy[i].empty() && (p < 0 || cy[i].size() < cy[p].size())) p = i;
    const auto& cs = cy[p]; int ls = vsz(cs);
    for (int o = 0; o < vsz(cy); ++o) if (o != p && !cy[o].empty()) {
      const auto& co = cy[o]; int lo = vsz(co);
      for (int i = 0; i < ls; ++i) {
        int u = cs[i], un = cs[(i + 1) % ls]; double cu = m[u * s + un];
        for (int j = 0; j < lo; ++j) {
          int v = co[j], vn = co[(j + 1) % lo];
          double d = m[u * s + vn] + m[v * s + un] - cu - m[v * s + vn];
          if (d < bv) { bv = d; q = o; x = i; y = j; }
        }
      }
    }
    if (q < 0) break;
    const auto& co = cy[q]; int lo = vsz(co); VI mg; mg.reserve(lo + ls);
    for (int t = 0; t <= y; ++t) mg.push_back(co[t]);
    for (int t = 1; t <= ls; ++t) mg.push_back(cs[(x + t) % ls]);
    for (int t = y + 1; t < lo; ++t) mg.push_back(co[t]);
    cy[q] = std::move(mg); cy[p].clear();
  }
  out.clear(); out.reserve(k);
  for (int d = 0; d < 2; ++d) for (const auto& c : cy) if (!c.empty()) {
    int p = -1; for (int i = 0; i < vsz(c); ++i) if (c[i] == k) p = i;
    if ((p >= 0) != (d == 0)) continue;
    for (int t = (p >= 0 ? 1 : 0); t < vsz(c); ++t) { int v = c[((p >= 0 ? p : 0) + t) % c.size()]; if (v < k) out.push_back(nd[v]); }
  }
  return vsz(out) == k;
}

NOINL void best_cyclic_rot(int* pi) {
  if (!no_constraints || N <= 2) return;
  i64 g, e, c; eval_raw(pi, g, e, c);
  int br = 0; bool bf = (c <= B); long double bs = bf ? compute_pts(g, e, c) : -1.0L; i64 bc = c;
  for (int r = 1; r < N; ++r) {
    int f = pi[r], s = pi[r + 1], l = pi[r == 1 ? N : r - 1];
    g += S_mat[l][f] - S_mat[f][s]; e += R_mat[l][f] - R_mat[f][s];
    c += (totO - O[f]) * P[f] - O[f] * (totP - P[f]);
    if (c <= B) { long double p = compute_pts(g, e, c); if (!bf || p > bs) { bf = true; bs = p; br = r; bc = c; } }
    else if (!bf && c < bc) { bc = c; br = r; }
  }
  if (br > 0) rotate(pi + 1, pi + 1 + br, pi + N + 1);
}

bool hungarian_gap_insert(State& st, const VP& blks, double alpha, double mu, bool pc, double mix, double tcap);

NOINL void ratio_repair(int* pi) {
  State st; st.init(pi); if (st.cost <= B || st.cost > fB(1.035)) return;
  double alpha = g_alpha(st.G);
  for (int t = 0; t < 35 && st.cost > B; ++t) {
    int bx = -1, by = -1, bz = -1; i64 bg = 0, be = 0, bc = 0; double br = -1e30;
    for (int a = 1; a <= N; ++a) {
      int u = st.pi[a], lo = L[u], hi = R[u];
      for (int w : tin[u]) lo = max(lo, st.pos[w] + 1);
      for (int w : tout[u]) hi = min(hi, st.pos[w] - 1);
      for (int c = lo; c <= hi; ++c) if (c != a) {
        int x, y, z; sh_rng(a, a, c, x, y, z); i64 g, e, k; ev_shift_r(st, x, y, z, g, e, k);
        if (k >= 0) continue;
        double r = (alpha * g - 2.0e-6 * e - invB * k) / (-k * invB);
        if (r > br && st.can_shift_r(x, y, z)) { br = r; bx = x; by = y; bz = z; bg = g; be = e; bc = k; }
      }
    }
    if (bx < 0) break;
    st.app_shift_r(bx, by, bz, bg, be, bc); alpha = g_alpha(st.G);
  }
  if (st.cost <= B) { copy_pi(pi, st.pi); try_st(st); }
}

NOINL bool supernode_lns(State& st, const VP& sg, double alpha, double mu, bool pc, double tcap, bool& ob, bool& id) {
  ob = id = false; int W = vsz(sg);
  if (W < 2 || W > 13 || elapsed_sec() >= tcap) return false;
  int a = sg.front().first, b = sg.back().second, la = st.pi[a - 1], ra = st.pi[b + 1]; bool iu = (b - a + 1 == W);
  int ln[13], en[13], ex[13], sl[13], sr[13]; i64 sO[13], sP[13];
  static Bits sn[13], sa[13]; u64 an[13] = {}, ds[13] = {};
  for (int i = 0; i < W; ++i) {
    int x = sg[i].first, y = sg[i].second; ln[i] = y - x + 1;
    en[i] = st.pi[x]; ex[i] = st.pi[y]; sO[i] = st.pO[y] - st.pO[x - 1]; sP[i] = st.pP[y] - st.pP[x - 1];
    int l = a, r = b - ln[i] + 1; sn[i].reset(); sa[i].reset();
    for (int t = 0; t < ln[i]; ++t) { int u = st.pi[x + t]; l = max(l, L[u] - t); r = min(r, R[u] - t); sn[i].set(u); sa[i].orw(anc[u], NW); }
    sl[i] = l; sr[i] = r;
  }
  for (int i = 0; i < W; ++i) for (int j = 0; j < i; ++j) if (sn[j].hit(sa[i], NW)) { an[i] |= 1ULL << j; ds[j] |= 1ULL << i; }
  if (iu) for (int i = 0; i < W; ++i) {
    sl[i] = max(sl[i], a + __builtin_popcountll(an[i])); sr[i] = min(sr[i], b - __builtin_popcountll(ds[i]));
    if (sl[i] > sr[i]) return false;
  }
  static int cpi[MAXN + 2], bpi[MAXN + 2]; i64 bg = st.G, be = st.E, bc = st.cost; bool im = false;
  auto ts = [&](const int* q) {
    bool sm = true; for (int t = 0; t < W; ++t) if (q[t] != t) { sm = false; break; }
    if (sm) { id = true; return; }
    copy_pi(cpi, st.pi); int p = a;
    for (int t = 0; t < W; ++t) for (int k = sg[q[t]].first; k <= sg[q[t]].second; ++k) cpi[p++] = st.pi[k];
    i64 g, e, c; bool ok; eval_orig(cpi, g, e, c, ok); if (!ok) return;
    if (c > B) ob = true;
    if (acc_cand(g, e, c, bg, be, bc, pc)) { bg = g; be = e; bc = c; im = true; copy_pi(bpi, cpi); }
  };
  auto gw = [&](int i, int j) -> double { return pc ? 0.0 : e_val(i == W ? la : ex[i], j == W + 1 ? ra : en[j], alpha); };
  {
    double ew[14][14], wl[14], wr[14];
    for (int i = 0; i < W; ++i) { wl[i] = gw(W, i); wr[i] = gw(i, W + 1); for (int j = 0; j < W; ++j) ew[i][j] = i == j ? -1e18 : gw(i, j); }
    int S = 1 << W; const double NF = -1e30;
    static double dp[(1 << 13) * 13]; static uint8_t pr[(1 << 13) * 13]; static int mL[1 << 13]; static i64 mO[1 << 13];
    fill(dp, dp + S * W, NF); mL[0] = 0; mO[0] = 0;
    for (int m = 1; m < S; ++m) { int l = m & -m, i = __builtin_ctz(l); mL[m] = mL[m ^ l] + ln[i]; mO[m] = mO[m ^ l] + sO[i]; }
    for (int i = 0; i < W; ++i) if (!an[i] && a >= sl[i] && a <= sr[i]) dp[(1 << i) * W + i] = wl[i];
    for (int m = 1; m < S - 1; ++m) {
      int p = a + mL[m], rm = (S - 1) ^ m; bool dd = false;
      for (int x = rm; x; x &= x - 1) if (p > sr[__builtin_ctz(x)]) { dd = true; break; }
      if (dd) continue;
      const double* rw = &dp[m * W]; int ac[14], c = 0;
      for (int x = m; x; x &= x - 1) { int l = __builtin_ctz(x); if (rw[l] > NF * 0.5) ac[c++] = l; }
      if (!c) continue;
      i64 mo = mO[m];
      for (int x = rm; x; x &= x - 1) {
        int u = __builtin_ctz(x); if (p < sl[u] || p > sr[u] || (m & (int)an[u]) != (int)an[u]) continue;
        double cp = -mu * mo * sP[u], bv = NF; int bl = -1;
        for (int t = 0; t < c; ++t) { int l = ac[t]; double v = rw[l] + ew[l][u]; if (v > bv) { bv = v; bl = l; } }
        if (bl >= 0) { int i = (m | (1 << u)) * W + u; if (bv + cp > dp[i]) { dp[i] = bv + cp; pr[i] = (uint8_t)bl; } }
      }
    }
    int f = S - 1, l = -1; double bv = NF;
    for (int i = 0; i < W; ++i) if (dp[f * W + i] > NF * 0.5 && dp[f * W + i] + wr[i] > bv) { bv = dp[f * W + i] + wr[i]; l = i; }
    if (l < 0) return false;
    int q[14]; for (int t = W - 1, c = f; t >= 0; --t) { q[t] = l; int p = pr[c * W + l]; c ^= 1 << l; l = p; }
    ts(q);
  }
  if (!im) return false;
  memcpy(st.pi + a, bpi + a, sizeof(int) * (b - a + 1));
  st.commit(bg - st.G, be - st.E, bc - st.cost, a, b);
  try_st(st);
  return true;
}

NOINL bool supernode_smart(State& st, const VP& sg, double alpha, bool pc, double tcap) {
  bool ob = false, id = false;
  if (pc) return supernode_lns(st, sg, 0.0, invB, true, tcap, ob, id);
  double mu = st.cost >= fB(0.96) ? cur_mu() : invB;
  if (supernode_lns(st, sg, alpha, mu, false, tcap, ob, id)) return true;
  if (id && mu > invB * 1.15 && st.cost < fB(0.995) && supernode_lns(st, sg, alpha, max(invB, mu * 0.35), false, tcap, ob, id)) return true;
  if (id || !ob) return false;
  for (double m : {2.5, 8.0, 25.0, 90.0}) {
    if (elapsed_sec() >= tcap) break;
    if (supernode_lns(st, sg, alpha, mu * m, false, tcap, ob, id)) return true;
    if (id || !ob) break;
  }
  return false;
}

NOINL VP split_from_cuts(int a, int b, VI pts) {
  sort(pts.begin(), pts.end()); pts.erase(unique(pts.begin(), pts.end()), pts.end());
  VP segs; int c = a;
  for (int x : pts) if (x >= c && x < b) { segs.emplace_back(c, x); c = x + 1; }
  segs.emplace_back(c, b); return segs;
}

NOINL VP split_worst(const State& st, int a, int b, int W, double alpha, bool pc, Rng& rng, int mode) {
  int len = b - a + 1; W = min(W, len);
  VPD cuts; cuts.reserve(len - 1);
  for (int k = a; k < b; ++k) {
    int u = st.pi[k], v = st.pi[k + 1];
    double s = pc ? 0.0 : (e_val(u, v, alpha));
    if (mode != 0 && O[u] * P[v] > O[v] * P[u]) s -= (O[u] * P[v] - O[v] * P[u]) * invB * 20.0;
    if (mode == 2) s += rng.r01() * max(1e-4, top_edge_gain * 0.6);
    cuts.emplace_back(s, k);
  }
  VI pts;
  if (mode == 3 && vsz(cuts) > W - 1) {
    int pool = min(vsz(cuts), 3 * (W - 1));
    topk(cuts, pool);
    for (int i = 0; i < pool; ++i) swap(cuts[i], cuts[rng.rr(i, pool - 1)]);
  } else topk(cuts, W - 1);
  for (int i = 0; i < W - 1; ++i) pts.push_back(cuts[i].second);
  return split_from_cuts(a, b, std::move(pts));
}

NOINL int select_indep_blks(const State& st, const VP& raw, VP& out, bool* fr) {
  memset(fr, 0, sizeof(bool) * (N + 2)); out.clear();
  Bits uad, un; uad.reset(); un.reset(); int rs = 0;
  for (auto [s, e] : raw) {
    if (vsz(out) >= 130) break;
    if (s < 1 || e > N || s > e || fr[s - 1] || fr[e + 1]) continue;
    int len = e - s + 1;
    if (vsz(out) + 1 > N - (rs + len) + 1) continue;
    bool bad = false;
    for (int p = s; p <= e; ++p) { int u = st.pi[p]; if (fr[p] || is_pinned[u] || uad.test(u)) { bad = true; break; } }
    if (bad) continue;
    Bits bn, bd; bn.reset(); bd.reset();
    for (int p = s; p <= e; ++p) { int u = st.pi[p]; bn.set(u); bd.orw(anc[u], NW); bd.orw(desc_[u], NW); }
    if (bd.hit(un, NW)) continue;
    out.emplace_back(s, e); un.orw(bn, NW); uad.orw(bd, NW); rs += len;
    for (int p = s; p <= e; ++p) fr[p] = true;
  }
  sort(out.begin(), out.end()); return rs;
}

NOINL bool hungarian_gap_insert(State& st, const VP& rw, double alpha, double mu, bool pc, double mx, double tcap) {
  static bool fr[MAXN + 2]; VP bl;
  int rs = select_indep_blks(st, rw, bl, fr), k = vsz(bl); if (k < 2) return false;
  if (has_pinned) for (int p = bl.front().first; p <= bl.back().second; ++p) if (is_pinned[st.pi[p]]) return false;
  static int sq[MAXN + 2], sx[MAXN + 1], og[MAXN], bL[MAXN], bR[MAXN], ag[MAXN + 2], ap[MAXN + 2], in[MAXN + 2];
  static i64 bO[MAXN], bP[MAXN], sO[MAXN + 2], sP[MAXN + 2], uO[MAXN + 2], uP[MAXN + 2];
  int m = 0; for (int p = 1; p <= N; ++p) if (!fr[p]) { sx[st.pi[p]] = m; sq[m++] = st.pi[p]; }
  int ng = m + 1; if (k > ng) return false;
  fill(ag, ag + ng, -1);
  for (int p = 1, i = 0, g = 0; p <= N; ++p) { if (i < k && p == bl[i].first) { og[i] = g; ag[g] = i++; } if (!fr[p]) ++g; }
  int lo = 0, hi = m;
  if (has_pinned) {
    for (int g = og[0] - 1; g >= 0; --g) if (is_pinned[sq[g]]) { lo = g + 1; break; }
    for (int g = og[k - 1]; g < m; ++g) if (is_pinned[sq[g]]) { hi = g; break; }
  }
  int nc = hi - lo + 1; if (nc < k) return false;
  for (int i = 0; i < k; ++i) {
    auto [s, e] = bl[i]; bO[i] = st.pO[e] - st.pO[s - 1]; bP[i] = st.pP[e] - st.pP[s - 1];
    int l = lo, r = hi;
    for (int p = s; p <= e; ++p) {
      for (int w : tin[st.pi[p]]) if (st.pos[w] < s) l = max(l, sx[w] + 1);
      for (int w : tout[st.pi[p]]) if (st.pos[w] > e) r = min(r, sx[w]);
    }
    bL[i] = l; bR[i] = r;
  }
  sO[0] = uO[0] = sP[m] = uP[m] = 0;
  for (int i = 0; i < m; ++i) { sO[i + 1] = sO[i] + O[sq[i]]; uO[i + 1] = uO[i] + (ag[i] >= 0 ? bO[ag[i]] : 0); }
  for (int i = m - 1; i >= 0; --i) { sP[i] = sP[i + 1] + P[sq[i]]; uP[i] = uP[i + 1] + (ag[i + 1] >= 0 ? bP[ag[i + 1]] : 0); }
  for (int g = 0, a = 0; g < ng; ++g) { ap[g] = g + 1 + a; if (ag[g] >= 0) a += bl[ag[g]].second - bl[ag[g]].first + 1; }
  VD mt(k * nc, 1e18); int pd = min(rs, 10);
  for (int i = 0; i < k; ++i) {
    auto [s, e] = bl[i]; int bh = st.pi[s], bt = st.pi[e];
    for (int g = bL[i]; g <= bR[i]; ++g) {
      if (!no_constraints && g != og[i]) {
        bool ok = true;
        for (int t = 0; t <= e - s; ++t) { int u = st.pi[s + t]; if (ap[g] + t + pd < L[u] || ap[g] + t - pd > R[u]) { ok = false; break; } }
        if (!ok) continue;
      }
      int pl = g ? sq[g - 1] : N, pr = g < m ? sq[g] : N;
      double sc = pc ? 0.0 : (e_val(pl, bh, alpha) + e_val(bt, pr, alpha) - e_val(pl, pr, alpha));
      double ob = sO[g] + mx * (uO[g] - (og[i] < g ? bO[i] : 0));
      double pa = sP[g] + mx * (uP[g] - (og[i] > g ? bP[i] : 0));
      mt[i * nc + (g - lo)] = -(sc - mu * (bP[i] * ob + bO[i] * pa));
    }
  }
  VI as; if (!hungarian_rect(k, nc, mt, as, tcap)) return false;
  bool sm = true; for (int i = 0; i < k; ++i) if (as[i] + lo != og[i]) sm = false;
  if (sm) return false;
  fill(in, in + ng, -1); for (int i = 0; i < k; ++i) in[as[i] + lo] = i;
  static int cpi[MAXN + 2]; cpi[0] = cpi[N + 1] = N; int p = 1;
  for (int g = 0; g < ng; ++g) {
    if (in[g] >= 0) for (int x = bl[in[g]].first; x <= bl[in[g]].second; ++x) cpi[p++] = st.pi[x];
    if (g < m) cpi[p++] = sq[g];
  }
  if (p != N + 1) return false;
  i64 g, e, c; bool ok; eval_orig(cpi, g, e, c, ok);
  if (!ok || !acc_cand(g, e, c, st.G, st.E, st.cost, pc)) return false;
  st.init(cpi); try_st(st); return true;
}

VI get_worst_cuts(const State& st, double alpha, int limit);
NOINL bool merge_dp_range(State& st, int a, int b, const char* inA, double alpha, double mu, bool& ob, bool& id) {
  ob = id = false; int ln = b - a + 1; if (ln < 3) return false;
  static int A[MAXN], Bv[MAXN], nb[MAXN], na[MAXN]; static i64 pO1[MAXN + 1], pO2[MAXN + 1];
  int p = 0, q = 0; for (int k = a; k <= b; ++k) (inA[k] ? A[p++] : Bv[q++]) = st.pi[k];
  if (!p || !q || (p + 1) * (q + 1) > 32768) return false;
  pO1[0] = pO2[0] = 0;
  for (int i = 0; i < p; ++i) { pO1[i + 1] = pO1[i] + O[A[i]]; nb[i] = 0; }
  for (int j = 0; j < q; ++j) { pO2[j + 1] = pO2[j] + O[Bv[j]]; na[j] = 0; }
  if (has_dag) for (int i = 0; i < p; ++i) for (int j = 0; j < q; ++j) {
    if (anc[A[i]].test(Bv[j])) nb[i] = j + 1; else if (anc[Bv[j]].test(A[i])) na[j] = max(na[j], i + 1);
  }
  int sq = q + 1, tt = (p + 1) * sq * 2; const double NF = -1e30;
  static double dp[65536]; static uint8_t pr[65536]; fill(dp, dp + tt, NF);
  int la = st.pi[a - 1], ra = st.pi[b + 1];
  if (!nb[0] && L[A[0]] <= a && a <= R[A[0]]) dp[sq * 2] = e_val(la, A[0], alpha);
  if (!na[0] && L[Bv[0]] <= a && a <= R[Bv[0]]) dp[3] = e_val(la, Bv[0], alpha);
  for (int i = 0; i <= p; ++i) for (int j = 0; j <= q; ++j) {
    if ((!i && !j) || (i == p && j == q)) continue;
    int bs = (i * sq + j) * 2; double v0 = i ? dp[bs] : NF, v1 = j ? dp[bs + 1] : NF;
    bool o0 = v0 > NF * 0.5, o1 = v1 > NF * 0.5; if (!o0 && !o1) continue;
    int ps = a + i + j, u0 = i ? A[i - 1] : N, u1 = j ? Bv[j - 1] : N; i64 dc = pO1[i] + pO2[j];
    auto rl = [&](int w, int ni) {
      double bv = o0 ? v0 + e_val(u0, w, alpha) : NF; uint8_t bt = 0;
      if (o1) { double v = v1 + e_val(u1, w, alpha); if (v > bv) { bv = v; bt = 1; } }
      double nv = bv - mu * (P[w] * dc); if (nv > dp[ni]) { dp[ni] = nv; pr[ni] = bt; }
    };
    if (i < p && j >= nb[i] && L[A[i]] <= ps && ps <= R[A[i]]) rl(A[i], ((i + 1) * sq + j) * 2);
    if (j < q && i >= na[j] && L[Bv[j]] <= ps && ps <= R[Bv[j]]) rl(Bv[j], (i * sq + j + 1) * 2 + 1);
  }
  int fb = (p * sq + q) * 2;
  double f0 = dp[fb] > NF * 0.5 ? dp[fb] + e_val(A[p - 1], ra, alpha) : NF;
  double f1 = dp[fb + 1] > NF * 0.5 ? dp[fb + 1] + e_val(Bv[q - 1], ra, alpha) : NF;
  if (f0 < NF * 0.5 && f1 < NF * 0.5) return false;
  int s = f1 > f0, ci = p, cj = q; static int cpi[MAXN + 2]; copy_pi(cpi, st.pi); bool sm = true;
  for (int k = b; k >= a; --k) { uint8_t ps = pr[(ci * sq + cj) * 2 + s]; int v = s ? Bv[--cj] : A[--ci]; if (v != st.pi[k]) sm = false; cpi[k] = v; s = (int)ps; }
  if (sm) { id = true; return false; }
  i64 g, e, c; bool ok; eval_orig(cpi, g, e, c, ok); if (!ok) return false;
  if (c > B) { ob = true; return false; }
  if (st.cost <= B && !better_val(g, e, c, st.G, st.E, st.cost)) return false;
  memcpy(st.pi + a, cpi + a, sizeof(int) * ln); st.commit(g - st.G, e - st.E, c - st.cost, a, b); try_st(st);
  return true;
}

NOINL bool merge_dp_smart(State& st, int a, int b, const char* inA, double alpha, double tcap) {
  double mu = st.cost >= fB(0.99) ? cur_mu() : invB; bool ob = false, id = false;
  if (merge_dp_range(st, a, b, inA, alpha, mu, ob, id)) return true;
  if (id && mu > invB * 1.15 && st.cost < fB(0.995) && merge_dp_range(st, a, b, inA, alpha, max(invB, mu * 0.35), ob, id)) return true;
  if (id || !ob) return false;
  double lo = mu, hi = mu * 2.5;
  for (int s = 0; s < 5 && elapsed_sec() < tcap; ++s) {
    if (merge_dp_range(st, a, b, inA, alpha, hi, ob, id)) return true;
    if (!ob) break;
    lo = hi; hi *= 3.0;
  }
  if (!ob) for (int s = 0; s < 4 && elapsed_sec() < tcap; ++s) {
    double md = sqrt(lo * hi);
    if (merge_dp_range(st, a, b, inA, alpha, md, ob, id)) return true;
    (ob ? lo : hi) = md;
  }
  return false;
}

NOINL bool lns_merge_dp(State& st, double& alpha, double tcap, Rng& rng, bool thorough) {
  if (N < 6 || elapsed_sec() >= tcap) return false;
  const int *pi = st.pi, *pos = st.pos;
  bool any = false; static char inA[MAXN + 2];
  auto run_m = [&](int a, int b) { if (!merge_dp_smart(st, a, b, inA, alpha, tcap)) return false; any = true; alpha = g_alpha(st.G); return true; };
  auto try_m = [&](int a, int b, int x, int y) {
    a = max(1, a); b = min(N, b); int l = b - a + 1, p = y - x + 1, q = l - p;
    if (l < 4 || p < 1 || q < 1 || (p + 1) * (q + 1) > 32000) return false;
    memset(inA + a, 0, sizeof(char) * l); for (int k = x; k <= y; ++k) inA[k] = 1;
    return run_m(a, b);
  };
  int W = (no_constraints || avg_win >= 80) ? min(75, max(16, N / 4)) : min(48, max(12, avg_win / 2));
  for (int t = 0; t < (thorough ? 10 : 6) && elapsed_sec() < tcap; ++t) {
    auto wc = get_worst_cuts(st, alpha, 16); bool ok = false;
    for (int i = 0; i < min(vsz(wc), t ? 4 : (thorough ? 8 : 5)) && !ok && elapsed_sec() < tcap; ++i) {
      int m = wc[i], a = max(1, m - W + 1), b = min(N, m + W), u = pi[m], v = pi[m + 1];
      for (int j = 0; j < min(3, cand_out_cnt[u]); ++j) { int p = pos[cand_out[u][j]]; if (p > m && p - m <= 125) b = max(b, min(N, p + 6)); }
      for (int j = 0; j < min(3, cand_in_cnt[v]); ++j) { int p = pos[cand_in[v][j]]; if (p <= m && m - p <= 125) a = min(a, max(1, p - 6)); }
      while ((m - a + 2) * (b - m + 1) > 32000) { if (m - a > b - m) ++a; else --b; }
      if (try_m(a, b, a, m)) { ok = true; break; }
      for (int j = 0; j < min(2, cand_out_cnt[u]) && !ok && elapsed_sec() < tcap; ++j) {
        int p = pos[cand_out[u][j]];
        if (p < m && m - p <= 85) { int q = 31000 / (m - p + 1) - 2, x = max(1, p - 12); ok = try_m(x, min(N, m + min(W, max(8, q - (p - x)))), p, m - 1); }
      }
      for (int j = 0; j < min(2, cand_in_cnt[v]) && !ok && elapsed_sec() < tcap; ++j) {
        int p = pos[cand_in[v][j]];
        if (p > m + 1 && p - m - 1 <= 85) { int q = 31000 / (p - m) - 2, y = min(N, p + 12); ok = try_m(max(1, m - min(W, max(8, q - (y - p + 1))) + 1), y, m + 1, p - 1); }
      }
    }
    if (!ok) break;
  }
  if (has_dag && !dense_pins) for (int t = 0; t < (thorough ? 4 : 2) && elapsed_sec() < tcap; ++t) {
    int u = pi[rng.rr(1, N)], c = u; VI ch = {u};
    while (vsz(ch) < 36 && !tin[c].empty()) { c = tin[c][rng.ri(vsz(tin[c]))]; ch.push_back(c); }
    c = u; while (vsz(ch) < 36 && !tout[c].empty()) { c = tout[c][rng.ri(vsz(tout[c]))]; ch.push_back(c); }
    int p = vsz(ch); if (p < 3) continue;
    int lo = N, hi = 1; for (int x : ch) { lo = min(lo, pos[x]); hi = max(hi, pos[x]); }
    int m = min(N, p + 30000 / (p + 1)), a = max(1, lo - max(0, m - (hi - lo + 1)) / 2), b = min(N, a + m - 1); a = max(1, b - m + 1);
    memset(inA + a, 0, sizeof(char) * (b - a + 1)); for (int x : ch) if (pos[x] >= a && pos[x] <= b) inA[pos[x]] = 1;
    run_m(a, b);
  }
  if (elapsed_sec() < tcap) {
    int p = min(24, max(6, N / 20)), m = min(N, p + 28000 / (p + 1)), a = m >= N ? 1 : rng.rr(1, N - m + 1), b = min(N, a + m - 1);
    VPD v; v.reserve(b - a + 1);
    for (int k = a; k <= b; ++k) v.emplace_back(e_val(pi[k - 1], pi[k], alpha) + e_val(pi[k], pi[k + 1], alpha) + rng.r01() * max(1e-4, top_edge_gain * 0.5), k);
    int k = min(p, vsz(v) / 2);
    if (k >= 2) {
      topk(v, k);
      memset(inA + a, 0, sizeof(char) * (b - a + 1)); for (int i = 0; i < k; ++i) inA[v[i].second] = 1;
      run_m(a, b);
    }
  }
  return any;
}

// Band AP LNS on a contiguous slice [a, b] (must be an internal antichain with no pinned nodes!)
NOINL bool band_ap_slice(State& st, int a, int b, double alpha, double mu_mc, double tcap) {
  int m = b - a + 1; if (m < 8 || m > 180 || elapsed_sec() >= tcap) return false;
  if (!no_constraints) {
    for (int k = a; k <= b; ++k) if (L[st.pi[k]] > a || R[st.pi[k]] < b) return false;
    Bits d; d.reset();
    for (int k = a; k <= b; ++k) { int u = st.pi[k]; if (d.test(u)) return false; d.orw(desc_[u], NW); }
  }
  VI nd(st.pi + a, st.pi + b + 1), sp;
  if (!build_ap_path(nd, alpha, mu_mc, sp, tcap, st.pi[a - 1], st.pi[b + 1])) return false;
  static int cpi[MAXN + 2]; copy_pi(cpi, st.pi);
  for (int i = 0; i < m; ++i) cpi[a + i] = sp[i];
  i64 g, e, c; bool ok;
  if (!eval_orig(cpi, g, e, c, ok)) return false;
  if (st.cost <= B && !better_val(g, e, c, st.G, st.E, st.cost)) return false;
  st.init(cpi); try_st(st); return true;
}

NOINL VI get_worst_cuts(const State& st, double alpha, int lim) {
  if (N < 2) return {};
  VPD v; v.reserve(N - 1);
  for (int k = 1; k < N; ++k) if (!(is_pinned[st.pi[k]] && is_pinned[st.pi[k + 1]])) v.emplace_back(e_val(st.pi[k], st.pi[k + 1], alpha), k);
  if (v.empty()) for (int k = 1; k < N; ++k) v.emplace_back(e_val(st.pi[k], st.pi[k + 1], alpha), k);
  int tk = min(lim, vsz(v)); topk(v, tk, true);
  VI r; r.reserve(tk); for (int i = 0; i < tk; ++i) r.push_back(v[i].second);
  return r;
}

// Directed alternating cycles on cut arcs. Start at the leftmost cut,
// then follow the reassigned heads. Reaching the suffix before all
// interior segments were visited means that a subtour was created.
struct Rewire {
  State& s;
  double alpha, limit;
  int cut[7] = {}, steps = 0;

  bool hit(int n, double gain) {
    int idx = int(min_element(cut, cut + n) - cut);
    int a = cut[idx];
    i64 shift = s.pO[a], dc = 0; int starts[7], stops[7];
    for (int i = 1; i < n; ++i) {
      int x = cut[(idx + 1) % n], y = N;
      for (int j = 0; j < n; ++j) if (cut[j] > x && cut[j] < y) { y = cut[j]; idx = j; }
      if (y == N) return false;
      starts[i] = x; stops[i] = y;
      // Every node in (x,y] experiences the same change in prefix length.
      dc += (shift - s.pO[x]) * (s.pP[y] - s.pP[x]);
      shift += s.pO[y] - s.pO[x];
    }
    // The tangent to log(Q+G) bounds the true improvement from above.
    if (gain <= invB * dc || s.cost + dc > B) return false;
    Arr q; copy_pi(q.data(), s.pi);
    for (int i = 1; i < n; ++i) for (int j = starts[i] + 1; j <= stops[i]; ++j) q[++a] = s.pi[j];
    if (!try_best_chk(q.data())) return false;
    s.init(q.data()); alpha = g_alpha(s.G); return true;
  }

  NOINL bool rec(int n, double gain) {
    if ((++steps & 511) == 0 && elapsed_sec() >= limit) return true;
    int k = cut[n - 1], u = s.pi[k];
    gain -= e_val(u, s.pi[k + 1], alpha);
    // An even-length cycle of successor exchanges flips permutation
    // parity and cannot preserve a single tour through the dummy vertex.
    if (n >= 5 && (n & 1)) {
      double d = gain + e_val(u, s.pi[cut[0] + 1], alpha);
      if (d > 0.0 && hit(n, d)) return true;
    }
    if (n >= 7) return false;
    for (int i = 0; i < min(n < 3 ? 12 : 5, cand_out_cnt[u]); ++i) {
      int v = cand_out[u][i], b = s.pos[v] - 1;
      if (!b || find(cut, cut + n, b) != cut + n) continue;
      double ng = gain + e_val(u, v, alpha);
      if (ng < 0) continue;
      cut[n] = b;
      if (rec(n + 1, ng)) return true;
    }
    return false;
  }

  void run() {
    for (int k : get_worst_cuts(s, alpha, 160)) {
      if (elapsed_sec() >= limit) return;
      cut[0] = k; rec(1, 0.0);
    }
  }
};

NOINL bool try_cand_blk(State& st, double& alpha, bool dr, int a, int b, int c) {
  if (c < 1 || c > N || (c >= a && c <= b)) return false;
  const int* pi = st.pi;
  auto fin = [&]() { try_st(st); alpha = g_alpha(st.G); return true; };
  i64 dg, de, dc; int x, y, z; sh_rng(a, b, c, x, y, z);
  if (c > b ? (c <= R[pi[b]]) : (c >= L[pi[a]])) {
    ev_shift_r(st, x, y, z, dg, de, dc);
    if (imp_d(st, dg, de, dc, alpha) && st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); return fin(); }
  }
  if (dr && b > a && (c > b ? (c <= R[pi[a]]) : (c >= L[pi[b]]))) {
    ev_rev_shift(st, a, b, c, dg, de, dc);
    if (imp_d(st, dg, de, dc, alpha) && st.can_rev_shift(a, b, c)) { st.app_rev_shift(a, b, c, dg, de, dc); return fin(); }
  }
  if (dr && c > b + 1 && b > a) {
    i64 g, e, k; st.rev_int(a, b, dg, de, dc); st.rev_int(b + 1, c, g, e, k); dg += g; de += e; dc += k;
    ade(pi[a - 1], pi[b], pi[a - 1], pi[a], dg, de); ade(pi[a], pi[c], pi[b], pi[b + 1], dg, de); ade(pi[b + 1], pi[c + 1], pi[c], pi[c + 1], dg, de);
    if (imp_d(st, dg, de, dc, alpha) && st.can_rev(a, b) && st.can_rev(b + 1, c)) {
      reverse(st.pi + a, st.pi + b + 1); reverse(st.pi + b + 1, st.pi + c + 1);
      st.commit(dg, de, dc, a, c); st.ensure_rev(); return fin();
    }
  }
  return false;
}

NOINL bool run_cand_3opt(State& st, double tcap, int K = 18) {
  if (N < 4) return false;
  const int *pi = st.pi, *pos = st.pos;
  bool any = false, dr = (sym_ratio > 0.35);
  if (dr) st.ensure_rev();
  double alpha = g_alpha(st.G);
  auto bad = get_worst_cuts(st, alpha, 16);
  auto tb = [&](int a, int b, int c) { return try_cand_blk(st, alpha, dr, a, b, c); };
  auto ts = [&](int lo, int hi, bool ub) {
    int u = pi[lo], v = pi[hi];
    for (int j = 0; j < min(K, cand_in_cnt[u]); ++j) { int q = pos[cand_in[u][j]]; if (tb(lo, hi, q > hi ? q : q + 1)) return true; }
    for (int j = 0; j < min(K, cand_out_cnt[v]); ++j) { int q = pos[cand_out[v][j]]; if (tb(lo, hi, q < lo ? q : q - 1)) return true; }
    if (ub) { for (int c : bad) if (tb(lo, hi, c > hi ? c : c + 1)) return true; if (tb(lo, hi, 1) || tb(lo, hi, N)) return true; }
    return false;
  };
  for (int a = 1; a < N && elapsed_sec() < tcap; ++a) {
    int x = pi[a];
    for (int i = 0; i < min(K, cand_out_cnt[x]); ++i) {
      int p = pos[cand_out[x][i]]; bool h = false;
      if (p > a + 1) h = ts(a + 1, p - 1, true);
      else if (p < a && i < min(K, 8)) {
        for (int c : bad) if (!h && c >= p && c < a) h = tb(p, c, a);
        if (!h && p > 1) for (int j = 0; j < min(K, cand_out_cnt[pi[p - 1]]) && !h; ++j) { int q = pos[cand_out[pi[p - 1]][j]] - 1; if (q >= p && q < a) h = tb(p, q, a); }
        if (!h && a < N) for (int j = 0; j < min(K, cand_in_cnt[pi[a + 1]]) && !h; ++j) { int q = pos[cand_in[pi[a + 1]][j]]; if (q >= p && q < a) h = tb(p, q, a); }
      }
      if (h) { any = true; break; }
    }
  }
  for (int t = 0; t < min(vsz(bad), 18) && elapsed_sec() < tcap; ++t) {
    int a = bad[t]; if (a < 1 || a >= N) continue;
    int x = pi[a];
    for (int i = 0; i < min(8, cand_out_cnt[x]); ++i) {
      int p = pos[cand_out[x][i]]; bool h = false;
      if (p > a + 1) { for (int c = p; c <= N && !h; ++c) h = tb(a + 1, p - 1, c); for (int c = 1; c <= a && !h; ++c) h = tb(a + 1, p - 1, c); }
      else if (p < a) for (int q = p; q < a && !h; ++q) h = tb(p, q, a);
      if (h) { any = true; break; }
    }
  }
  for (int b = 2; b <= N && elapsed_sec() < tcap; ++b) {
    int v = pi[b];
    for (int i = 0; i < min(K, cand_in_cnt[v]); ++i) {
      int p = pos[cand_in[v][i]];
      if (p < b - 1 && ts(p + 1, b - 1, false)) { any = true; break; }
    }
  }
  return any;
}

// Deterministic candidate-driven 3-cycle in VND (huge win on fixed-anchor / tight-window instances!)
inline void ev_cyc3(const State& st, int a, int b, int c, int q[3], int nx[3], i64& dg, i64& de, i64& dc) {
  q[0] = a; q[1] = b; q[2] = c; nx[0] = st.pi[c]; nx[1] = st.pi[a]; nx[2] = st.pi[b];
  if (q[0] > q[1]) { swap(q[0], q[1]); swap(nx[0], nx[1]); }
  if (q[1] > q[2]) { swap(q[1], q[2]); swap(nx[1], nx[2]); }
  if (q[0] > q[1]) { swap(q[0], q[1]); swap(nx[0], nx[1]); }
  auto gn = [&](int i) { return i == q[0] ? nx[0] : (i == q[1] ? nx[1] : (i == q[2] ? nx[2] : st.pi[i])); };
  int id[6] = {q[0] - 1, q[0], q[1] - 1, q[1], q[2] - 1, q[2]};
  int un = (int)(unique(id, id + 6) - id); dg = de = 0;
  for (int t = 0; t < un; ++t) { int k = id[t]; dg += S_mat[gn(k)][gn(k + 1)] - S_mat[st.pi[k]][st.pi[k + 1]]; de += R_mat[gn(k)][gn(k + 1)] - R_mat[st.pi[k]][st.pi[k + 1]]; }
  i64 o1 = st.pO[q[1] - 1] - st.pO[q[0]], p1 = st.pP[q[1] - 1] - st.pP[q[0]], o2 = st.pO[q[2] - 1] - st.pO[q[1]], p2 = st.pP[q[2] - 1] - st.pP[q[1]];
  auto c3v = [&](int y0, int y1, int y2) { return O[y0] * (p1 + p2 + P[y1] + P[y2]) + O[y1] * (p2 + P[y2]) + P[y1] * o1 + P[y2] * (o1 + o2); };
  dc = c3v(nx[0], nx[1], nx[2]) - c3v(st.pi[q[0]], st.pi[q[1]], st.pi[q[2]]);
}
inline bool can_cyc3(const State& st, const int q[3], const int nx[3]) {
  if (!has_dag) return true;
  auto np = [&](int w) { return w == nx[0] ? q[0] : (w == nx[1] ? q[1] : (w == nx[2] ? q[2] : st.pos[w])); };
  for (int t = 0; t < 3; ++t) {
    for (int w : tout[nx[t]]) if (np(w) <= q[t]) return false;
    for (int w : tin[nx[t]]) if (np(w) >= q[t]) return false;
  }
  return true;
}

NOINL bool run_cyc3_vnd(State& st, double tcap, int K = 14) {
  if (N < 3) return false;
  const int *pi = st.pi, *pos = st.pos;
  bool any = false; double alpha = g_alpha(st.G);
  for (int a = 1; a <= N && elapsed_sec() < tcap; ++a) {
    int ua = pi[a]; if (is_pinned[ua]) continue;
    for (int ia = 0; ia < min(K, cand_in_cnt[ua]); ++ia) {
      int b = pos[cand_in[ua][ia]] + 1;
      if (b < 1 || b > N || b == a || b < L[ua] || b > R[ua]) continue;
      int ub = pi[b]; if (is_pinned[ub]) continue;
      for (int ib = 0; ib < min(K, cand_in_cnt[ub]); ++ib) {
        int c = pos[cand_in[ub][ib]] + 1;
        if (c < 1 || c > N || c == a || c == b || c < L[ub] || c > R[ub]) continue;
        int uc = pi[c]; if (a < L[uc] || a > R[uc] || is_pinned[uc]) continue;
        int q[3], nx[3]; i64 dg, de, dc; ev_cyc3(st, a, b, c, q, nx, dg, de, dc);
        if (imp_d(st, dg, de, dc, alpha) && can_cyc3(st, q, nx)) {
          st.pi[q[0]] = nx[0]; st.pi[q[1]] = nx[1]; st.pi[q[2]] = nx[2];
          st.commit(dg, de, dc, q[0], q[2]); try_st(st); alpha = g_alpha(st.G); any = true; goto next_a;
        }
      }
    }
    next_a:;
  }
  return any;
}

NOINL bool run_vnd(State& st, bool pc, double tcap, bool full = false) {
  const int *pi = st.pi, *pos = st.pos;
  bool any = false; double alpha = g_alpha(st.G);
  auto upd = [&]() { if (st.cost <= B) { try_st(st); alpha = g_alpha(st.G); } };
  auto bet = [&](i64 dg, i64 de, i64 dc) -> bool {
    if (pc) return dc < 0;
    if (st.cost + dc > B) return false;
    return st.cost > B || imp_d(st, dg, de, dc, alpha);
  };
  for (int ps = 0; ps < 4 && elapsed_sec() < tcap; ++ps) {
    bool im = false; int ml = (pc || full) ? min(N - 1, 20) : min(N - 1, 6);
    for (int a = 1; a <= N && elapsed_sec() < tcap; ++a) {
      int u = pi[a];
      if (!pc && has_ew()) {
        int bx = -1, by = -1, bz = -1; i64 bg = 0, be = 0, bc = 0; double bs = -1e30;
        auto tst = [&](int c) {
          if (c < 1 || c > N || c == a || c < L[u] || c > R[u]) return;
          int x, y, z; sh_rng(a, a, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
          if (!bet(dg, de, dc)) return;
          double s = alpha * dg - 2.0e-6 * de - invB * dc;
          if (s > bs && st.can_shift_r(x, y, z)) { bs = s; bx = x; by = y; bz = z; bg = dg; be = de; bc = dc; }
        };
        for (int i = 0; i < cand_in_cnt[u]; ++i) { int p = pos[cand_in[u][i]]; tst(p < a ? p + 1 : p); }
        for (int i = 0; i < cand_out_cnt[u]; ++i) { int p = pos[cand_out[u][i]]; tst(p > a ? p - 1 : p); }
        if (bx > 0) { st.app_shift_r(bx, by, bz, bg, be, bc); upd(); im = any = true; continue; }
      }
      for (int ln = (pc || full ? 1 : 2); ln <= ml && a + ln - 1 <= N; ++ln) {
        int b = a + ln - 1, v = pi[b]; bool mv = false;
        auto tc = [&](int c) -> bool {
          if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[v] : c < L[u])) return false;
          int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
          if (!bet(dg, de, dc) || !st.can_shift_r(x, y, z)) return false;
          st.app_shift_r(x, y, z, dg, de, dc); upd(); return true;
        };
        if (pc || full) {
          int sp = (N > 250 && ln > 5) ? 2 : 1, lr = min(N, R[v]), ll = max(1, L[u]);
          for (int k = a; k < b; ++k) lr = min(lr, R[pi[k]] + b - k);
          for (int k = b + 1; k <= lr; ++k) if (k - ln < L[pi[k]]) { lr = k - 1; break; }
          for (int c = b + 1; c <= lr && !mv; c += sp) mv = tc(c);
          for (int k = a + 1; k <= b; ++k) ll = max(ll, L[pi[k]] - (k - a));
          for (int k = a - 1; k >= ll; --k) if (k + ln > R[pi[k]]) { ll = k + 1; break; }
          for (int c = a - 1; c >= ll && !mv; c -= sp) mv = tc(c);
        } else {
          for (int i = 0; i < min(cand_in_cnt[u], 24) && !mv; ++i) { int p = pos[cand_in[u][i]]; mv = tc(p > b ? p : p + 1); }
          for (int i = 0; i < min(cand_out_cnt[v], 24) && !mv; ++i) { int p = pos[cand_out[v][i]]; mv = tc(p < a ? p : p - 1); }
        }
        if (mv) { im = any = true; break; }
      }
    }
    for (int a = 1; a < N && elapsed_sec() < tcap; ++a) {
      int u = pi[a], lm = min(N, R[u]);
      for (int b = a + 1; b <= lm; ++b) if (L[pi[b]] <= a) {
        i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
        if (bet(dg, de, dc) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); upd(); im = any = true; u = pi[a]; lm = min(N, R[u]); }
      }
    }
    if (!pc && has_ew() && (!dense_pins || full || cd_3opt <= 0) && elapsed_sec() < tcap) {
      bool h = run_cand_3opt(st, tcap, dense_pins ? 10 : (full ? 20 : 14));
      if (h) { im = any = true; upd(); }
      cd_3opt = h ? 0 : 2;
    } else if (cd_3opt > 0) --cd_3opt;
    if ((sym_ratio > 0.45 || pc || full || cd_two <= 0) && elapsed_sec() < tcap) {
      st.ensure_rev(); bool h = false;
      auto tr = [&](int a, int b) {
        if (b <= a + 1 || b > R[pi[a]] || a < L[pi[b]]) return false;
        i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
        if (bet(dg, de, dc) && st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); st.ensure_rev(); upd(); h = im = any = true; return true; }
        return false;
      };
      if (!pc && sym_ratio > 0.45) {
        for (int a = 1; a < N && elapsed_sec() < tcap; ++a) {
          int u = pi[a];
          for (int i = 0; i < min(24, cand_out_cnt[u]); ++i) {
            int p = pos[cand_out[u][i]];
            if (p > a + 1 && tr(a + 1, p)) break;
            if (p < a - 1 && tr(p + 1, a)) break;
          }
        }
      }
      if (!h || full || pc) for (int a = 1; a < N && elapsed_sec() < tcap; ++a) for (int b = a + 2; b <= N; ++b) {
        if (b > R[pi[a]]) break;
        tr(a, b);
      }
      cd_two = h ? 0 : 5;
    } else if (cd_two > 0) --cd_two;
    if (!pc && has_ew() && (dense_pins || intervals_tight || full || cd_cyc3 <= 0) && elapsed_sec() < tcap) {
      bool h = run_cyc3_vnd(st, tcap, (dense_pins || intervals_tight) ? 16 : 10);
      if (h) { im = any = true; upd(); }
      cd_cyc3 = h ? 0 : 5;
    } else if (cd_cyc3 > 0) --cd_cyc3;
    if (!im) break;
  }
  return any;
}

NOINL bool lns_band_ap(State& st, double& alpha, double tcap, Rng& rng, bool thorough) {
  bool any = false;
  if (no_constraints) {
    static const int seam_ks[] = {2, 3, 4, 6, 8};
    for (int t = 0; t < (thorough ? 22 : 10) && elapsed_sec() < tcap; ++t) {
      int sp = rng.rr(min(N, 22), min(N, thorough ? 160 : 95)), a;
      if (cost_matters && t < 6 && N >= 30) {
        int K = seam_ks[rng.ri(5)], mid = rng.rr(1, K - 1) * N / K;
        a = clamp(mid - sp / 2 + rng.rr(-8, 8), 1, N - sp + 1);
      } else a = rng.rr(1, N - sp + 1);
      double mm = (cost_matters && (t & 1)) ? (t % 4 == 1 ? 0.35 : 1.5) : 0.0;
      if (band_ap_slice(st, a, a + sp - 1, alpha, mm, tcap)) { any = true; alpha = g_alpha(st.G); }
    }
  } else {
    VP strips;
    for (int s = 1; s <= N; ) {
      Bits d{}; int e = s;
      while (e <= N && !d.test(st.pi[e]) && !is_pinned[st.pi[e]]) { d.orw(desc_[st.pi[e]], NW); ++e; }
      if (e - 1 >= s + 1) strips.emplace_back(s, e - 1);
      s = (e == s) ? s + 1 : e;
    }
    for (int t = 0; t < min(vsz(strips), thorough ? 16 : 6) && elapsed_sec() < tcap; ++t) {
      auto [a, b] = strips[rng.ri(vsz(strips))];
      if (b - a + 1 < 8) continue;
      if (b - a + 1 > 100) { a = rng.rr(a, b - 80); b = a + 80; }
      double mm = cost_matters ? (t % 3 == 0 ? 0.0 : (t % 3 == 1 ? 0.35 : 1.2)) : 0.0;
      if (band_ap_slice(st, a, b, alpha, mm, tcap)) { any = true; alpha = g_alpha(st.G); }
    }
  }
  return any;
}

NOINL bool lns_gap_insert(State& st, bool pc, double& alpha, double tcap, Rng& rng, bool thorough) {
  bool any = false; double mu = st.cost >= fB(0.99) ? cur_mu() : invB;
  auto tgi = [&](const VP& bl, double mx) {
    if (bl.size() < 2) return;
    if (hungarian_gap_insert(st, bl, alpha, pc ? invB : mu, pc, mx, tcap)
        || (!pc && st.cost >= fB(0.90) && elapsed_sec() < tcap && hungarian_gap_insert(st, bl, alpha, max(invB * 4.0, mu * 3.5), false, mx, tcap))) { any = true; alpha = g_alpha(st.G); }
  };
  int lo = 1, hi = N;
  if (has_pinned) {
    int m = 0; for (auto [s, e] : unpinned_spans) if (e - s + 1 > m) { m = e - s + 1; lo = s; hi = e; }
    if (m < 10) return false;
  }
  int sn = hi - lo + 1, km = min(sn / 3, no_constraints ? (thorough ? 120 : 70) : min(40, max(6, avg_win / 2)));
  if (km < 2) return false;
  auto nw = [&](int k) { return e_val(st.pi[k - 1], st.pi[k], alpha) + e_val(st.pi[k], st.pi[k + 1], alpha); };
  VP bl; VPD v;
  auto ttop = [&](VPD& q, int k, double mx) {
    topk(q, k);
    bl.clear(); for (int i = 0; i < k; ++i) bl.emplace_back(q[i].second, q[i].second);
    tgi(bl, mx);
  };
  if (cost_matters && !pc) {
    for (int k = lo; k <= hi; ++k) v.emplace_back((O[st.pi[k]] * (double)totP + P[st.pi[k]] * (double)totO) * (1.0 + 0.05 * rng.r01()), k);
    sort(v.begin(), v.end());
    if (!rng.ri(2)) ttop(v, min(sn, km * 2), 0.5);
    else {
      int p = max(4, sn / 3); VPD s;
      for (int i = 0; i < p; ++i) s.emplace_back(nw(v[i].second), v[i].second);
      ttop(s, min(p, rng.rr(10, 28)), 1.0);
    }
  }
  if (!pc && elapsed_sec() < tcap) {
    v.clear(); for (int k = lo; k <= hi; ++k) v.emplace_back(nw(k) + rng.r01() * max(1e-4, top_edge_gain * 0.4), k);
    ttop(v, min(sn, km * 2), 1.0);
  }
  if (elapsed_sec() < tcap) {
    int b = !rng.ri(3) && sn >= 24 ? 2 : 1; bl.clear();
    for (int k = lo; k + b - 1 <= hi; k += b + 1) bl.emplace_back(k, k + b - 1);
    for (int i = vsz(bl) - 1; i > 0; --i) swap(bl[i], bl[rng.ri(i + 1)]);
    if (vsz(bl) > km) bl.resize(km);
    tgi(bl, rng.ri(2) ? 1.0 : 0.0);
  }
  return any;
}

NOINL bool lns_supernode(State& st, bool pc, double& alpha, double tcap, Rng& rng, bool thorough) {
  bool any = false;
  auto ts = [&](const VP& sg) {
    if (elapsed_sec() < tcap && supernode_smart(st, sg, alpha, pc, tcap)) { any = true; alpha = g_alpha(st.G); }
  };
  if (N >= 3 && elapsed_sec() < tcap) {
    int W = min(N, thorough ? 12 : 10), step = max(2, W / 2); VP sg;
    for (int a = 1; a <= N - W + 1 && elapsed_sec() < tcap; a += step) { sg.clear(); for (int k = a; k < a + W; ++k) sg.emplace_back(k, k); ts(sg); }
    if (N > W) { sg.clear(); for (int k = N - W + 1; k <= N; ++k) sg.emplace_back(k, k); ts(sg); }
  }
  if (N > 12 && elapsed_sec() < tcap) {
    ts(split_worst(st, 1, N, thorough ? 13 : 12, alpha, pc, rng, 0));
    ts(split_worst(st, 1, N, 12, alpha, pc, rng, 1));
    auto wc = get_worst_cuts(st, alpha, 24);
    for (int t = 0; t < min(vsz(wc), thorough ? 10 : 4) && elapsed_sec() < tcap; ++t) {
      // Follow attractive arcs to the displaced ends, then optimize
      // the segments between the extreme cuts with both anchors fixed.
      VI pts = {wc[t]};
      int span = no_constraints ? N : min(120, max(20, avg_win / 2));
      for (int j = 0; j < vsz(pts) && vsz(pts) < 12; ++j) {
        for (int d = 0; d < 2; ++d) {
          int u = st.pi[pts[j] + d], count = d ? cand_in_cnt[u] : cand_out_cnt[u];
          for (int i = 0; i < min(count, 10); ++i) {
            int p = d ? st.pos[cand_in[u][i]] : st.pos[cand_out[u][i]] - 1;
            if (p && p < N && abs(p - wc[t]) <= span && find(pts.begin(), pts.end(), p) == pts.end()) {
              pts.push_back(p); break;
            }
          }
        }
      }
      if (vsz(pts) < 4) continue;
      sort(pts.begin(), pts.end());
      ts(split_from_cuts(pts.front() + 1, pts.back(), pts));
    }
    for (int t = 0; t < (thorough ? 16 : 8) && elapsed_sec() < tcap; ++t) {
      int sp = rng.rr(min(N, 18), N), a = rng.rr(1, N - sp + 1);
      ts(split_worst(st, a, a + sp - 1, thorough ? rng.rr(11, 13) : 11, alpha, pc, rng, t % 4));
    }
  }
  return any;
}

NOINL bool run_lns(State& st, bool pc, double tcap, Rng& rng, bool thorough) {
  bool any = false;
  double alpha = g_alpha(st.G);
  if (!pc && has_ew() && N >= 6 && elapsed_sec() < tcap) {
    if (lns_merge_dp(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.55), rng, thorough)) any = true;
    if ((no_constraints || avg_win >= 60) && elapsed_sec() < tcap && lns_band_ap(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.45), rng, thorough)) any = true;
  }
  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;
  if (lns_supernode(st, pc, alpha, tcap, rng, thorough)) any = true;
  return any;
}

NOINL void soft_feas_sa(State& st, double tcap, Rng& rng) {
  static int cur[MAXN + 2], cp[MAXN]; copy_pi(cur, st.pi);
  auto eval = [&](int& iv, int& pv, i64& c) {
    iv = pv = 0; i64 g, e;
    for (int k = 1; k <= N; ++k) { int a = cur[k]; cp[a] = k; iv += max(0, L[a] - k) + max(0, k - R[a]); }
    for (int u = 0; u < N; ++u) for (int v : tout[u]) if (cp[u] >= cp[v]) ++pv;
    eval_raw(cur, g, e, c);
  };
  int iv, pv; i64 c; eval(iv, pv, c);
  auto en = [&](int i, int p, i64 x) { return (x > B ? (x - B) * invB * 100.0 : 0.0) + i * 5.0 + p * 20.0; };
  double ce = en(iv, pv, c), ts = elapsed_sec();
  for (int i = 0; !has_best; ++i) {
    if ((i & 255) == 0 && elapsed_sec() >= tcap) break;
    double T = 2.0 * pow(2.5e-4, min(1.0, (elapsed_sec() - ts) / max(1e-4, tcap - ts)));
    int a = rng.rr(1, N), b = rng.rr(1, N);
    if ((iv || pv) && rng.ri(4)) {
      for (int t = 0; t < 8 && a >= L[cur[a]] && a <= R[cur[a]]; ++t) { int k = rng.rr(1, N); if (k < L[cur[k]] || k > R[cur[k]]) a = k; }
      b = clamp(rng.rr(L[cur[a]], R[cur[a]]), 1, N);
    }
    if (a == b) continue;
    swap(cur[a], cur[b]); int ni, np; i64 nc; eval(ni, np, nc); double ne = en(ni, np, nc);
    if (ne <= ce || rng.rlog() * T < ce - ne) {
      iv = ni; pv = np; c = nc; ce = ne;
      if (!iv && !pv && c <= B && try_best_chk(cur)) { st.init(cur); return; }
    } else swap(cur[a], cur[b]);
  }
}

NOINL void run_sa(State& st, double tcap, Rng& rng, double t0 = 1.0, double t1 = 1.0, bool pc = false) {
  double ts = elapsed_sec(), dur = tcap - ts; if (dur <= 0.002 || N <= 2) return;
  const int *pi = st.pi, *pos = st.pos;
  auto pci = [&](int u) { return pos[cand_in[u][rng.pick_cand(cand_in_cnt[u])]]; };
  auto pco = [&](int u) { return pos[cand_out[u][rng.pick_cand(cand_out_cnt[u])]]; };
  double T0, T1;
  if (pc) { T0 = max(1.0, 0.02 * B / max(1, N)); T1 = 1e-4; }
  else {
    double bt = max(top_edge_gain * 0.55, w_spread * 0.7), f0 = fast_obj(st.G, st.E, st.cost); VD ng;
    for (int t = 0; t < 350 && ng.size() < 180; ++t) {
      int a = rng.rr(1, N), u = pi[a], c;
      if (cand_in_cnt[u] && (t & 1)) { c = pci(u); if (c < a) ++c; }
      else if (cand_out_cnt[u]) { c = pco(u); if (c > a) --c; }
      else c = rng.rr(L[u], R[u]);
      if (c == a || c < L[u] || c > R[u]) continue;
      int x, y, z; sh_rng(a, a, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
      double df = fast_obj(st.G + dg, st.E + de, st.cost + dc) - f0;
      if (df < -1e-9 && df > -0.2) ng.push_back(-df);
    }
    if (ng.size() >= 16) { int q = vsz(ng) / 2; nth_element(ng.begin(), ng.begin() + q, ng.end()); bt = ng[q] * 0.55; }
    // Each move changes several edges. Spend more iterations near
    // the temperature at which a single new arc can still be accepted.
    bt = clamp(bt, 8e-5, 0.04); T0 = bt * t0 * 0.68; T1 = min(T0 * 0.4, max(1.5e-7, bt * 0.035 * t1));
  }
  // Exact linear penalty on overspend only. Its weight follows the share of
  // infeasible samples, so the walk may cross a tight budget and come back.
  double pen = st.cost > B ? 8.0 + 2.0 * mu_lam : 1.0 + mu_lam, lg = 0.0, iq = 0.0;
  auto slg = [&]() { i64 q = Q_s + st.G; lg = q > 0 ? log((double)q) : -30.0; iq = q > 0 ? 1.0 / q : 0.0; };
  slg();
  auto ep = [&](i64 g, i64 e, i64 c) -> double {
    if (pc) return -(double)c;
    double x = (g - st.G) * iq, lf = (iq > 0.0 && fabs(x) < 0.04) ? (lg + x * (1.0 - x * (0.5 - x / 3.0))) : (Q_s + g > 0 ? log((double)(Q_s + g)) : -30.0);
    return lf - invB * c - 2.0e-6 * e - (c > B ? pen * (c - B) * invB : 0.0);
  };
  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0; int gc = 0, tn = 0, ta = 0; bool td = pc || dur <= 1.0;
  i64 bc = st.cost; static int ba[MAXN + 2]; if (pc) copy_pi(ba, pi);
  // log(u) for the Metropolis test comes from a table with linear
  // interpolation; moves below -12T are rejected without a draw.
  static double lgt[1025];
  if (lgt[1] == 0.0) for (int q = 1; q <= 1024; ++q) lgt[q] = log(q / 1024.0);
  auto acc = [&](i64 dg, i64 de, i64 dc) -> bool {
    double d = ep(st.G + dg, st.E + de, st.cost + dc) - cf;
    if (d >= 0.0) return true;
    if (d < -12.0 * T) return false;
    u64 x = rng.u64n(); int q = (int)(x >> 54); double f = (x & 0xFFFFFFFFULL) * 2.3283064365386963e-10;
    return (q ? lgt[q] + f * (lgt[q + 1] - lgt[q]) : log((f + 1e-12) / 1024.0)) * T < d;
  };
  auto done = [&]() {
    if (!td) ++ta;
    if (pc) { cf = -(double)st.cost; if (st.cost < bc) { bc = st.cost; copy_pi(ba, pi); } }
    else { slg(); cf = ep(st.G, st.E, st.cost); }
    try_st(st);
  };
  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[pi[b]] : c < L[pi[a]])) return;
    int x, y, z; sh_rng(a, b, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    if (acc(dg, de, dc) && st.can_shift_r(x, y, z)) { st.app_shift_r(x, y, z, dg, de, dc); done(); }
  };
  bool uc = !pc && has_ew();
  // Long anneals favour block shifts over swaps; reversals of asymmetric
  // routes are almost never accepted.
  int c1 = 350, c2 = pinned_cnt >= max(3, N / 25) ? 600 : 900, c3 = 960, c4 = c3 + (sym_ratio > 0.65 ? 240 : (sym_ratio > 0.35 ? 80 : 0));
  int wt = c4 + (uc && !dense_pins ? 330 : 0);
  i64 og = st.G; int nu = vsz(unpinned_pos);
  auto pu = [&]() { return (pinned_cnt > 0 && nu > 0) ? unpinned_pos[rng.ri(nu)] : rng.rr(1, N); };
  auto drg = [&](int u, int& lo, int& hi) {
    lo = L[u]; hi = R[u];
    if (has_dag && no_win) { for (int w : tin[u]) lo = max(lo, pos[w] + 1); for (int w : tout[u]) hi = min(hi, pos[w] - 1); }
  };
  VI bad = uc ? get_worst_cuts(st, g_alpha(st.G), 44) : VI{};
  for (u64 i = 0; ; ++i) {
    if (!td) ++tn;
    if (pc && st.cost <= B) break;
    if (!pc && (i & 63) == 0) { gs += st.cost > B; ++gc; }
    if ((i & 4095) == 0) {
      double nw = elapsed_sec(); if (nw >= tcap) break;
      double pr = (nw - ts) / dur;
      if (!td && tn >= 16384) {
        if (pr < 0.08 && ta < tn * 0.06 && T0 < 0.04) { T0 = min(0.04, T0 * 1.65); lr = log(T1 / T0); }
        else td = true;
        tn = ta = 0;
      }
      T = T0 * exp(lr * pr);
      if (!pc && gc > 0) {
        double fr = gs / gc; gs = 0.0; gc = 0;
        if (pr > 0.88 ? (fr > 0.0 || st.cost > B) : fr > 0.3) pen = min(1e6, pen * (pr > 0.88 ? 1.6 : 1.25));
        else if (fr < 0.08 && st.cost >= fB(0.97)) pen = max(0.25, pen * 0.85);
        cf = ep(st.G, st.E, st.cost);
      }
      if (uc && (i & 16383) == 0) bad = get_worst_cuts(st, g_alpha(st.G), 44);
      if (!pc && (i & 65535) == 0 && llabs(st.G - og) > max(5000LL, (Q_s + og) / 25)) { og = st.G; rebuild_candidates(g_alpha(st.G)); }
    }
    int m = rng.ri(wt);
    if (m < c1) {
      int a = pu(), u = pi[a], lo, hi, c; drg(u, lo, hi);
      if (lo >= hi) continue;
      if (uc && rng.ri(100) < 88 && (cand_in_cnt[u] || cand_out_cnt[u])) {
        if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
        else { c = pco(u); if (c > a) --c; }
        if (c < lo || c > hi) c = rng.rr(lo, hi);
      } else { int d = rng.ri(2) ? N : min(N, max(8, avg_win / 2)); c = rng.rr(max(lo, a - d), min(hi, a + d)); }
      tsh(a, a, c);
    } else if (m < c2) {
      int a, b, c = -1, r = rng.ri(100), s = vsz(bad);
      if (!no_constraints && !pc && r >= 48) {
        // Long shifts tend to hit a deadline or a precedence arc.
        // Rotate local blocks of varying scale, keeping both interiors.
        int h = rng.rr(2, min(N, 4 << rng.ri(4))), p = rng.rr(1, N - h + 1);
        tsh(p, rng.rr(p, p + h - 2), p + h - 1);
        continue;
      } else if (uc && s && r < 28) {
        int k = bad[rng.ri(min(s, 18))], x = pi[k]; if (!cand_out_cnt[x]) continue;
        int p = pco(x);
        if (p > k + 1) { a = k + 1; b = p - 1; }
        else if (p < k) { int q = s >= 2 && !rng.ri(2) ? bad[rng.ri(s)] : rng.rr(p, k - 1); a = p; b = (q >= p && q < k) ? q : rng.rr(p, k - 1); c = k; }
        else continue;
      } else if (s >= 3 && r < 60) {
        int l = rng.ri(100) < 70 ? min(s, 18) : s, x = bad[rng.ri(l)], y = bad[rng.ri(l)];
        if (x == y) continue;
        if (x > y) swap(x, y);
        a = x + 1; b = y;
      } else {
        int x = rng.ri(100), l = rng.rr(2, max(2, min(N - 1, x < 45 ? 5 : (x < 78 ? 20 : max(2, N / 3)))));
        a = rng.rr(1, N - l + 1); b = a + l - 1;
      }
      int u = pi[a], v = pi[b];
      if (c < 1) {
        if (uc && rng.ri(100) < 88 && (cand_in_cnt[u] || cand_out_cnt[v])) {
          if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[v]) { int p = pci(u); c = p > b ? p : p + 1; }
          else { int p = pco(v); c = p < a ? p : p - 1; }
        } else c = (s && !rng.ri(2)) ? bad[rng.ri(s)] : rng.rr(L[u], R[v]);
      }
      tsh(a, b, c);
    } else if (m < c3) {
      int a = pu(), u = pi[a], lo, hi; drg(u, lo, hi);
      if (lo >= hi) continue;
      int b = (!rng.ri(5) && a < hi) ? a + 1 : ((uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) ? (((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) ? pci(u) + 1 : pco(u) - 1) : rng.rr(lo, hi));
      if (b < lo || b > hi || b == a) continue;
      if (a > b) swap(a, b);
      if (b > R[pi[a]] || a < L[pi[b]]) continue;
      i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
      if (acc(dg, de, dc) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); done(); }
    } else if (m < c4) {
      int a = pu(); if (a >= N) continue; int l = min(N, R[pi[a]]); if (l <= a) continue;
      int b = (uc && sym_ratio > 0.45 && rng.ri(100) < 70 && a > 1 && cand_out_cnt[pi[a - 1]]) ? pco(pi[a - 1]) : rng.rr(a + 1, rng.ri(2) ? min(l, a + max(4, min(60, avg_win))) : l);
      if (b <= a || b > l || a < L[pi[b]]) continue;
      i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
      if (acc(dg, de, dc) && st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); done(); }
    } else {
      // A cyclic reassignment of three cut heads is a block shift.
      // Draw two of its new arcs from the candidate graph.
      int x = rng.rr(1, N - 1);
      if (!cand_out_cnt[pi[x]]) continue;
      int y = pco(pi[x]) - 1;
      if (y == x || !y || !cand_out_cnt[pi[y]]) continue;
      int z = pco(pi[y]) - 1;
      if (x < y) {
        if (z > y) tsh(x + 1, y, z);
        else if (z < x) tsh(z + 1, x, y);
      } else if (y < z && z < x) tsh(y + 1, z, x);
    }
  }
  if (pc) { if (st.cost > bc) st.init(ba); }
  else if (has_best && best_cost >= fB(0.94)) mu_lam = clamp(0.5 * mu_lam + 0.5 * pen, 0.0, 200.0);
  else mu_lam *= 0.5;
}

NOINL void repair_budget(State& st, double tcap, Rng& rng) {
  if (st.cost <= B) return;
  run_vnd(st, true, cap_add(tcap, 0.14), true); if (st.cost <= B) return;
  run_lns(st, true, cap_add(tcap, 0.14), rng, true); if (st.cost <= B) return;
  run_sa(st, tcap, rng, 1.0, 1.0, true);
  if (st.cost <= B) { try_st(st); return; }
  if (elapsed_sec() < tcap) run_vnd(st, true, tcap, true);
}

NOINL void perturb(State& st, Rng& rng, int str) {
  if (N < 8 || str <= 0) return;
  if (no_constraints && sym_ratio > 0.5 && N >= 16 && rng.ri(3) != 0) {
    int p1 = rng.rr(2, N / 3), p2 = rng.rr(p1 + 2, 2 * N / 3), p3 = rng.rr(p2 + 2, N - 2);
    static int tpi[MAXN + 2]; tpi[0] = tpi[N + 1] = N; int q = 1;
    for (int k = 1; k <= p1; ++k) tpi[q++] = st.pi[k];
    for (int k = p3 + 1; k <= N; ++k) tpi[q++] = st.pi[k];
    for (int k = p2 + 1; k <= p3; ++k) tpi[q++] = st.pi[k];
    for (int k = p1 + 1; k <= p2; ++k) tpi[q++] = st.pi[k];
    i64 ng, ne, nc; bool ok; eval_orig(tpi, ng, ne, nc, ok);
    if (ok && nc <= fB(1.04)) { st.init(tpi); try_st(st); return; }
  }
  int app = 0, nu = vsz(unpinned_pos); i64 limc = fB(1.04);
  for (int t = 0; t < str * 14 && app < str; ++t) {
    i64 dg, de, dc;
    if (!dense_pins && !rng.ri(2)) {
      int len = rng.rr(1, min(max(1, N / 6), 30)), a = rng.rr(1, N - len + 1), b = a + len - 1, c = rng.rr(L[st.pi[a]], R[st.pi[b]]);
      if (c >= a && c <= b) continue;
      int x, y, z; sh_rng(a, b, c, x, y, z);
      if (st.can_shift_r(x, y, z)) { ev_shift_r(st, x, y, z, dg, de, dc); if (st.cost + dc <= limc) { st.app_shift_r(x, y, z, dg, de, dc); try_st(st); ++app; } }
    } else {
      int a = (pinned_cnt > 0 && nu > 0) ? unpinned_pos[rng.ri(nu)] : rng.rr(1, N - 1);
      int u = st.pi[a], hi = min(N, R[u]);
      if (has_dag) for (int w : tout[u]) if (st.pos[w] - 1 < hi) hi = st.pos[w] - 1;
      if (a >= N || is_pinned[u] || hi <= a) continue;
      int b = rng.rr(a + 1, hi); if (is_pinned[st.pi[b]]) continue;
      if (st.can_swap1(a, b)) { ev_swap1(st, a, b, dg, de, dc); if (st.cost + dc <= limc) { st.app_swap1(a, b, dg, de, dc); try_st(st); ++app; } }
    }
  }
}

NOINL void print_sol(const int* pi) {
  static char ob[1 << 16]; char* p = ob;
  for (int k = 1; k <= N; ++k) {
    if (k > 1) *p++ = ' ';
    int v = pi[k] + 1, tp = 0; char t[8];
    while (v) { t[tp++] = (char)('0' + v % 10); v /= 10; }
    while (tp) *p++ = t[--tp];
  }
  *p++ = '\n'; fwrite(ob, 1, (size_t)(p - ob), stdout);
}

struct CS { Arr pi; i64 g = 0, e = 0, c = 0; bool ok = false, feas = false; long double pts = -1; int tag = 0; };
struct EdfGrd { double av, cw; };
struct EdfAp { double av; const int* nap; };
double edf_key(int u, int, int, void* p) {
  int m = *(const int*)p;
  return m == 0 ? -(double)R[u] * 1e6 - smith_rk[u] : m == 1 ? (double)L[u] * 1e6 + smith_rk[u] : m == 2 ? -(double)smith_rk[u] : m == 3 ? (double)smith_rk[u] : m == 4 ? -(double)sidney_rk[u] : (double)sidney_rk[u];
}
double edf_greedy(int u, int pr, int k, void* p) {
  const auto& c = *(const EdfGrd*)p;
  return (pr < N ? e_val(pr, u, c.av) : 0.0) - c.cw * 0.002 * sidney_rk[u] / N + (R[u] - k < 5 ? 1e-4 / max(1, R[u] - k + 1) : 0.0);
}
double edf_ap_guide(int u, int pr, int, void* p) {
  const auto& c = *(const EdfAp*)p;
  return ((pr < N && c.nap[pr] == u) ? 10.0 : 0.0) + (pr < N ? e_val(pr, u, c.av) : 0.0) - 0.0004 * (cost_matters ? (double)sidney_rk[u] : 0.5 * (L[u] + R[u])) / N;
}
double edf_sidney_jit(int u, int, int, void* p) { return -sidney_rk[u] + ((Rng*)p)->r01() * 100.0; }

NOINL void add_cand(vector<CS>& inits, const int* a, int tag) {
  CS s; copy_pi(s.pi.data(), a); s.tag = tag;
  eval_orig(s.pi.data(), s.g, s.e, s.c, s.ok); if (!s.ok) return;
  s.feas = s.c <= B; if (s.feas) { s.pts = compute_pts(s.g, s.e, s.c); try_best(s.pi.data(), s.g, s.e, s.c); }
  inits.push_back(std::move(s));
}
inline bool cs_better(const CS& a, const CS& b) { return a.feas != b.feas ? a.feas > b.feas : (a.feas ? a.pts > b.pts : a.c < b.c); }
NOINL void sort_inits(vector<CS>& inits) {
  for (int i = 1; i < vsz(inits); ++i) {
    CS k = std::move(inits[i]); int j = i;
    while (j > 0 && cs_better(k, inits[j - 1])) { inits[j] = std::move(inits[j - 1]); --j; }
    inits[j] = std::move(k);
  }
}

NOINL void repair_ap_cand(vector<CS>& inits, const int* tpi, double alpha, double tcap, int tag, int ec, bool hm) {
  i64 g, e, c; bool ok; eval_orig(tpi, g, e, c, ok);
  if (ok) { add_cand(inits, tpi, tag); return; }
  static int cpi[MAXN + 2], ps[MAXN], np[MAXN];
  if (has_dag) {
    double mu = cost_matters ? (hm ? invB * 3.0 : invB) : 0.0;
    for (int d = 0; d < 2; ++d) {
      copy_pi(cpi, tpi); for (int k = 1; k <= N; ++k) ps[cpi[k]] = k;
      int s = d ? -1 : 1;
      for (int i = 0; i < N; ++i) {
        int u = topo[d ? N - 1 - i : i], m = d ? N + 1 : 0, p = ps[u];
        for (int w : (d ? tout[u] : tin[u])) m = d ? min(m, ps[w]) : max(m, ps[w]);
        if (d ? (p > m) : (p < m)) {
          int b = m, r = d ? max(1, L[u]) : min(N, R[u]); double bs = -1e30; i64 sO = 0, sP = 0;
          for (int q = p + s; d ? (q >= r) : (q <= r); q += s) {
            int w = cpi[q]; sO += O[w]; sP += P[w];
            if (d ? (q <= m) : (q >= m)) {
              int x = d ? cpi[q - 1] : w, y = d ? w : cpi[q + 1];
              i64 dc = d ? (O[u] * sP - P[u] * sO) : (P[u] * sO - O[u] * sP);
              double sc = e_val(x, u, alpha) + e_val(u, y, alpha) - e_val(x, y, alpha) - mu * dc;
              if (sc > bs) { bs = sc; b = q; }
            }
          }
          for (int k = p; k != b; k += s) { cpi[k] = cpi[k + s]; ps[cpi[k]] = k; }
          cpi[b] = u; ps[u] = b;
        }
      }
      eval_orig(cpi, g, e, c, ok);
      if (ok) { if (c > B && cost_matters) ratio_repair(cpi); add_cand(inits, cpi, tag); }
    }
  }
  if (ec > 0) {
    fill(np, np + N, -1);
    for (int k = 1; k < N; ++k) if (!forbid_adj[tpi[k]][tpi[k + 1]]) np[tpi[k]] = tpi[k + 1];
    EdfAp ctx{alpha, np};
    if (build_edf(cpi, true, edf_ap_guide, &ctx, ec, tcap)) add_cand(inits, cpi, tag);
  }
}

NOINL i64 run_ap_one(vector<CS>& inits, const VI& all, double alpha, int tag, double tcap,
                     VD* out_du = nullptr, VD* out_dv = nullptr) {
  if (elapsed_sec() >= tcap) return -1;
  VI path;
  if (!build_ap_path(all, alpha, 0.0, path, tcap, -1, -1, out_du, out_dv)) return -1;
  i64 g = 0; for (int i = 0; i + 1 < N; ++i) g += S_mat[path[i]][path[i + 1]];
  static int tpi[MAXN + 2]; tpi[0] = tpi[N + 1] = N; for (int i = 0; i < N; ++i) tpi[i + 1] = path[i];
  if (no_constraints) {
    best_cyclic_rot(tpi); add_cand(inits, tpi, tag);
    if (sym_ratio > 0.7) { reverse(tpi + 1, tpi + N + 1); best_cyclic_rot(tpi); add_cand(inits, tpi, tag + 100); }
  } else repair_ap_cand(inits, tpi, alpha, tcap, tag, 40, false);
  return g;
}

NOINL void run_groups_ap(vector<CS>& inits, const VVI& grps, double alpha, double tcap, int tag, double mm) {
  if (elapsed_sec() >= tcap) return;
  static int tpi[MAXN + 2]; tpi[0] = tpi[N + 1] = N; int p = 1;
  for (const auto& g : grps) {
    VI s; int e = p > 1 ? tpi[p - 1] : -1;
    if (vsz(g) <= 1 || !build_ap_path(g, alpha, mm, s, tcap, e, -1)) s = g;
    for (int u : s) tpi[p++] = u;
  }
  if (p == N + 1) repair_ap_cand(inits, tpi, alpha, tcap, tag, (!no_win || !has_dag) ? 32 : 0, true);
}

NOINL void phase_ap_bands(vector<CS>& inits, double alpha, double tcap, const VD& du, const VD& dv) {
  bool hdu = (vsz(du) >= N && vsz(dv) >= N);
  static bool fr[MAXN]; int nf = 0;
  for (int i = 0; i < N; ++i) { fr[i] = ((P[i] * totO + O[i] * totP) * invB < 0.02); nf += fr[i]; }
  VD bdu = du, bdv = dv;
  auto rde = [&](VVI bds, double mu, int tag, double mm, bool top2 = false) {
    if (!hdu || bds.size() < 2 || elapsed_sec() >= tcap) return;
    static int bnd[MAXN]; i64 bO[32], bP[32], pO[32], sP[32]; double i1[32], i2[32], o1[32], o2[32];
    for (int em = 0; em < 4 && elapsed_sec() < tcap; ++em) {
      int nb = vsz(bds); if (nb < 2 || nb > 32) break;
      for (int c = 0; c < nb; ++c) { bO[c] = bP[c] = 0; for (int u : bds[c]) { bnd[u] = c; bO[c] += O[u]; bP[c] += P[u]; } }
      pO[0] = sP[nb - 1] = 0;
      for (int c = 1; c < nb; ++c) pO[c] = pO[c - 1] + bO[c - 1];
      for (int c = nb - 2; c >= 0; --c) sP[c] = sP[c + 1] + bP[c + 1];
      bool sk = (em == 0 && nf > 0 && nf < N / 2);
      VVI nbds(nb); int mv = 0;
      for (int u = 0; u < N; ++u) {
        for (int c = 0; c < nb; ++c) i1[c] = i2[c] = o1[c] = o2[c] = -1e30;
        for (int v = 0; v < N; ++v) if (v != u && (!sk || !fr[v])) {
          int c = bnd[v]; double vi = e_val(v, u, alpha) + bdu[v], vo = e_val(u, v, alpha) + bdv[v];
          if (vi > i1[c]) { i2[c] = i1[c]; i1[c] = vi; } else if (vi > i2[c]) i2[c] = vi;
          if (vo > o1[c]) { o2[c] = o1[c]; o1[c] = vo; } else if (vo > o2[c]) o2[c] = vo;
        }
        int bc = bnd[u]; double bs = -1e30;
        for (int c = 0; c < nb; ++c) if (i1[c] > -1e29) {
          i64 oi = bO[c] - (bnd[u] == c ? O[u] : 0), pi = bP[c] - (bnd[u] == c ? P[u] : 0);
          double af = (top2 && i2[c] > -1e29) ? (0.5 * (i1[c] + i2[c] + o1[c] + o2[c])) : (i1[c] + o1[c]);
          double sc = af - mu * invB * (P[u] * (pO[c] + (oi >> 1)) + O[u] * (sP[c] + (pi >> 1)));
          if (sc > bs) { bs = sc; bc = c; }
        }
        mv += (bc != bnd[u]); nbds[bc].push_back(u);
      }
      bds.clear(); for (auto& g : nbds) if (!g.empty()) bds.push_back(std::move(g));
      if (!mv) break;
    }
    if (bds.size() >= 2) run_groups_ap(inits, bds, alpha, tcap, tag, mm);
  };
  VVI sg;
  for (int i = 0; i < N; ) { int j = i + 1; while (j < N && O[smith_ord[i]] * P[smith_ord[j]] == O[smith_ord[j]] * P[smith_ord[i]]) ++j; sg.emplace_back(smith_ord + i, smith_ord + j); i = j; }
  if (sg.size() >= 2 && sg.size() <= 32) {
    run_groups_ap(inits, sg, alpha, tcap, 31, 0.0);
    if (sg.size() <= 16) {
      if (hdu && elapsed_sec() < tcap) {
        int s = N + 1; VD m(s * s, 0.0), d1, d2; VI r;
        for (int i = 0; i < N; ++i) { m[i * s + i] = 1e18; for (int j = 0; j < N; ++j) if (i != j) m[j * s + i] = -e_val(i, j, alpha); }
        m[N * s + N] = 1e18;
        if (hungarian_rect(s, s, m, r, tcap, &d1, &d2)) for (int i = 0; i < N; ++i) { bdu[i] = 0.5 * (du[i] + d2[i]); bdv[i] = 0.5 * (dv[i] + d1[i]); }
      }
      rde(sg, 1.0, 30, 0.0, false); rde(sg, 1.0, 130, 0.0, true);
    }
  }
  for (int K : {2, 3, 4, 6, 8, 12, 16}) if (K * 3 <= N && elapsed_sec() < tcap) {
    VVI bg; for (int i = 0; i < K; ++i) bg.emplace_back(smith_ord + i * N / K, smith_ord + (i + 1) * N / K);
    run_groups_ap(inits, bg, alpha, tcap, 32 + K, 0.25);
    if (K <= 3 && elapsed_sec() < tcap) run_groups_ap(inits, bg, alpha, tcap, 160 + K, 1.8);
    if ((K == 2 && smith_cost < fB(0.75)) || (K >= 3 && K <= 8)) {
      rde(bg, 1.0, 140 + K, 0.35, false); if (K <= 6) rde(bg, 2.2, 150 + K, 0.6, false);
    }
    if (K == 8) for (int f = 0; f < 3 && elapsed_sec() < tcap; ++f) {
      double cap = (f == 0 ? 0.005 : (f == 1 ? 0.02 : 0.06)) * B; VVI cg;
      for (int i = 0; i < N; ) {
        VI g; i64 gO = 0, gP = 0, rc = 0;
        while (i < N) { int u = smith_ord[i]; i64 ar = O[u] * gP - P[u] * gO; if (!g.empty() && rc + ar > cap) break; rc += ar; gO += O[u]; gP += P[u]; g.push_back(u); ++i; }
        cg.push_back(std::move(g));
      }
      if (cg.size() >= 2 && cg.size() <= 40) run_groups_ap(inits, cg, alpha, tcap, 170 + f, 0.4);
    }
  }
}

NOINL void phase_ap(vector<CS>& inits, double& alpha, double tcap) {
  VI all(N); iota(all.begin(), all.end(), 0);
  VD du, dv, tdu, tdv;
  i64 g0 = run_ap_one(inits, all, alpha, 20, tcap, &du, &dv);
  if (g0 >= 0 && alpha * (Q_s + g0) < 0.94 && elapsed_sec() < tcap) {
    double lo = alpha, hi = min(alpha * 25.0, g_alpha(g0)); long double bp = has_best ? best_pts : -1.0L;
    for (int i = 0; i < (no_constraints ? 7 : 4) && hi > lo * (no_constraints ? 1.015 : 1.05) && elapsed_sec() < tcap; ++i) {
      double m = sqrt(lo * hi); i64 g = run_ap_one(inits, all, m, 29, tcap, &tdu, &tdv);
      if (g < 0) break;
      (m * (Q_s + g) < 1.0 ? lo : hi) = m;
      if (has_best && best_pts > bp) { bp = best_pts; du = tdu; dv = tdv; }
    }
    alpha = sqrt(lo * hi);
    if (no_constraints && elapsed_sec() < tcap && run_ap_one(inits, all, alpha, 29, tcap, &tdu, &tdv) >= 0) { du = std::move(tdu); dv = std::move(tdv); }
  }
  if (no_constraints && cost_matters && N >= 20) phase_ap_bands(inits, alpha, tcap, du, dv);
  if (!no_constraints && elapsed_sec() < tcap) {
    auto tst = [&](const VVI& grps, int t0) {
      if (grps.size() < 2 || elapsed_sec() >= tcap) return;
      int p = 1, mx = 0;
      for (const auto& g : grps) {
        int s = vsz(g), hi = p + s - 1; mx = max(mx, s);
        for (int u : g) if (L[u] > hi || R[u] < p) return;
        p = hi + 1;
      }
      if (p != N + 1 || mx < 4) return;
      run_groups_ap(inits, grps, alpha, tcap, t0, cost_matters ? 0.25 : 0.0);
      if (cost_matters && mx >= 24 && elapsed_sec() < tcap) {
        VVI sg; bool sp = false;
        for (const auto& g : grps) {
          int s = vsz(g); bool ic = (s >= 24);
          if (ic && has_dag) { Bits d{}; for (int u : g) d.orw(desc_[u], NW); for (int u : g) if (d.test(u)) { ic = false; break; } }
          if (!ic) { sg.push_back(g); continue; }
          sp = true; auto a = g; sort(a.data(), a.data() + s, smith_less);
          sg.emplace_back(a.begin(), a.begin() + s / 2); sg.emplace_back(a.begin() + s / 2, a.end());
        }
        if (sp) run_groups_ap(inits, sg, alpha, tcap, t0 + 2, 0.35);
      }
    };
    int hn = 0;
    if (!no_win) {
      static int cl[MAXN + 2], cr[MAXN + 2];
      memset(cl, 0, sizeof(int) * (N + 2)); memset(cr, 0, sizeof(int) * (N + 2));
      for (int i = 0; i < N; ++i) { ++cl[L[i]]; ++cr[R[i]]; }
      for (int k = 1; k <= N; ++k) { cl[k] += cl[k - 1]; cr[k] += cr[k - 1]; }
      VVI hg; int pv = 0;
      for (int k = 1; k <= N; ++k) if (cl[k] == k && cr[k] == k) {
        VI b; for (int i = 0; i < N; ++i) if (L[i] > pv && R[i] <= k) b.push_back(i);
        hg.push_back(std::move(b)); pv = k;
      }
      if (hg.size() >= 2 && hg.size() <= 40) { hn = vsz(hg); tst(hg, 50); }
    }
    if (has_dag && elapsed_sec() < tcap) {
      int m = *max_element(dag_lvl, dag_lvl + N);
      if (m >= 1 && m <= 30 && m + 1 != hn) {
        VVI lg(m + 1); for (int i = 0; i < N; ++i) lg[dag_lvl[i]].push_back(i);
        tst(lg, 56);
      }
    }
    if (cost_matters && N >= 20 && M <= N && no_win && !has_pav_diff && elapsed_sec() < tcap)
      phase_ap_bands(inits, alpha, cap_add(tcap, 0.22), du, dv);
  }
}

bool partition_crossover(const int* pA, const int* pB, double alpha);
NOINL void phase_beam_p0(vector<CS>& inits, double alpha, bool em, Rng& rng) {
  static int tpi[MAXN + 2], bpi[MAXN + 2];
  double tcap = cap_add(TL * 0.56, max_active <= 64 ? min(0.95, TL * 0.25) : min(1.32, TL * 0.34));
  bool do_bm = (!no_constraints && (em || (cost_matters && max_active <= 64))) || (no_constraints && em && cost_matters);
  if (do_bm && elapsed_sec() < tcap) {
    double ba = has_best ? g_alpha(best_G) : alpha, ldt = 0.02;
    i64 g = 0, e = 0, c = 0; bool unc = false;
    int bwm = max(512, 96000000 / max(1, N * 36));
    auto rfb = [&](double al, double mu, int bw, bool hp, int tg, double mcw, int apm, bool bwd, int* op = nullptr) {
      if (elapsed_sec() >= tcap) return false;
      bool u = false; double dt = 0.0;
      if (!frontier_beam(al, 2.0e-6, mu, min(bw, bwm), hp, tpi, g, e, c, tcap, &u, mcw, apm, bwd, &dt)) return false;
      ldt = max(0.008, dt);
      if (c > B && cost_matters) { ratio_repair(tpi); bool ok; eval_orig(tpi, g, e, c, ok); }
      add_cand(inits, tpi, tg); unc = u;
      if (op) copy_pi(op, tpi);
      return true;
    };
    if (max_active <= 64) {
      int bwf = clamp(450000 / max(1, N * max(8, max_active)), 220, 900);
      double mc0 = (em && cost_matters) ? 0.5 : 0.0, mu0 = cost_matters ? invB : 0.0;
      int ap2 = em ? 2 : 0; auto ao = [&](double a) { return em ? a : 0.0; };
      bool ok0 = rfb(ao(ba), mu0, bwf, true, 70, mc0, em ? 1 : 0, false, bpi);
      double dt0 = ldt; if (has_best) ba = g_alpha(best_G);
      int bw2 = bwf;
      if (!unc && elapsed_sec() < tcap) {
        bw2 = clamp((int)(bwf * ((tcap - elapsed_sec()) * 0.45 / dt0)), bwf + 120, max_active <= 40 ? 18000 : 4000);
        ok0 = rfb(ao(ba), mu0, bw2, true, 71, mc0, ap2, false, bpi) || ok0;
        if (has_best) ba = g_alpha(best_G);
      }
      if (ok0 && unc && c <= B && elapsed_sec() < tcap) {
        double ba2 = g_alpha(g); bool hpe = (B == dag_pair_lb);
        for (int i = 0; i < (em ? 3 : 1) && elapsed_sec() < tcap; ++i) {
          if (!rfb(ao(ba2), invB, max(3000, bw2), hpe, 73 + i, 0.0, 0, false) || !unc || c > B) break;
          if (!em) { proved_exact = true; break; }
          double na = g_alpha(g); if (fabs(na - ba2) <= ba2 * 1e-7) { proved_exact = true; break; }
          ba2 = na;
        }
      }
      if (!proved_exact && elapsed_sec() < tcap) {
        int bwb = clamp((int)(bwf * ((tcap - elapsed_sec()) * 0.85 / dt0)), 220, min(bw2, 2400));
        if (rfb(ao(ba), mu0, bwb, true, 72, mc0, ap2, true) && ok0) partition_crossover(bpi, tpi, ba);
        if (cost_matters && em && elapsed_sec() < tcap) {
          rfb(ba, invB * 3.0, min(1100, bwf * 2), true, 76, 1.0, 2, false);
          if (has_best && best_cost >= fB(0.96) && elapsed_sec() < tcap)
            rfb(ba, invB * 10.0, min(900, bwf * 2), true, 77, 1.0, 2, false);
        }
      }
    } else {
      double end_beam = tcap;
      tcap = cap_add(tcap, 0.52);
      bool linked = !no_constraints && rfb(alpha, 0.0, 1400, true, 78, 0.0, -1, false);
      tcap = end_beam;
      int bw1 = no_constraints ? 180 : (has_pav_diff ? 320 : (max_active <= 120 ? 640 : 380));
      double pm = sid_cost > fB(0.95) ? 5.0 : (sid_cost > fB(0.85) ? 2.0 : 1.0);
      double mu1 = cost_matters ? (has_pav_diff ? invB * pm : invB) : 0.0, mc1 = cost_matters ? (has_pav_diff ? 0.0 : 0.75) : 0.0;
      long double pp = has_best ? best_pts : -1.0L;
      bool ok0 = rfb(ba, mu1, bw1, true, 70, mc1, has_pav_diff ? 0 : 1, false, bpi);
      double dt0 = ldt; i64 lc = c;
      bool lag = ok0 && pp > 0.0L && (no_constraints ? (c > B || compute_pts(g, e, c) < pp * 0.992L) : ((!has_pav_diff || linked) && c <= B && compute_pts(g, e, c) < pp * 0.975L));
      if (has_best) ba = g_alpha(best_G);
      if (!lag && elapsed_sec() < tcap) {
        double r = tcap - elapsed_sec();
        int eb = (int)(bw1 * (r * 0.45 / dt0)), mf = (int)(bw1 * (r * 0.80 / dt0)), bw2 = bw1, ap2 = has_pav_diff ? 0 : 2;
        double mu2 = has_pav_diff ? ((!ok0 || lc > B) ? mu1 * 1.8 : max(invB, mu1 * (lc < fB(0.995) ? 0.65 : 0.80))) : mu1;
        double mc2 = cost_matters ? (has_pav_diff ? 0.0 : 1.0) : 0.0;
        if (eb >= bw1 + 60 || (has_pav_diff && mf >= 220)) {
          bw2 = clamp(eb, min(mf, has_pav_diff ? 220 : bw1 + 60), min(mf, has_pav_diff ? 1400 : 2200));
          ok0 = rfb(ba, mu2, bw2, true, 71, mc2, ap2, false, bpi) || ok0;
          if (has_best) ba = g_alpha(best_G);
        }
        double r2 = tcap - elapsed_sec();
        if (r2 >= dt0 * 0.40) {
          int bwb = clamp((int)(bw1 * (r2 * 0.85 / dt0)), 180, min(bw2, has_pav_diff ? 1100 : 1600));
          if (rfb(ba, mu2, bwb, true, 72, mc2, ap2, true) && ok0) partition_crossover(bpi, tpi, ba);
        }
        if (cost_matters && !has_pav_diff && has_best && best_cost >= fB(0.96) && elapsed_sec() < tcap)
          rfb(ba, invB * 3.5, min(1000, bw2), true, 76, 1.0, 2, false);
        // Fixed positions block most shift moves. Spend some of that
        // local-search budget on two more cost-aware constructions.
        if (dense_pins && has_best && cost_matters && !linked) {
          tcap = cap_add(TL * 0.64, 1.05);
          bool ok = rfb(ba, 2 * invB, 800, true, 79, 1.0, 2, true, bpi);
          if (rfb(ba, 2 * invB, 720, true, 79, 1.0, 2, false) && ok) partition_crossover(bpi, tpi, ba);
        }
      }
    }
  }
  if (inits.empty()) {
    CS s; s.pi[0] = s.pi[N + 1] = N; for (int i = 0; i < N; ++i) s.pi[i + 1] = topo[i];
    eval_orig(s.pi.data(), s.g, s.e, s.c, s.ok); inits.push_back(std::move(s));
  }
  sort_inits(inits);

  if (!has_best) {
    propagate(true, cap_add(TL * 0.52, 0.15)); compute_cost_lb();
    if (has_dag) compute_sidney(cap_add(TL * 0.56, 0.12));
    double p0 = cap_add(TL * 0.62, 0.22);
    for (int q = 0; q < 3 && elapsed_sec() < p0; ++q) {
      int m = q == 0 ? 4 : (q == 1 ? 2 : 5);
      if (build_edf(tpi, q < 2, edf_key, &m, 128, p0)) add_cand(inits, tpi, 80 + q);
    }
    sort_inits(inits);
    for (int r = 0; !has_best && elapsed_sec() < TL * 0.90; ++r) {
      int idx = min(r, vsz(inits) - 1); State st; st.init(inits[idx].pi.data());
      if (!inits[idx].ok) soft_feas_sa(st, cap_add(TL * 0.94, 0.6), rng);
      else {
        repair_budget(st, cap_add(TL * 0.90, 0.45), rng);
        if (st.cost <= B && try_best_chk(st.pi)) break;
        if (r >= 2 && !has_best) soft_feas_sa(st, cap_add(TL * 0.94, 0.6), rng);
      }
      if (r >= 6 && !has_best && elapsed_sec() < TL * 0.88 && build_edf(tpi, true, edf_sidney_jit, &rng, 32, cap_add(TL * 0.90, 0.08))) { add_cand(inits, tpi, 85 + r); sort_inits(inits); }
    }
  }
  if (has_best && cost_matters && best_cost >= fB(0.988)) {
    double bs = 0.0, f0 = fast_obj(best_G, best_E, 0);
    for (const auto& cs : inits) if (!cs.feas && cs.ok && cs.c > best_cost) {
      double dcb = (cs.c - best_cost) * invB, df = fast_obj(cs.g, cs.e, 0) - f0;
      if (dcb > 1e-4 && df > 0.0) bs = max(bs, df / dcb);
    }
    mu_lam = clamp(bs - 1.0, 0.0, 40.0);
    if (best_cost >= fB(0.995)) mu_lam = max(mu_lam, 3.0);
  }
}

// Exact O(N) Partition Crossover (2-state Lagrangian DP over common prefix-set cuts!)
NOINL bool partition_crossover(const int* pA, const int* pB, double alpha) {
  static int cts[MAXN + 2], hd[MAXN][2], tl[MAXN][2], tpi[MAXN + 2];
  static i64 bg[MAXN][2], be[MAXN][2], bc[MAXN][2]; static int8_t par[MAXN][2], ch[MAXN];
  int m = 0, d = 0; cts[0] = 0; u64 xa = 0, xb = 0, sa = 0, sb = 0;
  for (int k = 1; k <= N; ++k) { xa ^= zob[pA[k]]; xb ^= zob[pB[k]]; sa += zob2[pA[k]]; sb += zob2[pB[k]]; if (xa == xb && sa == sb) cts[++m] = k; }
  if (m < 2) return false;
  i64 x0 = L0;
  for (int i = 0; i < m; ++i) {
    int lo = cts[i] + 1, hi = cts[i + 1];
    for (int k = lo; k <= hi; ++k) if (pA[k] != pB[k]) { ++d; break; }
    for (int c = 0; c < 2; ++c) {
      const int* q = c ? pB : pA; i64 x = x0, cs = 0, g = 0, e = 0;
      for (int k = lo; k <= hi; ++k) { int u = q[k]; cs += P[u] * x + Pout[u] * O[u]; x += O[u]; if (k < hi) { g += S_mat[u][q[k + 1]]; e += R_mat[u][q[k + 1]]; } }
      bg[i][c] = g; be[i][c] = e; bc[i][c] = cs; hd[i][c] = q[lo]; tl[i][c] = q[hi];
    }
    for (int k = lo; k <= hi; ++k) x0 += O[pA[k]];
  }
  if (d < 2) return false;
  tpi[0] = tpi[N + 1] = N; bool any = false; long double bp = has_best ? best_pts : -1.0L;
  auto rdp = [&](double mu, i64& oc, bool& okf) -> bool {
    auto sv = [&](int i, int c) { return alpha * bg[i][c] - 2.0e-6 * be[i][c] - mu * bc[i][c]; };
    double dp[2] = {sv(0, 0), sv(0, 1)};
    for (int i = 1; i < m; ++i) {
      double nd[2];
      for (int c = 0; c < 2; ++c) {
        double v0 = dp[0] + e_val(tl[i - 1][0], hd[i][c], alpha), v1 = dp[1] + e_val(tl[i - 1][1], hd[i][c], alpha);
        par[i][c] = v1 > v0; nd[c] = max(v0, v1) + sv(i, c);
      }
      dp[0] = nd[0]; dp[1] = nd[1];
    }
    int c = dp[1] > dp[0], mk = 0;
    for (int i = m - 1; i >= 0; --i) { ch[i] = (int8_t)c; mk |= 1 << c; if (i) c = par[i][c]; }
    if (mk != 3) { oc = 0; okf = false; return false; }
    for (int i = 0; i < m; ++i) memcpy(tpi + cts[i] + 1, (ch[i] ? pB : pA) + cts[i] + 1, sizeof(int) * (cts[i + 1] - cts[i]));
    i64 g, e; bool ok; eval_orig(tpi, g, e, oc, ok); okf = ok && oc <= B;
    if (okf) { try_best(tpi, g, e, oc); long double p = compute_pts(g, e, oc); if (p > bp) { bp = p; any = true; } }
    return ok;
  };
  i64 oc = 0; bool okf = false;
  if (rdp(invB, oc, okf) && !okf && oc > B) {
    double lo = invB, hi = invB * 2.5;
    for (int s = 0; s < 10 && !okf; ++s) { rdp(hi, oc, okf); if (!okf) { lo = hi; hi *= 3.0; } }
    if (okf) for (int s = 0; s < 6; ++s) { double md = sqrt(lo * hi); rdp(md, oc, okf); (okf ? hi : lo) = md; }
  }
  return any;
}

// Reoptimize a full route within a moving band around the incumbent.
// A common radius preserves the order of releases and deadlines on DAG
// edges. At most 2*radius+1 agents are live at any layer.
NOINL void refine_band(int pass, double tcap) {
  Arr ref = best_pi, out, lo, hi, rank;
  int radius = pass < 2 ? 13 : 22;
  bool rev = pass & 1;
  for (int k = 1; k <= N; ++k) {
    int u = ref[k]; rank[u] = rev ? N + 1 - k : k;
    lo[u] = L[u]; hi[u] = R[u];
    L[u] = max(L[u], k - radius); R[u] = min(R[u], k + radius);
  }
  i64 g, e, c; double al = g_alpha(best_G);
  double mu = rev && best_cost > fB(0.99) ? min(cur_mu(), 5 * invB) : invB;
  bool ok = frontier_beam(al, 2e-6, mu, pass < 2 ? 480 : 300, false, out.data(), g, e, c, tcap,
                          nullptr, 0.0, 0, rev, nullptr, rank.data(), top_edge_gain * (pass < 2 ? 0.12 : 0.23));
  for (int u = 0; u < N; ++u) { L[u] = lo[u]; R[u] = hi[u]; }
  if (ok) partition_crossover(out.data(), ref.data(), al);
}

NOINL void phase_ils(vector<CS>& inits, double alpha, bool em, Rng& rng) {
  if (em) rebuild_candidates(has_best ? g_alpha(best_G) : alpha);
  int bt = (!inits.empty() && inits[0].feas) ? inits[0].tag : 0;
  vector<Arr> stv;
  if (has_best) stv.push_back(best_pi);
  for (const auto& cs : inits) {
    if (!cs.feas && has_best) continue;
    bool ok = true;
    for (const auto& s : stv) { int d = 0; for (int k = 1; k <= N; ++k) d += (s[k] != cs.pi[k]); if (d < max(4, N / 10)) { ok = false; break; } }
    if (ok) { stv.push_back(cs.pi); if (stv.size() >= 4) break; }
  }
  if (stv.empty()) stv.push_back(inits[0].pi);
  vector<pair<long double, Arr>> el;
  auto reg = [&](const State& st) {
    if (st.cost > B) return;
    double a = g_alpha(st.G); for (const auto& e : el) partition_crossover(st.pi, e.second.data(), a);
    long double pts = compute_pts(st.G, st.E, st.cost);
    int md = max(6, N / 15), cl = -1, bd = N + 1, wr = -1;
    for (int i = 0; i < vsz(el); ++i) {
      int d = 0; for (int k = 1; k <= N; ++k) d += (el[i].second[k] != st.pi[k]);
      if (d < bd) { bd = d; cl = i; }
      if (wr < 0 || el[i].first < el[wr].first) wr = i;
    }
    auto mk = [&]() { Arr x; copy_pi(x.data(), st.pi); return make_pair(pts, x); };
    if (bd < md) { if (cl >= 0 && pts > el[cl].first + 1e-12L) el[cl] = mk(); }
    else if (vsz(el) < 6) el.push_back(mk());
    else if (wr >= 0 && pts > el[wr].first + 1e-12L) el[wr] = mk();
  };
  double tcap = cap_add(TL * 0.54, 0.24);
  for (int i = 0; i < vsz(stv) && elapsed_sec() < tcap; ++i) {
    double s = cap_add(tcap, i ? 0.045 : 0.12); State st; st.init(stv[i].data());
    if (st.cost <= B) { run_vnd(st, false, elapsed_sec() + (s - elapsed_sec()) * 0.55, false); run_lns(st, false, s, rng, false); reg(st); }
  }
  if (has_best && em) rebuild_candidates(g_alpha(best_G));
  bool apw = ((bt >= 20 && bt < 60) || (bt >= 120 && bt < 180)) && no_constraints && !cost_matters && sym_ratio <= 0.70;
  bool rzb = (dag_pair_lb >= fB(0.997)) || (pinned_cnt > N / 2);
  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
    bool h = (sym_ratio > 0.65);
    // One slow anneal beats restarts and the ILS loop on structured gains.
    // It ends warm: a colder finish only freezes it, and VND polishes after.
    double u = h ? min(1.57, (TL - elapsed_sec()) * 0.75) : min(2.38, (TL - elapsed_sec()) * 0.81);
    if (u > 0.04) {
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + u, rng, h ? 0.65 : 0.55, h ? 0.15 : 1.5);
      if (st.cost > B && st.cost <= fB(1.04)) { ratio_repair(st.pi); st.rebuild_all(); }
      if (st.cost <= B && elapsed_sec() < TL - 0.05) { run_vnd(st, false, cap_add(TL - 0.04, 0.08), false); reg(st); }
      if (em) rebuild_candidates(g_alpha(best_G));
    }
  }
  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45);
  tcap = TL - 0.01;
  State cur; cur.init(has_best ? best_pi.data() : inits[0].pi.data());
  i64 lg = best_G; long double lp = best_pts; int sg = 0, rd = 0;
  double tt[] = {0.25, 0.25, 0.25}; int tp[] = {0, 0, 0};
  while (elapsed_sec() < tcap) {
    ++rd;
    if (em && has_best && N >= 40 && elapsed_sec() + 0.14 < tcap) {
      if (!no_constraints && max_active > 25 && rd % 4 == 2 && rd < 16)
        refine_band(rd / 4, cap_add(tcap, 0.26));
      if (avg_win >= 50 && rd % 5 == 1 && rd < 18 && (no_constraints || rd > 1)) {
        cur.init(best_pi.data());
        Rewire{cur, g_alpha(best_G), cap_add(tcap, 0.065)}.run();
      }
    }
    double lf = tcap - elapsed_sec(); if (lf < 0.012) break;
    double s = min(0.24, lf), se = elapsed_sec() + s;
    if (sg >= 2 && rd % 3 == 2 && el.size() >= 2) {
      VI g; for (int i = 0; i < vsz(el); ++i) if (!has_best || el[i].first >= best_pts * 0.985L) g.push_back(i);
      if (g.size() >= 2) cur.init(el[g[rng.ri(vsz(g))]].second.data());
      else if (has_best) cur.init(best_pi.data());
    } else if (has_best) cur.init(best_pi.data());
    int k = (rd - 1) % 3, ps = tp[k] + (sg >= 3 ? min(10, sg) : 0);
    if (ps > 0 && rd > 1) perturb(cur, rng, min(ps, max(4, min(20, N / 8))));
    double es = (sg >= 3 && rd % 3 == 0) ? max(sr, 0.42) : sr; long double p0 = best_pts;
    if (es > 0.04) run_sa(cur, elapsed_sec() + s * es, rng, tt[k], 0.25);
    bool si = has_best && best_pts > p0 + 1e-12L; p0 = best_pts;
    if (cur.cost > B && cur.cost <= fB(1.04)) { ratio_repair(cur.pi); cur.rebuild_all(); }
    if (cur.cost <= B && elapsed_sec() < se) { run_vnd(cur, false, elapsed_sec() + (se - elapsed_sec()) * 0.50, sg >= 2 || rd == 1); run_lns(cur, false, se, rng, true); reg(cur); }
    else if (has_best && elapsed_sec() < se) { cur.init(best_pi.data()); run_lns(cur, false, se, rng, true); reg(cur); }
    bool vi = has_best && best_pts > p0 + 1e-12L;
    if (si || (es >= 0.12 && vi && ps > 0)) sr = min(0.65, sr * 1.25 + 0.06);
    else if (es > 0.04) sr = max(sf, sr * 0.78);
    if (vi && !si && !ps) sr = max(sf, sr * 0.88);
    if (has_best && best_pts > lp + 1e-12L) {
      lp = best_pts; sg = 0;
      if (em && llabs(best_G - lg) > max(2000LL, (Q_s + lg) / 50)) { lg = best_G; rebuild_candidates(g_alpha(best_G)); }
    } else {
      ++sg;
      if (has_best && elapsed_sec() < tcap) {
        cur.init(best_pi.data()); run_vnd(cur, false, cap_add(tcap, 0.05), sg % 2 == 0); run_lns(cur, false, cap_add(tcap, 0.06), rng, true);
        if (best_pts > lp + 1e-12L) { lp = best_pts; sg = 0; }
      }
      if (sg >= 8) sg = 0;
    }
  }
  static int tpi[MAXN + 2];
  if (no_constraints && has_best) { copy_pi(tpi, best_pi.data()); best_cyclic_rot(tpi); try_best_chk(tpi); }
  if (has_best) { i64 g, e, c; bool ok; if (!eval_orig(best_pi.data(), g, e, c, ok)) { has_best = false; for (const auto& cs : inits) if (try_best_chk(cs.pi.data())) break; } }
}



// ==================== Section 4C: Joint Movable + Ordered Remainder DP ====================
struct JSeg {
  int l, r, len, first, last, sl, sr;
  i64 sO, sP;
};

static double dp4c_val[25 * 256 * 9];
static uint8_t dp4c_pr[25 * 256 * 9];

NOINL bool joint_seg_dp(State& st, int a, int b, const VP& ord_raw, const VP& mov_raw,
                        double alpha, double mu, double tcap, bool& ob, bool& id,
                        double* out_lin_opt = nullptr, int* out_pi = nullptr) {
  ob = id = false;
  int m = vsz(ord_raw), k = vsz(mov_raw);
  if (k < 1 || k > 8 || m < 0 || m > 24 || a < 1 || b > N || a > b) return false;
  if (elapsed_sec() >= tcap) return false;

  JSeg Oseg[24], Mseg[8];
  static Bits o_nd[24], o_anc[24], m_nd[8], m_anc[8];
  int prefL[25]; i64 prefO[25];
  prefL[0] = 0; prefO[0] = 0;
  int tot_len = 0;
  for (int i = 0; i < m; ++i) {
    int x = ord_raw[i].first, y = ord_raw[i].second, ln = y - x + 1;
    tot_len += ln;
    Oseg[i] = {x, y, ln, st.pi[x], st.pi[y], a, b - ln + 1, st.pO[y] - st.pO[x - 1], st.pP[y] - st.pP[x - 1]};
    o_nd[i].reset(); o_anc[i].reset();
    for (int t = 0; t < ln; ++t) {
      int u = st.pi[x + t];
      Oseg[i].sl = max(Oseg[i].sl, L[u] - t);
      Oseg[i].sr = min(Oseg[i].sr, R[u] - t);
      o_nd[i].set(u); o_anc[i].orw(anc[u], NW);
    }
    if (Oseg[i].sl > Oseg[i].sr) return false;
    prefL[i + 1] = prefL[i] + ln;
    prefO[i + 1] = prefO[i] + Oseg[i].sO;
  }
  for (int r = 0; r < k; ++r) {
    int x = mov_raw[r].first, y = mov_raw[r].second, ln = y - x + 1;
    tot_len += ln;
    Mseg[r] = {x, y, ln, st.pi[x], st.pi[y], a, b - ln + 1, st.pO[y] - st.pO[x - 1], st.pP[y] - st.pP[x - 1]};
    m_nd[r].reset(); m_anc[r].reset();
    for (int t = 0; t < ln; ++t) {
      int u = st.pi[x + t];
      Mseg[r].sl = max(Mseg[r].sl, L[u] - t);
      Mseg[r].sr = min(Mseg[r].sr, R[u] - t);
      m_nd[r].set(u); m_anc[r].orw(anc[u], NW);
    }
    if (Mseg[r].sl > Mseg[r].sr) return false;
  }
  if (tot_len != b - a + 1) return false;

  // Predecessor constraints (exact via transitive closure anc[])
  int ord_need_mov[24] = {};
  int mov_need_mov[8] = {}, mov_need_ord[8] = {};
  for (int i = 0; i < m; ++i) {
    for (int r = 0; r < k; ++r) if (m_nd[r].hit(o_anc[i], NW)) ord_need_mov[i] |= (1 << r);
  }
  for (int r = 0; r < k; ++r) {
    for (int q = 0; q < k; ++q) if (q != r && m_nd[q].hit(m_anc[r], NW)) mov_need_mov[r] |= (1 << q);
    for (int i = 0; i < m; ++i) if (o_nd[i].hit(m_anc[r], NW)) mov_need_ord[r] = i + 1;
  }

  // Exact O(1) ordered-segment deadline slack: a + mL[mask] <= ord_slack[j]
  int ord_slack[25];
  ord_slack[m] = 1000000000;
  for (int i = m - 1; i >= 0; --i) ord_slack[i] = min(ord_slack[i + 1], Oseg[i].sr - prefL[i]);

  int S = 1 << k, K1 = k + 1;
  int mL[256]; i64 mO[256];
  mL[0] = 0; mO[0] = 0;
  for (int mask = 1; mask < S; ++mask) {
    int lb = mask & -mask, r = __builtin_ctz(lb);
    mL[mask] = mL[mask ^ lb] + Mseg[r].len;
    mO[mask] = mO[mask ^ lb] + Mseg[r].sO;
  }

  int la = st.pi[a - 1], ra = st.pi[b + 1];
  double e_oo[24], e_mo[8][24], e_om[25][8], e_mm[8][8], e_end_m[8];
  for (int j = 0; j < m; ++j) {
    int lv = j == 0 ? la : Oseg[j - 1].last;
    e_oo[j] = e_val(lv, Oseg[j].first, alpha);
    for (int r = 0; r < k; ++r) e_mo[r][j] = e_val(Mseg[r].last, Oseg[j].first, alpha);
  }
  for (int j = 0; j <= m; ++j) {
    int lv = j == 0 ? la : Oseg[j - 1].last;
    for (int r = 0; r < k; ++r) e_om[j][r] = e_val(lv, Mseg[r].first, alpha);
  }
  for (int r1 = 0; r1 < k; ++r1) {
    e_end_m[r1] = e_val(Mseg[r1].last, ra, alpha);
    for (int r2 = 0; r2 < k; ++r2) e_mm[r1][r2] = (r1 == r2) ? -1e18 : e_val(Mseg[r1].last, Mseg[r2].first, alpha);
  }
  double e_end_o = e_val(m == 0 ? la : Oseg[m - 1].last, ra, alpha);

  const double NF = -1e30;
  int total_states = (m + 1) * S * K1;
  fill(dp4c_val, dp4c_val + total_states, NF);
  dp4c_val[0] = 0.0;

  for (int j = 0; j <= m; ++j) {
    if ((j & 3) == 0 && elapsed_sec() >= tcap) return false;
    int jbase = j * S * K1;
    int jnext_base = (j + 1) * S * K1;
    int o_sl = j < m ? Oseg[j].sl : 0;
    int o_sr = j < m ? Oseg[j].sr : 0;
    int o_nm = j < m ? ord_need_mov[j] : 0;
    i64 o_sP = j < m ? Oseg[j].sP : 0;

    for (int mask = 0; mask < S; ++mask) {
      if (j == m && mask == S - 1) continue;
      if (a + mL[mask] > ord_slack[j]) continue;
      int p = a + prefL[j] + mL[mask];
      int rm = (S - 1) ^ mask;
      bool dead = false;
      for (int x = rm; x; x &= x - 1) {
        if (p > Mseg[__builtin_ctz(x)].sr) { dead = true; break; }
      }
      if (dead) continue;

      const double* row = &dp4c_val[jbase + mask * K1];
      int act[9], ac = 0;
      if (row[0] > NF * 0.5) act[ac++] = 0;
      for (int x = mask; x; x &= x - 1) {
        int t = __builtin_ctz(x) + 1;
        if (row[t] > NF * 0.5) act[ac++] = t;
      }
      if (!ac) continue;

      double H = (double)(prefO[j] + mO[mask]);

      // Transition 1: place next ordered segment O_j
      if (j < m && p >= o_sl && p <= o_sr && (mask & o_nm) == o_nm) {
        double bv = NF; int bt = -1;
        for (int idx = 0; idx < ac; ++idx) {
          int t = act[idx];
          double v = row[t] + (t == 0 ? e_oo[j] : e_mo[t - 1][j]);
          if (v > bv) { bv = v; bt = t; }
        }
        if (bt >= 0) {
          double nv = bv - mu * H * (double)o_sP;
          int ni = jnext_base + mask * K1;
          if (nv > dp4c_val[ni]) { dp4c_val[ni] = nv; dp4c_pr[ni] = (uint8_t)bt; }
        }
      }

      // Transition 2: place any unplaced movable segment V_r
      for (int x = rm; x; x &= x - 1) {
        int r = __builtin_ctz(x);
        if (p < Mseg[r].sl || p > Mseg[r].sr || j < mov_need_ord[r] || (mask & mov_need_mov[r]) != mov_need_mov[r]) continue;
        double bv = NF; int bt = -1;
        for (int idx = 0; idx < ac; ++idx) {
          int t = act[idx];
          double v = row[t] + (t == 0 ? e_om[j][r] : e_mm[t - 1][r]);
          if (v > bv) { bv = v; bt = t; }
        }
        if (bt >= 0) {
          double nv = bv - mu * H * (double)Mseg[r].sP;
          int ni = jbase + (mask | (1 << r)) * K1 + (r + 1);
          if (nv > dp4c_val[ni]) { dp4c_val[ni] = nv; dp4c_pr[ni] = (uint8_t)bt; }
        }
      }
    }
  }

  int fbase = (m * S + (S - 1)) * K1;
  double best_v = NF; int best_t = -1;
  for (int t = 0; t <= k; ++t) {
    if (dp4c_val[fbase + t] <= NF * 0.5) continue;
    if (t == 0 && m == 0) continue;
    double v = dp4c_val[fbase + t] + (t == 0 ? e_end_o : e_end_m[t - 1]);
    if (v > best_v) { best_v = v; best_t = t; }
  }
  if (best_t < 0) return false;
  if (out_lin_opt) *out_lin_opt = best_v;

  // Backtrack sequence of segments
  pair<int, int> seq[32]; // (is_mov, idx)
  int nseq = m + k, cj = m, cm = S - 1, ct = best_t;
  for (int s = nseq - 1; s >= 0; --s) {
    uint8_t pt = dp4c_pr[(cj * S + cm) * K1 + ct];
    if (ct == 0) {
      seq[s] = {0, cj - 1};
      --cj;
    } else {
      seq[s] = {1, ct - 1};
      cm ^= (1 << (ct - 1));
    }
    ct = (int)pt;
  }

  static int cpi[MAXN + 2];
  copy_pi(cpi, st.pi);
  int pos_out = a;
  for (int s = 0; s < nseq; ++s) {
    const JSeg& sg = seq[s].first ? Mseg[seq[s].second] : Oseg[seq[s].second];
    for (int q = sg.l; q <= sg.r; ++q) cpi[pos_out++] = st.pi[q];
  }
  if (out_pi) copy_pi(out_pi, cpi);

  bool same = true;
  for (int q = a; q <= b; ++q) if (cpi[q] != st.pi[q]) { same = false; break; }
  if (same) { id = true; return false; }

  i64 g, e, c; bool ok;
  eval_orig(cpi, g, e, c, ok);
  if (!ok) return false;
  if (c > B) { ob = true; return false; }
  if (st.cost <= B && !better_val(g, e, c, st.G, st.E, st.cost)) return false;
  memcpy(st.pi + a, cpi + a, sizeof(int) * (b - a + 1));
  st.commit(g - st.G, e - st.E, c - st.cost, a, b);
  try_st(st);
  return true;
}

NOINL bool joint_seg_dp_smart(State& st, int a, int b, const VP& ord_raw, const VP& mov_raw,
                              double alpha, double tcap) {
  bool ob = false, id = false;
  if (joint_seg_dp(st, a, b, ord_raw, mov_raw, alpha, invB, tcap, ob, id)) return true;
  if (ob && elapsed_sec() < tcap) {
    double mu2 = max(cur_mu() * 1.5, invB * 3.5);
    if (joint_seg_dp(st, a, b, ord_raw, mov_raw, alpha, mu2, tcap, ob, id)) return true;
  }
  return false;
}

// Build ordered segments (m <= max_m) and movable segments from chosen movable ranges + optional extra cuts
NOINL bool build_partition(int a, int b, VP mov, const VI& extra_cuts, int max_m, VP& ord_out, VP& mov_out) {
  sort(mov.begin(), mov.end());
  // Filter non-overlapping within [a, b]
  mov_out.clear();
  for (auto [x, y] : mov) {
    if (x < a || y > b || x > y) continue;
    if (!mov_out.empty() && x <= mov_out.back().second) continue;
    mov_out.emplace_back(x, y);
  }
  if (mov_out.empty()) return false;
  // Build raw gaps between movable segments
  VP gaps;
  int cur = a;
  for (auto [x, y] : mov_out) {
    if (cur < x) gaps.emplace_back(cur, x - 1);
    cur = y + 1;
  }
  if (cur <= b) gaps.emplace_back(cur, b);
  if (vsz(gaps) > max_m) return false;
  int room = max_m - vsz(gaps);

  // Valid extra cuts strictly inside gaps (cut at p splits [gl, gr] into [gl, p] and [p+1, gr])
  VI cuts;
  for (int p : extra_cuts) {
    if (p < a || p >= b) continue;
    bool in_gap = false;
    for (auto [gl, gr] : gaps) if (p >= gl && p < gr) { in_gap = true; break; }
    if (in_gap && find(cuts.begin(), cuts.end(), p) == cuts.end()) {
      cuts.push_back(p);
      if (vsz(cuts) >= room) break;
    }
  }
  sort(cuts.begin(), cuts.end());
  ord_out.clear();
  for (auto [gl, gr] : gaps) {
    int c = gl;
    for (int p : cuts) if (p >= c && p < gr) { ord_out.emplace_back(c, p); c = p + 1; }
    ord_out.emplace_back(c, gr);
  }
  return vsz(ord_out) <= max_m;
}

// Guided (candidate + risk) 4C proposal
NOINL bool try_4c_guided(State& st, int K, double alpha, double tcap, Rng& rng) {
  if (N < 12 || elapsed_sec() >= tcap) return false;
  // Rank edges by risk + poor e_val, preferring edges with alternative candidates
  VPD bad_e; bad_e.reserve(N - 1);
  for (int p = 1; p < N; ++p) {
    int u = st.pi[p], v = st.pi[p + 1];
    if (is_pinned[u] && is_pinned[v]) continue;
    double sc = e_val(u, v, alpha) - 1.5e-6 * R_mat[u][v];
    // Prefer edges where u has a better cand_out or v has a better cand_in
    double alt = 0.0;
    if (cand_out_cnt[u] > 0 && cand_out[u][0] != v) alt += max(0.0, e_val(u, cand_out[u][0], alpha) - e_val(u, v, alpha));
    if (cand_in_cnt[v] > 0 && cand_in[v][0] != u) alt += max(0.0, e_val(cand_in[v][0], v, alpha) - e_val(u, v, alpha));
    bad_e.emplace_back(sc - 0.8 * alt + rng.r01() * max(1e-4, top_edge_gain * 0.35), p);
  }
  if (bad_e.empty()) return false;
  int top_n = min(vsz(bad_e), 24);
  topk(bad_e, top_n, true);
  int seed_p = bad_e[rng.ri(min(top_n, 10))].second;

  int span = no_constraints ? min(N, 120) : min(N, max(28, min(140, avg_win)));
  int half = span / 2;
  int a = max(1, seed_p - half), b = min(N, a + span - 1);
  a = max(1, b - span + 1);

  VP mov;
  VI extra_cuts;
  static bool used[MAXN + 2];
  memset(used + a, 0, sizeof(bool) * (b - a + 1));

  auto add_mov = [&](int center) -> bool {
    if (vsz(mov) >= K) return false;
    int len = rng.rr(1, 4);
    int x = max(a, center - rng.ri(len));
    int y = min(b, x + len - 1);
    x = max(a, y - len + 1);
    for (int q = x; q <= y; ++q) if (used[q] || is_pinned[st.pi[q]]) return false;
    for (int q = x; q <= y; ++q) used[q] = true;
    mov.emplace_back(x, y);
    return true;
  };

  // Start by picking movable segment near seed_p, then chase candidate targets
  add_mov(rng.ri(2) ? seed_p : min(b, seed_p + 1));
  VI frontier = {seed_p, min(b, seed_p + 1)};
  for (int fi = 0; fi < vsz(frontier) && vsz(mov) < K; ++fi) {
    int p = frontier[fi];
    if (p < a || p > b) continue;
    int u = st.pi[p];
    // Explore top candidate out and in targets inside [a, b]
    for (int j = 0; j < min(6, cand_out_cnt[u]) && vsz(mov) < K; ++j) {
      int q = st.pos[cand_out[u][j]];
      if (q < a || q > b) continue;
      if (q > a) extra_cuts.push_back(q - 1);
      if (rng.ri(100) < 45 && add_mov(q)) frontier.push_back(q);
    }
    for (int j = 0; j < min(6, cand_in_cnt[u]) && vsz(mov) < K; ++j) {
      int q = st.pos[cand_in[u][j]];
      if (q < a || q > b) continue;
      if (q < b) extra_cuts.push_back(q);
      if (rng.ri(100) < 45 && add_mov(q)) frontier.push_back(q);
    }
  }
  // Fill remaining movable slots from other bad edges inside [a, b]
  for (int i = 0; i < top_n && vsz(mov) < K; ++i) {
    int p = bad_e[i].second;
    if (p >= a && p <= b) {
      if (add_mov(rng.ri(2) ? p : min(b, p + 1))) {
        int u = st.pi[p], v = st.pi[min(b, p + 1)];
        for (int j = 0; j < min(3, cand_out_cnt[u]); ++j) { int q = st.pos[cand_out[u][j]]; if (q > a && q <= b) extra_cuts.push_back(q - 1); }
        for (int j = 0; j < min(3, cand_in_cnt[v]); ++j) { int q = st.pos[cand_in[v][j]]; if (q >= a && q < b) extra_cuts.push_back(q); }
      }
    }
  }
  for (int tr = 0; tr < 24 && vsz(mov) < K; ++tr) add_mov(rng.rr(a, b));

  // Add candidate cuts for heads/tails of all movable segments
  for (auto [x, y] : mov) {
    int uh = st.pi[x], ut = st.pi[y];
    for (int j = 0; j < min(4, cand_in_cnt[uh]); ++j) { int q = st.pos[cand_in[uh][j]]; if (q >= a && q < b) extra_cuts.push_back(q); }
    for (int j = 0; j < min(4, cand_out_cnt[ut]); ++j) { int q = st.pos[cand_out[ut][j]]; if (q > a && q <= b) extra_cuts.push_back(q - 1); }
  }
  // Tighten [a, b] slightly if outermost boundaries are huge unused spans? Keep [a, b] as chosen.
  VP ord, mv;
  if (!build_partition(a, b, mov, extra_cuts, 24, ord, mv)) return false;
  return joint_seg_dp_smart(st, a, b, ord, mv, alpha, tcap);
}

// Random-cut 4C proposal (control)
NOINL bool try_4c_random(State& st, int K, double alpha, double tcap, Rng& rng) {
  if (N < 12 || elapsed_sec() >= tcap) return false;
  int span = rng.rr(min(N, 20), min(N, 120));
  int a = rng.rr(1, N - span + 1), b = a + span - 1;
  VP mov;
  static bool used[MAXN + 2];
  memset(used + a, 0, sizeof(bool) * (b - a + 1));
  for (int tr = 0; tr < 40 && vsz(mov) < K; ++tr) {
    int len = rng.rr(1, 4);
    int x = rng.rr(a, max(a, b - len + 1)), y = min(b, x + len - 1);
    bool ok = true;
    for (int q = x; q <= y; ++q) if (used[q] || is_pinned[st.pi[q]]) { ok = false; break; }
    if (!ok) continue;
    for (int q = x; q <= y; ++q) used[q] = true;
    mov.emplace_back(x, y);
  }
  VI extra_cuts;
  for (int t = 0; t < 24; ++t) extra_cuts.push_back(rng.rr(a, b - 1));
  VP ord, mv;
  if (!build_partition(a, b, mov, extra_cuts, 24, ord, mv)) return false;
  return joint_seg_dp_smart(st, a, b, ord, mv, alpha, tcap);
}

// Exhaustive brute-force verifier on small random instances with DAG + windows + outer prefix/suffix
NOINL int run_4c_unit_tests() {
  Rng rng(0x123456789ABCDEFULL);
  int passed = 0;
  for (int tc = 0; tc < 200; ++tc) {
    N = rng.rr(8, 12);
    NW = (N + 63) >> 6;
    L0 = rng.rr(10, 500);
    Q_s = 0; C0 = 0; totO = 0; totP = 0;
    for (int i = 0; i < N; ++i) {
      Q_i[i] = rng.rr(0, 100000);
      O[i] = rng.rr(1, 200);
      P[i] = rng.rr(1, 50);
      Pout[i] = rng.rr(1, 50);
      Q_s += Q_i[i]; C0 += P[i] * L0 + Pout[i] * O[i]; totO += O[i]; totP += P[i];
    }
    U_s = Q_s + 100000LL * (N - 1);
    for (int i = 0; i <= N; ++i) for (int j = 0; j <= N; ++j) {
      S_mat[i][j] = (i == j || i == N || j == N) ? 0 : rng.rr(0, 100000);
      R_mat[i][j] = (i == j || i == N || j == N) ? 0 : (int16_t)rng.rr(0, 1000);
    }
    // Base feasible permutation 0..N-1 (shuffled)
    int base_pi[MAXN + 2]; base_pi[0] = base_pi[N + 1] = N;
    for (int i = 1; i <= N; ++i) base_pi[i] = i - 1;
    for (int i = N; i >= 2; --i) swap(base_pi[i], base_pi[rng.rr(1, i)]);
    int pos0[MAXN]; for (int i = 1; i <= N; ++i) pos0[base_pi[i]] = i;

    orig_edges.clear();
    for (int u = 0; u < N; ++u) { tout[u].clear(); tin[u].clear(); }
    int m_e = rng.rr(0, N);
    for (int e = 0; e < m_e; ++e) {
      int u = rng.ri(N), v = rng.ri(N);
      if (u == v) continue;
      if (pos0[u] > pos0[v]) swap(u, v);
      orig_edges.emplace_back(u, v);
      tout[u].push_back(v); tin[v].push_back(u);
    }
    M = vsz(orig_edges);
    for (int i = 0; i < N; ++i) {
      int p = pos0[i];
      origL[i] = L[i] = max(1, p - rng.rr(0, N / 2));
      origR[i] = R[i] = min(N, p + rng.rr(0, N / 2));
    }
    i64 bg0, be0, bc0; eval_raw(base_pi, bg0, be0, bc0);
    B = bc0 + rng.rr(0, (int)max(100LL, bc0 / 4));
    invB = 1.0 / B;
    VVI adj(N); for (int u = 0; u < N; ++u) adj[u] = tout[u];
    bool ok_tc = true; build_tc(adj, ok_tc); rebuild_tred();

    State st; st.init(base_pi);
    has_best = false; best_pts = -1.0L; try_st(st);
    double alpha = g_alpha(st.G), mu = invB * (0.5 + rng.r01() * 3.0);

    // Choose non-trivial [a, b] and partition into m ordered + k movable segments
    int a = rng.rr(1, max(1, N / 3)), b = rng.rr(min(N, a + 3), N);
    // Split [a, b] into random segments of length 1..2
    VP all_segs;
    for (int p = a; p <= b; ) {
      int ln = (p < b && rng.ri(3) == 0) ? 2 : 1;
      all_segs.emplace_back(p, min(b, p + ln - 1));
      p += ln;
    }
    int ns = vsz(all_segs);
    if (ns < 2 || ns > 8) continue;
    VP ord, mov;
    for (int i = 0; i < ns; ++i) {
      if (rng.ri(2) && vsz(mov) < 5) mov.push_back(all_segs[i]);
      else ord.push_back(all_segs[i]);
    }
    if (mov.empty()) { mov.push_back(ord.back()); ord.pop_back(); }

    // Brute force all legal interleavings of ord (in order) and mov (any order)
    int mo = vsz(ord), mk = vsz(mov);
    // Compute baseline constant linear value on base_pi for comparison
    double bf_best = -1e30;
    int bf_pi[MAXN + 2];
    auto eval_full_lin = [&](const int* pi) -> double {
      i64 g, e, c; eval_raw(pi, g, e, c);
      return alpha * g - 2.0e-6 * e - mu * c;
    };
    double base_full_lin = eval_full_lin(base_pi);

    // Compute constant offset between full_lin and DP's variable objective
    // DP maximizes: sum of inter-segment edges (including la->first, last->ra) - mu * sum_{seg} H_rel * sP[seg]
    auto dp_obj_of = [&](const VP& seq_segs) -> double {
      double val = 0.0; i64 H = 0;
      int prev_v = base_pi[a - 1];
      for (auto [x, y] : seq_segs) {
        val += e_val(prev_v, base_pi[x], alpha) - mu * (double)H * (double)(st.pP[y] - st.pP[x - 1]);
        H += st.pO[y] - st.pO[x - 1];
        prev_v = base_pi[y];
      }
      val += e_val(prev_v, base_pi[b + 1], alpha);
      return val;
    };

    // Recursively enumerate all valid interleavings of ord[0..mo-1] and mov[0..mk-1]
    VP cur_seq;
    auto dfs = [&](auto& self, int oi, int used_mask) -> void {
      if (oi == mo && used_mask == (1 << mk) - 1) {
        int tpi[MAXN + 2]; copy_pi(tpi, base_pi);
        int pp = a;
        for (auto [x, y] : cur_seq) for (int q = x; q <= y; ++q) tpi[pp++] = base_pi[q];
        i64 g, e, c; bool ok_ip = false;
        eval_orig(tpi, g, e, c, ok_ip);
        if (!ok_ip) return;
        double lv = dp_obj_of(cur_seq);
        if (lv > bf_best) { bf_best = lv; copy_pi(bf_pi, tpi); }
        return;
      }
      if (oi < mo) {
        cur_seq.push_back(ord[oi]);
        self(self, oi + 1, used_mask);
        cur_seq.pop_back();
      }
      for (int r = 0; r < mk; ++r) if (!(used_mask & (1 << r))) {
        cur_seq.push_back(mov[r]);
        self(self, oi, used_mask | (1 << r));
        cur_seq.pop_back();
      }
    };
    dfs(dfs, 0, 0);

    // Run our DP on a fresh copy of State
    State st_dp; st_dp.init(base_pi);
    bool ob = false, id = false;
    double dp_opt = -1e30;
    int dp_pi[MAXN + 2];
    joint_seg_dp(st_dp, a, b, ord, mov, alpha, mu, 1e9, ob, id, &dp_opt, dp_pi);

    if (bf_best < -1e29) {
      fprintf(stderr, "FAIL tc=%d: brute force found no feasible solution!\n", tc);
      return 1;
    }
    if (fabs(dp_opt - bf_best) > 1e-7) {
      fprintf(stderr, "FAIL tc=%d (N=%d a=%d b=%d m=%d k=%d): dp_opt=%.10f != bf_best=%.10f (diff=%.3e)\n",
              tc, N, a, b, mo, mk, dp_opt, bf_best, dp_opt - bf_best);
      return 1;
    }
    // Also verify reconstructed dp_pi is legal (windows + DAG) and exact linear full value matches bf_pi!
    i64 g1, e1, c1, g2, e2, c2; bool ok1 = false, ok2 = false;
    eval_orig(dp_pi, g1, e1, c1, ok1);
    eval_orig(bf_pi, g2, e2, c2, ok2);
    if (!ok1) {
      fprintf(stderr, "FAIL tc=%d: dp_pi violates DAG or windows!\n", tc);
      return 1;
    }
    double fl1 = eval_full_lin(dp_pi), fl2 = eval_full_lin(bf_pi);
    if (fabs(fl1 - fl2) > 1e-6 * max(1.0, fabs(fl2))) {
      fprintf(stderr, "FAIL tc=%d: full linearized obj mismatch dp=%.10f bf=%.10f (base=%.10f)\n",
              tc, fl1, fl2, base_full_lin);
      return 1;
    }
    ++passed;
  }
  printf("UNIT TEST PASSED: %d/%d random small instances matched brute-force EXACTLY (windows, DAG, linearized opt, true cost)!\n", passed, passed);
  return 0;
}

} // namespace sol

int main(int argc, char** argv) {
  using namespace sol;
  G_START = Clock::now();
  if (argc >= 2 && strcmp(argv[1], "--unit-test") == 0) {
    return run_4c_unit_tests();
  }
  if (argc < 3) {
    fprintf(stderr, "Usage: %s --unit-test | %s <inst.in> <snap.out> [budget_sec=1.0] [seed=41]\n", argv[0], argv[0]);
    return 1;
  }
  const char* inst_path = argv[1];
  const char* snap_path = argv[2];
  double budget = argc >= 4 ? atof(argv[3]) : 1.0;
  u64 seed = argc >= 5 ? strtoull(argv[4], 0, 10) : 41ULL;

  if (!freopen(inst_path, "r", stdin)) { perror("freopen"); return 1; }
  static FastIn in;
  N = (int)in.i64n(); L0 = in.i64n(); B = in.i64n(); NW = (N + 63) >> 6; invB = 1.0 / B;
  for (int i = 0; i < N; ++i) {
    Q_i[i] = in.milli(); O[i] = in.i64n(); P[i] = in.i64n(); Pout[i] = in.i64n();
    Q_s += Q_i[i]; C0 += P[i] * L0 + Pout[i] * O[i]; totO += O[i]; totP += P[i];
  }
  U_s = Q_s + 100000LL * (N - 1);
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) S_mat[i][j] = in.milli();
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) R_mat[i][j] = (int16_t)in.milli();
  M = (int)in.i64n(); orig_edges.resize(M);
  for (int i = 0; i < M; ++i) { int u = (int)in.i64n() - 1, v = (int)in.i64n() - 1; orig_edges[i] = {u, v}; tout[u].push_back(v); tin[v].push_back(u); }
  for (int i = 0; i < N; ++i) { origL[i] = L[i] = (int)in.i64n(); origR[i] = R[i] = (int)in.i64n(); }

  Rng rng0(seed * 0x9E3779B97F4A7C15ULL ^ 0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);
  for (int i = 0; i < N; ++i) { zob[i] = rng0.u64n(); zob2[i] = rng0.u64n(); }
  iota(smith_ord, smith_ord + N, 0); sort(smith_ord, smith_ord + N, smith_less);
  i64 rev_smith_cost = 0;
  {
    i64 ctx = L0, rctx = L0; smith_cost = 0;
    for (int i = 0; i < N; ++i) {
      int u = smith_ord[i], v = smith_ord[N - 1 - i]; smith_rk[u] = i;
      smith_cost += P[u] * ctx + Pout[u] * O[u]; ctx += O[u];
      rev_smith_cost += P[v] * rctx + Pout[v] * O[v]; rctx += O[v];
    }
  }
  cost_matters = ((rev_smith_cost - smith_cost) * invB > 0.002) || (rev_smith_cost > B);
  propagate(false, 0.5);
  compute_cost_lb();
  i64 sw = 0; for (int i = 0; i < N; ++i) sw += R[i] - L[i] + 1;
  avg_win = (int)(sw / N); intervals_tight = (avg_win <= max(12, N / 5));
  no_win = true; for (int i = 0; i < N && no_win; ++i) if (origL[i] > 1 || origR[i] < N) no_win = false;
  no_constraints = !has_dag && no_win;
  if (has_dag) compute_sidney(elapsed_sec() + 0.5);
  else for (int i = 0; i < N; ++i) sidney_rk[i] = smith_rk[i];
  memcpy(sid_ord, has_dag ? topo.data() : smith_ord, sizeof(int) * N);
  compute_meet_cost();
  w_spread = 1.0;

  // Load snapshot permutation
  int snap_pi[MAXN + 2]; snap_pi[0] = snap_pi[N + 1] = N;
  FILE* sf = fopen(snap_path, "r");
  if (!sf) { perror("fopen snap"); return 1; }
  for (int k = 1; k <= N; ++k) { int v; if (fscanf(sf, "%d", &v) != 1) return 2; snap_pi[k] = v - 1; }
  fclose(sf);

  i64 g0, e0, c0; bool ok0 = false;
  if (!eval_orig(snap_pi, g0, e0, c0, ok0)) { fprintf(stderr, "Snapshot infeasible!\n"); return 3; }
  long double p0 = compute_pts(g0, e0, c0);
  has_best = true; copy_pi(best_pi.data(), snap_pi); best_G = g0; best_E = e0; best_cost = c0; best_pts = p0; best_fast = fast_obj(g0, e0, c0);
  rebuild_candidates(g_alpha(g0));

  auto run_method = [&](const char* name, int mode) {
    // Reset global best and state to exact snapshot
    has_best = true; copy_pi(best_pi.data(), snap_pi); best_G = g0; best_E = e0; best_cost = c0; best_pts = p0; best_fast = fast_obj(g0, e0, c0);
    State st; st.init(snap_pi);
    Rng r(seed ^ (u64)(mode * 0x9E3779B97F4A7C15ULL + 17));
    double t0 = elapsed_sec(), tcap = t0 + budget;
    int calls = 0, imps = 0;
    double alpha = g_alpha(st.G);
    while (elapsed_sec() < tcap) {
      ++calls;
      long double bp_before = best_pts;
      bool imp = false;
      if (mode == 0) imp = run_lns(st, false, tcap, r, true);
      else if (mode == 1) imp = try_4c_random(st, 6, alpha, tcap, r);
      else if (mode == 2) imp = try_4c_guided(st, 6, alpha, tcap, r);
      else if (mode == 3) imp = try_4c_guided(st, 8, alpha, tcap, r);
      if (imp && best_pts > bp_before + 1e-12L) { ++imps; alpha = g_alpha(st.G); }
    }
    double dt = elapsed_sec() - t0;
    printf("{\"method\":\"%s\",\"p0\":%.6Lf,\"p1\":%.6Lf,\"gain\":%.6Lf,\"imps\":%d,\"calls\":%d,\"dt\":%.3f}\n",
           name, p0, best_pts, best_pts - p0, imps, calls, dt);
  };

  run_method("old_lns", 0);
  run_method("dp4c_rand6", 1);
  run_method("dp4c_guid6", 2);
  run_method("dp4c_guid8", 3);
  return 0;
}
