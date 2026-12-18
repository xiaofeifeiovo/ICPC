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

constexpr int MAXN = 500, WORDS = 8, MAXK = 64;
Clock::time_point G_START;
constexpr double TL = (double)TIME_LIMIT_SEC;
inline double elapsed_sec() { return chrono::duration<double>(Clock::now() - G_START).count(); }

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
  inline int pick_cand(int cnt) {
    int r = ri(100);
    if (r < 25) return ri(cnt < 3 ? cnt : 3);
    if (r < 60) return ri(cnt < 12 ? cnt : 12);
    if (r < 85) return ri(cnt < 30 ? cnt : 30);
    return ri(cnt);
  }
};

struct Bits {
  u64 w[WORDS];
  inline void reset() { memset(w, 0, sizeof(w)); }
  inline void set(int i) { w[i >> 6] |= 1ULL << (i & 63); }
  inline void clr(int i) { w[i >> 6] &= ~(1ULL << (i & 63)); }
  inline bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
  inline void orw(const Bits& o, int nw) { for (int i = 0; i < nw; ++i) w[i] |= o.w[i]; }
  inline bool hit(const Bits& o, int nw) const { u64 a = 0; for (int i = 0; i < nw; ++i) a |= w[i] & o.w[i]; return a != 0; }
  inline bool sub(const Bits& o, int nw) const { u64 a = 0; for (int i = 0; i < nw; ++i) a |= w[i] & ~o.w[i]; return a == 0; }
  inline int pop(int nw) const { int c = 0; for (int i = 0; i < nw; ++i) c += __builtin_popcountll(w[i]); return c; }
};

int N, M, NW;
i64 L0, B, C0, totO, totP, smith_cost = 0, Q_s = 0, U_s = 0;
double invB = 0.0;
i32 Q_i[MAXN + 1], S_mat[MAXN + 1][MAXN + 1];
int16_t R_mat[MAXN + 1][MAXN + 1];
i64 O[MAXN + 1], P[MAXN + 1], Pout[MAXN + 1];
int origL[MAXN], origR[MAXN], L[MAXN], R[MAXN];
vector<pair<int, int>> orig_edges;

Bits anc[MAXN], desc_[MAXN];
bool forbid_adj[MAXN][MAXN], is_pinned[MAXN];
vector<int> tout[MAXN], tin[MAXN], topo;
int smith_ord[MAXN], smith_rk[MAXN], sidney_rk[MAXN], dag_lvl[MAXN];
i64 sm_prefO[MAXN + 1], sm_prefP[MAXN + 1];
float meet_cost[MAXN][MAXN];
u64 zob[MAXN];

double sym_ratio = 0.0, w_spread = 0.0, top_edge_gain = 0.0, cur_alpha = 0.0;
bool has_dag = false, intervals_tight = false, no_constraints = false, no_win = false, has_pinned = false, cost_matters = false, proved_exact = false;
int avg_win = 0, max_active = 0;

int cand_out_cnt[MAXN], cand_in_cnt[MAXN];
int cand_out[MAXN][MAXK], cand_in[MAXN][MAXK];

bool has_best = false;
array<int, MAXN + 2> best_pi;
i64 best_G = -1, best_E = 0, best_cost = numeric_limits<i64>::max();
long double best_pts = -1.0L;
double best_fast = -1e30;

// Adaptive operator cooldowns for VND
int cd_two = 0, cd_cyc3 = 0, cd_dag = 0, cd_ssw = 0, cd_3opt = 0;

NOINL long double compute_pts(i64 g, i64 e, i64 c) {
  if (U_s == 0) return 100.0L * expl(-(long double)c / (long double)B) * expl(-2.0e-6L * (long double)e);
  if (Q_s + g <= 0) return 0.0L;
  return 100.0L * ((long double)(Q_s + g) / (long double)U_s)
       * expl(-(long double)c / (long double)B) * expl(-2.0e-6L * (long double)e);
}
inline double fast_obj(i64 g, i64 e, i64 c) {
  i64 qg = Q_s + g;
  return (qg > 0 ? log((double)qg) : -30.0) - invB * (double)c - 2.0e-6 * (double)e;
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
  i64 ctx = L0, c = 0, g = 0, e = 0;
  for (int k = 1; k <= N; ++k) {
    int a = pi[k]; c += P[a] * ctx + Pout[a] * O[a]; ctx += O[a];
    if (k < N) { g += S_mat[a][pi[k + 1]]; e += R_mat[a][pi[k + 1]]; }
  }
  og = g; oe = e; oc = c;
  return ok_ip && c <= B;
}
NOINL void try_best_slow(const int* pi, i64 g, i64 e, i64 c) {
  if (!better_feas(g, e, c)) return;
  i64 vg, ve, vc; bool ok;
  if (!eval_orig(pi, vg, ve, vc, ok) || !better_feas(vg, ve, vc)) return;
  has_best = true; best_pi[0] = best_pi[N + 1] = N;
  memcpy(&best_pi[1], &pi[1], sizeof(int) * N);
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

NOINL void build_tc(const vector<vector<int>>& adj, bool& ok) {
  ok = true;
  vector<int> ind(N, 0);
  for (int u = 0; u < N; ++u) for (int v : adj[u]) ++ind[v];
  topo.clear(); vector<int> q; q.reserve(N);
  for (int u = 0; u < N; ++u) if (!ind[u]) q.push_back(u);
  for (size_t qh = 0; qh < q.size(); ++qh) { int u = q[qh]; topo.push_back(u); for (int v : adj[u]) if (!--ind[v]) q.push_back(v); }
  if ((int)topo.size() != N) { ok = false; return; }
  for (int u = 0; u < N; ++u) { anc[u].reset(); desc_[u].reset(); }
  for (int u : topo) for (int v : adj[u]) { anc[v].set(u); anc[v].orw(anc[u], NW); }
  for (int i = N - 1; i >= 0; --i) { int u = topo[i]; for (int v : adj[u]) { desc_[u].set(v); desc_[u].orw(desc_[v], NW); } }
}

NOINL void rebuild_tred() {
  for (int u = 0; u < N; ++u) { tout[u].clear(); tin[u].clear(); is_pinned[u] = (L[u] == R[u]); }
  has_dag = false; has_pinned = false;
  for (int u = 0; u < N; ++u) {
    if (is_pinned[u]) has_pinned = true;
    for (int wi = 0; wi < NW; ++wi) for (u64 m = desc_[u].w[wi]; m; m &= m - 1) {
      int v = (wi << 6) | __builtin_ctzll(m);
      if (!desc_[u].hit(anc[v], NW)) { tout[u].push_back(v); tin[v].push_back(u); has_dag = true; }
    }
  }
  for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v)
    forbid_adj[u][v] = (u == v || anc[u].test(v) || L[u] + 1 > R[v] || (desc_[u].test(v) && desc_[u].hit(anc[v], NW)));
  memset(dag_lvl, 0, sizeof(int) * N);
  for (int u : topo) for (int v : tout[u]) if (dag_lvl[v] < dag_lvl[u] + 1) dag_lvl[v] = dag_lvl[u] + 1;
}

NOINL void propagate(bool do_trans_b, double tcap) {
  vector<vector<int>> adj(N);
  for (int u = 0; u < N; ++u) adj[u] = tout[u];
  for (int it = 0; it < 16 && (it == 0 || elapsed_sec() < tcap); ++it) {
    bool ok = true; build_tc(adj, ok); if (!ok) break;
    bool chg = false;
    for (int u : topo) for (int v : adj[u]) if (L[v] < L[u] + 1) { L[v] = L[u] + 1; chg = true; }
    for (int i = N - 1; i >= 0; --i) { int u = topo[i]; for (int v : adj[u]) if (R[u] > R[v] - 1) { R[u] = R[v] - 1; chg = true; } }
    static int cnt[MAXN + 2];
    for (int v = 0; v < N; ++v) {
      int mn = N + 1, mx = 0;
      for (int wi = 0; wi < NW; ++wi) for (u64 m = anc[v].w[wi]; m; m &= m - 1) { int k = L[(wi << 6) | __builtin_ctzll(m)]; ++cnt[k]; mn = min(mn, k); mx = max(mx, k); }
      if (mx >= mn) { int cur = 0; for (int k = mn; k <= mx; ++k) if (cnt[k]) { cur = max(cur, k - 1) + cnt[k]; cnt[k] = 0; } if (L[v] < cur + 1) { L[v] = cur + 1; chg = true; } }
    }
    for (int u = 0; u < N; ++u) {
      int mn = N + 1, mx = 0;
      for (int wi = 0; wi < NW; ++wi) for (u64 m = desc_[u].w[wi]; m; m &= m - 1) { int k = R[(wi << 6) | __builtin_ctzll(m)]; ++cnt[k]; mn = min(mn, k); mx = max(mx, k); }
      if (mx >= mn) { int cur = N + 1; for (int k = mx; k >= mn; --k) if (cnt[k]) { cur = min(cur, k + 1) - cnt[k]; cnt[k] = 0; } if (R[u] > cur - 1) { R[u] = cur - 1; chg = true; } }
    }
    static int p2[MAXN + 2][MAXN + 2];
    for (int a = 1; a <= N; ++a) memset(p2[a] + 1, 0, sizeof(int) * N);
    for (int i = 0; i < N; ++i) ++p2[L[i]][R[i]];
    for (int a = N; a >= 1; --a) for (int b = 1; b <= N; ++b) {
      int v = p2[a][b]; if (a < N) v += p2[a + 1][b]; if (b > 1) v += p2[a][b - 1]; if (a < N && b > 1) v -= p2[a + 1][b - 1]; p2[a][b] = v;
    }
    vector<pair<int, int>> halls;
    for (int a = 1; a <= N; ++a) for (int b = a; b <= N; ++b) {
      int in = p2[a][b];
      if (in == b - a + 1 && in < N) {
        if (p2[1][b] - (a > 1 ? p2[1][a - 1] : 0) - in > 0 || p2[a][N] - (b < N ? p2[b + 1][N] : 0) - in > 0) halls.emplace_back(a, b);
      }
    }
    for (auto [a, b] : halls) for (int j = 0; j < N; ++j) {
      if (L[j] >= a && R[j] <= b) continue;
      if (L[j] >= a && L[j] <= b) { L[j] = b + 1; chg = true; }
      if (R[j] >= a && R[j] <= b) { R[j] = a - 1; chg = true; }
    }
    bool added = false;
    for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v)
      if (u != v && R[u] <= L[v] && !anc[v].test(u)) { adj[u].push_back(v); anc[v].set(u); anc[v].orw(anc[u], NW); added = true; }
    if (!added) {
      i64 lb = C0;
      for (int u = 0; u < N; ++u) for (int v = u + 1; v < N; ++v)
        lb += anc[v].test(u) ? O[u] * P[v] : (anc[u].test(v) ? O[v] * P[u] : min(O[u] * P[v], O[v] * P[u]));
      i64 sl = B - lb;
      if (sl >= 0) {
        for (int u = 0; u < N; ++u) for (int v = u + 1; v < N; ++v) {
          if (anc[v].test(u) || anc[u].test(v)) continue;
          i64 d = O[u] * P[v] - O[v] * P[u];
          if (d > sl) { adj[v].push_back(u); added = true; }
          else if (-d > sl) { adj[u].push_back(v); added = true; }
        }
        if (!added && (do_trans_b || sl <= B / 200) && sl < B / 5 + 1) {
          for (int u = 0; u < N && elapsed_sec() < tcap; ++u) {
            Bits A = anc[u]; A.set(u);
            for (int v = 0; v < N; ++v) {
              if (u == v || anc[v].test(u) || anc[u].test(v)) continue;
              Bits D = desc_[v]; D.set(v);
              i64 ex = 0; bool bad = false;
              for (int wi = 0; wi < NW && !bad; ++wi) for (u64 ma = A.w[wi]; ma && !bad; ma &= ma - 1) {
                int a = (wi << 6) | __builtin_ctzll(ma);
                for (int wj = 0; wj < NW; ++wj) for (u64 mb = D.w[wj] & ~desc_[a].w[wj] & ~anc[a].w[wj]; mb; mb &= mb - 1) {
                  int b = (wj << 6) | __builtin_ctzll(mb);
                  i64 d = O[a] * P[b] - O[b] * P[a];
                  if (d > 0 && (ex += d) > sl) { bad = true; break; }
                }
              }
              if (bad) { adj[v].push_back(u); added = true; }
            }
          }
        }
      }
    }
    if (added) {
      chg = true; build_tc(adj, ok); if (!ok) break;
      for (int u = 0; u < N; ++u) adj[u].clear();
      for (int u = 0; u < N; ++u) for (int wi = 0; wi < NW; ++wi) for (u64 m = desc_[u].w[wi]; m; m &= m - 1) {
        int v = (wi << 6) | __builtin_ctzll(m); if (!desc_[u].hit(anc[v], NW)) adj[u].push_back(v);
      }
    }
    if (!chg) break;
  }
  bool ok = true; build_tc(adj, ok); rebuild_tred();
}

NOINL void compute_meet_cost() {
  sm_prefO[0] = sm_prefP[0] = 0;
  for (int i = 0; i < N; ++i) { int u = smith_ord[i]; sm_prefO[i + 1] = sm_prefO[i] + O[u]; sm_prefP[i + 1] = sm_prefP[i] + P[u]; }
  auto cat = [&](int u, int k) -> i64 { return P[u] * sm_prefO[k] + O[u] * (totP - sm_prefP[k]); };
  static i64 base[MAXN];
  for (int u = 0; u < N; ++u) base[u] = cat(u, smith_rk[u]);
  for (int u = 0; u < N; ++u) {
    meet_cost[u][u] = 0.0f;
    for (int v = 0; v < N; ++v) if (u != v) {
      i64 os = O[u] + O[v], ps = P[u] + P[v];
      int lo = 0, hi = N;
      while (lo < hi) { int mid = (lo + hi) >> 1; int x = smith_ord[mid]; if (os * P[x] <= ps * O[x]) hi = mid; else lo = mid + 1; }
      int lwin = max(L[u], L[v] - 1) - 1, rwin = min(R[u], R[v] - 1) - 1;
      if (lwin <= rwin) lo = clamp(lo, max(0, lwin), min(N, rwin));
      i64 du = max(0LL, cat(u, lo) - base[u]), dv = max(0LL, cat(v, lo) - base[v]);
      meet_cost[u][v] = (float)((double)(du + dv + max(0LL, O[u] * P[v] - O[v] * P[u]) / 2) * invB);
    }
  }
}

struct Dinic {
  struct E { int to, rev; i64 cap; };
  vector<vector<E>> g; vector<int> lvl, it, q;
  explicit Dinic(int n) : g(n), lvl(n), it(n) { q.reserve(n); }
  void add(int u, int v, i64 c) { g[u].push_back({v, (int)g[v].size(), c}); g[v].push_back({u, (int)g[u].size() - 1, 0}); }
  NOINL bool bfs(int s, int t) {
    fill(lvl.begin(), lvl.end(), -1); q.clear(); lvl[s] = 0; q.push_back(s);
    for (size_t qh = 0; qh < q.size(); ++qh) { int u = q[qh]; for (auto& e : g[u]) if (e.cap > 0 && lvl[e.to] < 0) { lvl[e.to] = lvl[u] + 1; q.push_back(e.to); } }
    return lvl[t] >= 0;
  }
  NOINL i64 dfs(int u, int t, i64 f) {
    if (u == t || !f) return f;
    for (int& i = it[u]; i < (int)g[u].size(); ++i) {
      auto& e = g[u][i];
      if (e.cap > 0 && lvl[e.to] == lvl[u] + 1) if (i64 p = dfs(e.to, t, min(f, e.cap))) { e.cap -= p; g[e.to][e.rev].cap += p; return p; }
    }
    return 0;
  }
  NOINL i64 flow(int s, int t) { i64 f = 0; while (bfs(s, t)) { fill(it.begin(), it.end(), 0); while (i64 p = dfs(s, t, 1LL << 60)) f += p; } return f; }
};

NOINL void sidney_rec(const vector<int>& nd, vector<int>& loc, int& nr, double tcap) {
  int k = (int)nd.size(); if (!k) return;
  if (k == 1 || elapsed_sec() > tcap) {
    auto t = nd; sort(t.data(), t.data() + t.size(), smith_less);
    for (int u : t) sidney_rk[u] = nr++; return;
  }
  i64 ot = 0, pt = 0;
  for (int i = 0; i < k; ++i) { loc[nd[i]] = i; ot += O[nd[i]]; pt += P[nd[i]]; }
  vector<int> lf, rt;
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
    for (int u : t) sidney_rk[u] = nr++; return;
  }
  sidney_rec(lf, loc, nr, tcap); sidney_rec(rt, loc, nr, tcap);
}

NOINL void compute_sidney(double tcap) {
  int nr = 0; vector<int> loc(N, -1), all(N); iota(all.begin(), all.end(), 0);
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
NOINL bool build_edf(int* pi, bool fwd, EdfFn fn, void* ctx, int max_chk = 48, double tcap = 1e9) {
  Bits used; used.reset(); static int deg[MAXN];
  for (int u = 0; u < N; ++u) deg[u] = (int)(fwd ? tin[u].size() : tout[u].size());
  pi[0] = pi[N + 1] = N;
  vector<pair<double, int>> sc; sc.reserve(N);
  bool skip_oracle = no_constraints || no_win;
  for (int step = 0; step < N; ++step) {
    int k = fwd ? (step + 1) : (N - step), edf_u = -1, ref = fwd ? pi[k - 1] : pi[k + 1];
    sc.clear();
    for (int u = 0; u < N; ++u) if (!used.test(u) && !deg[u] && (fwd ? L[u] <= k : R[u] >= k)) {
      sc.emplace_back(-fn(u, ref, k, ctx), u);
      if (edf_u < 0 || (fwd ? (R[u] < R[edf_u] || (R[u] == R[edf_u] && smith_less(u, edf_u)))
                            : (L[u] > L[edf_u] || (L[u] == L[edf_u] && smith_less(edf_u, u))))) edf_u = u;
    }
    if (edf_u < 0) return false;
    int ch = -1;
    if (max_chk > 0 && (int)sc.size() > 1) {
      if (skip_oracle) {
        auto best_it = min_element(sc.begin(), sc.end());
        ch = best_it->second;
        used.set(ch); for (int v : (fwd ? tout[ch] : tin[ch])) --deg[v];
      } else {
        sort(sc.begin(), sc.end());
        int chk = 0;
        for (auto [sv, u] : sc) {
          (void)sv;
          if (u == edf_u) { ch = u; break; }
          if ((chk & 3) == 0 && elapsed_sec() > tcap) { max_chk = 0; break; }
          if (chk++ >= max_chk) break;
          used.set(u); for (int v : (fwd ? tout[u] : tin[u])) --deg[v];
          if (edf_check(k + (fwd ? 1 : -1), fwd, used, deg)) { ch = u; break; }
          for (int v : (fwd ? tout[u] : tin[u])) ++deg[v];
          used.clr(u);
        }
      }
    }
    if (ch < 0 || (ch == edf_u && !skip_oracle)) { ch = edf_u; used.set(ch); for (int v : (fwd ? tout[ch] : tin[ch])) --deg[v]; }
    pi[k] = ch;
  }
  return true;
}

// Fast exact int64 rectangular Hungarian (nr <= nc), 0-indexed. Values >= 1e16 are forbidden.
NOINL bool hungarian_rect(int nr, int nc, const vector<double>& ad, vector<int>& r2c, double tcap = 1e9) {
  if (nr <= 0 || nc < nr) return false;
  double mn = 1e30, mx = -1e30;
  for (double x : ad) if (x < 1e16) { if (x < mn) mn = x; if (x > mx) mx = x; }
  if (mn > mx) return false;
  double span = max(1e-12, mx - mn);
  constexpr i64 SCALE = 10000000000LL; // 1e10
  constexpr i64 FORB = 100000000000000LL; // 1e14
  constexpr i64 INF = 1LL << 60;
  vector<i64> a((size_t)nr * nc);
  for (size_t i = 0; i < ad.size(); ++i) a[i] = (ad[i] >= 1e16) ? FORB : (i64)llround((ad[i] - mn) / span * (double)SCALE);
  vector<i64> u(nr + 1, 0), v(nc + 1, 0), minv(nc + 1);
  vector<int> p(nc + 1, 0), way(nc + 1, 0);
  vector<char> used(nc + 1);
  for (int i = 1; i <= nr; ++i) {
    if ((i & 31) == 0 && elapsed_sec() > tcap) return false;
    p[0] = i; int j0 = 0;
    fill(minv.begin(), minv.end(), INF); fill(used.begin(), used.end(), 0);
    do {
      used[j0] = 1; int i0 = p[j0], j1 = 0; i64 delta = INF, ui = u[i0];
      const i64* row = &a[(size_t)(i0 - 1) * nc];
      for (int j = 1; j <= nc; ++j) if (!used[j]) {
        i64 cur = row[j - 1] - ui - v[j];
        if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
        if (minv[j] < delta) { delta = minv[j]; j1 = j; }
      }
      if (!j1) return false;
      for (int j = 0; j <= nc; ++j) { if (used[j]) { u[p[j]] += delta; v[j] -= delta; } else minv[j] -= delta; }
      j0 = j1;
    } while (p[j0]);
    do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
  }
  r2c.assign(nr, -1);
  for (int j = 1; j <= nc; ++j) if (p[j] >= 1 && p[j] <= nr) r2c[p[j] - 1] = j - 1;
  for (int i = 0; i < nr; ++i) if (r2c[i] < 0 || ad[(size_t)i * nc + r2c[i]] >= 1e16) return false;
  return true;
}

NOINL void rebuild_candidates(double alpha) {
  cur_alpha = alpha;
  double cb = (double)smith_cost * invB;
  double cpen = (cb > 0.65) ? 0.85 : ((cb > 0.10) ? 0.35 : 0.02);
  int k1 = min(N - 1, 40), k2 = min(N - 1, 24);
  vector<pair<double, int>> tmp; tmp.reserve(N);
  vector<double> vals; vals.reserve(N);
  static int mk[MAXN], st = 0;
  double sum_tg = 0; int cnt_tg = 0;
  for (int di = 0; di < 2; ++di) {
    bool od = (di == 0);
    for (int u = 0; u < N; ++u) {
      ++st; int cnt = 0; tmp.clear(); vals.clear();
      for (int v = 0; v < N; ++v) {
        int a = od ? u : v, b = od ? v : u;
        if (a == b || forbid_adj[a][b]) continue;
        double w = alpha * S_mat[a][b] - 2.0e-6 * R_mat[a][b] - cpen * meet_cost[a][b];
        tmp.emplace_back(-w, v); if (od) vals.push_back(w);
      }
      if (od && !vals.empty()) {
        size_t mid = vals.size() / 2; nth_element(vals.begin(), vals.begin() + mid, vals.end());
        sum_tg += *max_element(vals.begin() + mid, vals.end()) - vals[mid]; ++cnt_tg;
      }
      int t1 = min(k1, (int)tmp.size());
      if (t1 > 0) {
        nth_element(tmp.begin(), tmp.begin() + t1, tmp.end());
        sort(tmp.begin(), tmp.begin() + t1);
        for (int i = 0; i < t1; ++i) { mk[tmp[i].second] = st; (od ? cand_out[u] : cand_in[u])[cnt++] = tmp[i].second; }
      }
      if (k2 > 0 && (int)tmp.size() > t1 && cpen > 0.01) {
        for (auto& kv : tmp) { int v = kv.second, a = od ? u : v, b = od ? v : u; kv.first = -(alpha * S_mat[a][b] - 2.0e-6 * R_mat[a][b]); }
        int lim = min((int)tmp.size(), t1 + k2);
        nth_element(tmp.begin(), tmp.begin() + lim, tmp.end());
        sort(tmp.begin(), tmp.begin() + lim);
        for (int i = 0; i < lim && cnt < MAXK; ++i) if (mk[tmp[i].second] != st) { mk[tmp[i].second] = st; (od ? cand_out[u] : cand_in[u])[cnt++] = tmp[i].second; }
      }
      (od ? cand_out_cnt[u] : cand_in_cnt[u]) = cnt;
    }
  }
  if (cnt_tg > 0) top_edge_gain = sum_tg / cnt_tg;
}

struct State {
  int pi[MAXN + 2], pos[MAXN + 1];
  i64 pO[MAXN + 2], pP[MAXN + 2], pOP[MAXN + 2], pD[MAXN + 2], pRG[MAXN + 2], pRE[MAXN + 2];
  i64 G = 0, E = 0, cost = 0;
  NOINL void init(const int* a) { pi[0] = pi[N + 1] = N; memcpy(pi + 1, a + 1, sizeof(int) * N); rebuild_all(); }
  NOINL void rebuild_all() {
    pO[0] = pP[0] = pOP[0] = pD[0] = pRG[0] = pRG[1] = pRE[0] = pRE[1] = 0;
    i64 ctx = L0, c = 0, g = 0, e = 0;
    for (int k = 1; k <= N; ++k) {
      int a = pi[k]; pos[a] = k; i64 oa = O[a], pa = P[a];
      c += pa * ctx + Pout[a] * oa; ctx += oa;
      pOP[k] = pOP[k - 1] + oa * pP[k - 1]; pD[k] = pD[k - 1] + oa * pa;
      pO[k] = pO[k - 1] + oa; pP[k] = pP[k - 1] + pa;
      if (k < N) { int b = pi[k + 1]; g += S_mat[a][b]; e += R_mat[a][b]; pRG[k + 1] = pRG[k] + S_mat[b][a] - S_mat[a][b]; pRE[k + 1] = pRE[k] + R_mat[b][a] - R_mat[a][b]; }
    }
    G = g; E = e; cost = c;
  }
  NOINL void rebuild_from(int lo) {
    for (int k = lo < 1 ? 1 : lo; k <= N; ++k) {
      int a = pi[k]; pos[a] = k; i64 oa = O[a], pa = P[a];
      pOP[k] = pOP[k - 1] + oa * pP[k - 1]; pD[k] = pD[k - 1] + oa * pa;
      pO[k] = pO[k - 1] + oa; pP[k] = pP[k - 1] + pa;
      if (k > 1) { int p = pi[k - 1]; pRG[k] = pRG[k - 1] + S_mat[a][p] - S_mat[p][a]; pRE[k] = pRE[k - 1] + R_mat[a][p] - R_mat[p][a]; }
    }
  }
  inline void rev_int(int a, int b, i64& dg, i64& de, i64& dc) const {
    dg = pRG[b] - pRG[a]; de = pRE[b] - pRE[a];
    dc = 2 * (pOP[b] - pOP[a - 1]) + (pD[b] - pD[a - 1]) - (pP[a - 1] + pP[b]) * (pO[b] - pO[a - 1]);
  }
  inline bool can_swap1(int a, int b) const {
    int u = pi[a], v = pi[b];
    if (b < L[u] || b > R[u] || a < L[v] || a > R[v]) return false;
    for (int w : tout[u]) if (pos[w] <= b) return false;
    for (int w : tin[v]) if (pos[w] >= a) return false;
    return true;
  }
  NOINL bool can_shift_r(int a, int b, int c) const {
    int lx = b - a + 1, ly = c - b;
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }
    return true;
  }
  inline bool can_shift_l(int a, int b, int c) const { return can_shift_r(c, a - 1, b); }
  NOINL bool can_rev(int a, int b) const {
    for (int k = a; k <= b; ++k) { int np = a + b - k; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) if (pos[w] <= b) return false;
    return true;
  }
  NOINL bool can_swap_blk(int a, int b, int c, int d) const {
    int lx = b - a + 1, ly = d - c + 1, sm = ly - lx, nx = d - lx + 1;
    for (int k = a; k <= b; ++k) { int np = nx + k - a; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    for (int k = c; k <= d; ++k) { int np = a + k - c; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    if (sm > 0) for (int k = b + 1; k < c; ++k) if (k + sm > R[pi[k]]) return false;
    if (sm < 0) for (int k = b + 1; k < c; ++k) if (k + sm < L[pi[k]]) return false;
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= d) return false; }
    for (int k = c; k <= d; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= a && pw < c) return false; }
    return true;
  }
  NOINL bool can_rev_shift(int a, int b, int c) const {
    int lx = b - a + 1;
    if (c > b) {
      int ns = c - lx + 1;
      for (int t = 0; t < lx; ++t) { int u = pi[b - t]; if (ns + t < L[u] || ns + t > R[u]) return false; }
      for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
      for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) if (pos[w] <= c) return false;
    } else {
      for (int t = 0; t < lx; ++t) { int u = pi[b - t]; if (c + t < L[u] || c + t > R[u]) return false; }
      for (int k = c; k < a; ++k) if (k + lx > R[pi[k]]) return false;
      for (int k = a; k <= b; ++k) {
        for (int w : tout[pi[k]]) if (pos[w] <= b) return false;
        for (int w : tin[pi[k]]) if (pos[w] >= c && pos[w] < a) return false;
      }
    }
    return true;
  }
  NOINL void app_swap1(int a, int b, i64 dg, i64 de, i64 dc) { swap(pi[a], pi[b]); G += dg; E += de; cost += dc; rebuild_from(a); }
  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) { rotate(pi + a, pi + b + 1, pi + c + 1); G += dg; E += de; cost += dc; rebuild_from(a); }
  NOINL void app_rev(int a, int b, i64 dg, i64 de, i64 dc) { reverse(pi + a, pi + b + 1); G += dg; E += de; cost += dc; rebuild_from(a); }
  NOINL void app_swap_blk(int a, int b, int c, int d, i64 dg, i64 de, i64 dc) {
    static int t[MAXN + 2]; int p = 0;
    for (int k = c; k <= d; ++k) t[p++] = pi[k];
    for (int k = b + 1; k < c; ++k) t[p++] = pi[k];
    for (int k = a; k <= b; ++k) t[p++] = pi[k];
    memcpy(pi + a, t, sizeof(int) * p); G += dg; E += de; cost += dc; rebuild_from(a);
  }
  NOINL void app_rev_shift(int a, int b, int c, i64 dg, i64 de, i64 dc) {
    reverse(pi + a, pi + b + 1);
    if (c > b) rotate(pi + a, pi + b + 1, pi + c + 1);
    else rotate(pi + c, pi + a, pi + b + 1);
    G += dg; E += de; cost += dc; rebuild_from(min(a, c));
  }
};

inline void ev_swap_blk(const State& s, int a, int b, int c, int d, i64& dg, i64& de, i64& dc) {
  const int* pi = s.pi;
  i64 oX = s.pO[b] - s.pO[a - 1], pX = s.pP[b] - s.pP[a - 1], oY = s.pO[d] - s.pO[c - 1], pY = s.pP[d] - s.pP[c - 1];
  i64 oM = s.pO[c - 1] - s.pO[b], pM = s.pP[c - 1] - s.pP[b];
  dc = (oY - oX) * pM + (pX - pY) * oM + oY * pX - oX * pY;
  int pr = pi[a - 1], x0 = pi[a], x1 = pi[b], y0 = pi[c], y1 = pi[d], nx = pi[d + 1];
  if (b + 1 == c) {
    dg = S_mat[pr][y0] + S_mat[y1][x0] + S_mat[x1][nx] - S_mat[pr][x0] - S_mat[x1][y0] - S_mat[y1][nx];
    de = R_mat[pr][y0] + R_mat[y1][x0] + R_mat[x1][nx] - R_mat[pr][x0] - R_mat[x1][y0] - R_mat[y1][nx];
  } else {
    int m0 = pi[b + 1], m1 = pi[c - 1];
    dg = S_mat[pr][y0] + S_mat[y1][m0] + S_mat[m1][x0] + S_mat[x1][nx] - S_mat[pr][x0] - S_mat[x1][m0] - S_mat[m1][y0] - S_mat[y1][nx];
    de = R_mat[pr][y0] + R_mat[y1][m0] + R_mat[m1][x0] + R_mat[x1][nx] - R_mat[pr][x0] - R_mat[x1][m0] - R_mat[m1][y0] - R_mat[y1][nx];
  }
}
inline void ev_shift_r(const State& s, int a, int b, int c, i64& dg, i64& de, i64& dc) {
  const int* pi = s.pi;
  dc = (s.pO[c] - s.pO[b]) * (s.pP[b] - s.pP[a - 1]) - (s.pO[b] - s.pO[a - 1]) * (s.pP[c] - s.pP[b]);
  int pr = pi[a - 1], x0 = pi[a], x1 = pi[b], y0 = pi[b + 1], y1 = pi[c], nx = pi[c + 1];
  dg = S_mat[pr][y0] + S_mat[y1][x0] + S_mat[x1][nx] - S_mat[pr][x0] - S_mat[x1][y0] - S_mat[y1][nx];
  de = R_mat[pr][y0] + R_mat[y1][x0] + R_mat[x1][nx] - R_mat[pr][x0] - R_mat[x1][y0] - R_mat[y1][nx];
}
inline void ev_rev(const State& s, int a, int b, i64& dg, i64& de, i64& dc) {
  s.rev_int(a, b, dg, de, dc);
  int pr = s.pi[a - 1], x0 = s.pi[a], x1 = s.pi[b], nx = s.pi[b + 1];
  dg += S_mat[pr][x1] + S_mat[x0][nx] - S_mat[pr][x0] - S_mat[x1][nx];
  de += R_mat[pr][x1] + R_mat[x0][nx] - R_mat[pr][x0] - R_mat[x1][nx];
}
inline void ev_rev_shift(const State& s, int a, int b, int c, i64& dg, i64& de, i64& dc) {
  s.rev_int(a, b, dg, de, dc);
  const int* pi = s.pi;
  i64 oX = s.pO[b] - s.pO[a - 1], pX = s.pP[b] - s.pP[a - 1];
  if (c > b) {
    dc += (s.pO[c] - s.pO[b]) * pX - oX * (s.pP[c] - s.pP[b]);
    int pr = pi[a - 1], x0 = pi[a], x1 = pi[b], y0 = pi[b + 1], y1 = pi[c], nx = pi[c + 1];
    dg += S_mat[pr][y0] + S_mat[y1][x1] + S_mat[x0][nx] - S_mat[pr][x0] - S_mat[x1][y0] - S_mat[y1][nx];
    de += R_mat[pr][y0] + R_mat[y1][x1] + R_mat[x0][nx] - R_mat[pr][x0] - R_mat[x1][y0] - R_mat[y1][nx];
  } else {
    dc += oX * (s.pP[a - 1] - s.pP[c - 1]) - (s.pO[a - 1] - s.pO[c - 1]) * pX;
    int pr = pi[c - 1], y0 = pi[c], y1 = pi[a - 1], x0 = pi[a], x1 = pi[b], nx = pi[b + 1];
    dg += S_mat[pr][x1] + S_mat[x0][y0] + S_mat[y1][nx] - S_mat[pr][y0] - S_mat[y1][x0] - S_mat[x1][nx];
    de += R_mat[pr][x1] + R_mat[x0][y0] + R_mat[y1][nx] - R_mat[pr][y0] - R_mat[y1][x0] - R_mat[x1][nx];
  }
}
inline void ev_swap1(const State& s, int a, int b, i64& dg, i64& de, i64& dc) { ev_swap_blk(s, a, a, b, b, dg, de, dc); }

// Exact bitmask DP for small N <= 18 (layer-free with pruning)
NOINL bool small_dp(double alpha, double beta, double mu, int* opi, i64& og, i64& oe, i64& oc, double tcap) {
  const int S = 1 << N; const double NINF = -1e30;
  vector<double> dp((size_t)S * N, NINF); vector<uint8_t> par((size_t)S * N, 0);
  int am[20] = {}, must[22] = {};
  for (int v = 0; v < N; ++v) { must[R[v]] |= 1 << v; for (int u = 0; u < N; ++u) if (anc[v].test(u)) am[v] |= 1 << u; }
  for (int k = 1; k <= N; ++k) must[k] |= must[k - 1];
  double w[20][20];
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) w[i][j] = alpha * S_mat[i][j] - beta * R_mat[i][j];
  vector<i64> os(S, 0);
  for (int m = 1; m < S; ++m) { int l = m & -m; os[m] = os[m ^ l] + O[__builtin_ctz(l)]; }
  for (int i = 0; i < N; ++i) if (!am[i] && L[i] <= 1 && R[i] >= 1) dp[(size_t)(1 << i) * N + i] = -mu * (double)(P[i] * L0 + Pout[i] * O[i]);
  for (int m = 1; m < S - 1; ++m) {
    if ((m & 8191) == 0 && elapsed_sec() > tcap) return false;
    int pc = __builtin_popcount(m);
    if ((m & must[pc]) != must[pc]) continue;
    int rem = (S - 1) ^ m, fc = rem & must[pc + 1];
    if (fc & (fc - 1)) continue;
    int cm = fc ? fc : rem; i64 ctx = L0 + os[m];
    const double* row = &dp[(size_t)m * N]; int al[20], ac = 0;
    for (int x = m; x; x &= x - 1) { int l = __builtin_ctz(x); if (row[l] > NINF * 0.5) al[ac++] = l; }
    if (!ac) continue;
    for (int x = cm; x; x &= x - 1) {
      int nx = __builtin_ctz(x);
      if (L[nx] > pc + 1 || R[nx] < pc + 1 || (m & am[nx]) != am[nx]) continue;
      double cp = -mu * (double)(P[nx] * ctx + Pout[nx] * O[nx]), bv = NINF; int bl = -1;
      for (int t = 0; t < ac; ++t) { int l = al[t]; double v = row[l] + w[l][nx]; if (v > bv) { bv = v; bl = l; } }
      if (bl >= 0) { size_t idx = (size_t)(m | (1 << nx)) * N + nx; double nv = bv + cp; if (nv > dp[idx]) { dp[idx] = nv; par[idx] = (uint8_t)bl; } }
    }
  }
  double bv = NINF; int last = -1, full = S - 1;
  for (int i = 0; i < N; ++i) if (dp[(size_t)full * N + i] > bv) { bv = dp[(size_t)full * N + i]; last = i; }
  if (last < 0) return false;
  for (int k = N, cur = full; k >= 1; --k) { opi[k] = last; int pr = par[(size_t)cur * N + last]; cur ^= 1 << last; last = pr; }
  opi[0] = opi[N + 1] = N; bool ok; eval_orig(opi, og, oe, oc, ok); return ok;
}

// Exact narrow-frontier DP when max_active <= 14
NOINL bool frontier_dp(double alpha, double beta, double mu, int* opi, i64& og, i64& oe, i64& oc, double tcap) {
  vector<vector<int>> act(N + 2), mid_map(N + 2), ll(N + 2);
  vector<vector<uint16_t>> mks(N + 2);
  vector<i64> fo(N + 2, 0); vector<int> fc(N + 2, 0);
  int ma = 0;
  for (int k = 1; k <= N; ++k) {
    for (int i = 0; i < N; ++i) { if (R[i] < k) { fo[k] += O[i]; ++fc[k]; } else if (L[i] <= k) act[k].push_back(i); }
    ma = max(ma, (int)act[k].size());
  }
  fc[N + 1] = N; fo[N + 1] = totO;
  if (ma > 14) return false;
  ll[1].push_back(N); for (int k = 2; k <= N + 1; ++k) ll[k] = act[k - 1];
  size_t tot = 0;
  for (int k = 1; k <= N + 1; ++k) {
    if (elapsed_sec() > tcap) return false;
    int ak = (int)act[k].size(), need = (k - 1) - fc[k];
    if (need < 0 || need > ak) return false;
    mid_map[k].assign(1 << ak, -1);
    for (int m = 0; m < (1 << ak); ++m) {
      if (__builtin_popcount(m) != need) continue;
      bool ok = true;
      for (int j = 0; j < ak && ok; ++j) if (m & (1 << j)) {
        int v = act[k][j];
        for (int i = 0; i < ak; ++i) if (!(m & (1 << i)) && anc[v].test(act[k][i])) { ok = false; break; }
      }
      if (ok) { mid_map[k][m] = (int)mks[k].size(); mks[k].push_back((uint16_t)m); }
    }
    tot += mks[k].size() * ll[k].size();
    if (tot > 25000000ULL) return false;
  }
  const double NINF = -1e30;
  vector<vector<uint32_t>> par(N + 2);
  vector<double> cdp(mks[1].size() * ll[1].size(), NINF); cdp[0] = 0.0;
  static int pinx[MAXN];
  for (int k = 1; k <= N; ++k) {
    if ((k & 15) == 0 && elapsed_sec() > tcap) return false;
    int ak = (int)act[k].size(), an = (int)act[k + 1].size();
    for (int u : act[k]) pinx[u] = -1;
    for (int j = 0; j < an; ++j) pinx[act[k + 1][j]] = j;
    int nb[16], am[16], expm = 0;
    for (int i = 0; i < ak; ++i) {
      int u = act[k][i]; nb[i] = pinx[u]; if (R[u] == k) expm |= 1 << i;
      int a = 0; for (int j = 0; j < ak; ++j) if (anc[u].test(act[k][j])) a |= 1 << j;
      am[i] = a;
    }
    int nmc = (int)mks[k].size(), nlc = (int)ll[k].size(), nmn = (int)mks[k + 1].size();
    vector<double> ndp((size_t)nmn * ak, NINF); par[k + 1].assign((size_t)nmn * ak, 0);
    for (int mi = 0; mi < nmc; ++mi) {
      int m = mks[k][mi], ue = expm & ~m;
      if (ue & (ue - 1)) continue;
      int cm = ue ? ue : (((1 << ak) - 1) ^ m);
      i64 ctx = L0 + fo[k]; int bnm = 0;
      for (int i = 0; i < ak; ++i) if (m & (1 << i)) { ctx += O[act[k][i]]; if (nb[i] >= 0) bnm |= 1 << nb[i]; }
      const double* row = &cdp[(size_t)mi * nlc]; int al[16], ac = 0;
      for (int li = 0; li < nlc; ++li) if (row[li] > NINF * 0.5) al[ac++] = li;
      if (!ac) continue;
      for (int x = cm; x; x &= x - 1) {
        int pk = __builtin_ctz(x); if ((m & am[pk]) != am[pk]) continue;
        int nmi = mid_map[k + 1][bnm | (nb[pk] >= 0 ? (1 << nb[pk]) : 0)]; if (nmi < 0) continue;
        int u = act[k][pk]; double cp = -mu * (double)(P[u] * ctx + Pout[u] * O[u]), bv = NINF; int bl = -1;
        for (int t = 0; t < ac; ++t) { int li = al[t], pr = ll[k][li]; double v = row[li] + alpha * S_mat[pr][u] - beta * R_mat[pr][u]; if (v > bv) { bv = v; bl = li; } }
        if (bl >= 0) { size_t idx = (size_t)nmi * ak + pk; double nv = bv + cp; if (nv > ndp[idx]) { ndp[idx] = nv; par[k + 1][idx] = ((uint32_t)mi << 4) | (uint32_t)bl; } }
      }
    }
    cdp.swap(ndp);
  }
  double bv = NINF; int li = -1;
  for (int i = 0; i < (int)ll[N + 1].size(); ++i) if (cdp[i] > bv) { bv = cdp[i]; li = i; }
  if (li < 0) return false;
  for (int k = N + 1, mi = 0; k >= 2; --k) {
    opi[k - 1] = ll[k][li];
    uint32_t cd = par[k][(size_t)mi * ll[k].size() + li];
    mi = (int)(cd >> 4); li = (int)(cd & 15);
  }
  opi[0] = opi[N + 1] = N; bool ok; eval_orig(opi, og, oe, oc, ok); return ok;
}

using DpFn = bool (*)(double, double, double, int*, i64&, i64&, i64&, double);
NOINL bool solve_parametric_dp(DpFn dp_fn, double tcap) {
  int pi[MAXN + 2]; i64 g = 0, e = 0, c = 0; bool any = false;
  if (dp_fn(0.0, 0.0, invB, pi, g, e, c, tcap)) { try_best_chk(pi); any = true; }
  double alpha = 1.0 / max(1.0, (double)(Q_s + (has_best ? best_G : 50000LL * (N - 1))));
  for (int it = 0; it < 7 && elapsed_sec() < tcap; ++it) {
    if (!dp_fn(alpha, 2.0e-6, invB, pi, g, e, c, tcap)) break;
    any = true;
    if (c <= B) {
      try_best_chk(pi);
      if (Q_s + g > 0) {
        double na = 1.0 / (double)(Q_s + g);
        if (fabs(na - alpha) <= alpha * 1e-9) { proved_exact = true; break; }
        alpha = na; continue;
      }
    } else {
      double lo = invB, hi = invB * 2.0; bool ok = false;
      for (int s = 0; s < 28 && elapsed_sec() < tcap; ++s) {
        if (!dp_fn(alpha, 2.0e-6, hi, pi, g, e, c, tcap)) break;
        if (c <= B) { try_best_chk(pi); ok = true; break; }
        lo = hi; hi *= 2.5;
      }
      if (ok) for (int s = 0; s < 12 && elapsed_sec() < tcap; ++s) {
        double mid = 0.5 * (lo + hi);
        if (!dp_fn(alpha, 2.0e-6, mid, pi, g, e, c, tcap)) break;
        if (c <= B) { try_best_chk(pi); hi = mid; } else lo = mid;
      }
    }
    double na = 1.0 / max(1.0, (double)(Q_s + (has_best ? best_G : g)));
    if (fabs(na - alpha) <= alpha * 1e-5) break;
    alpha = na;
  }
  return any;
}

// Hungarian AP cycle cover + Karp-Steele patching (supports fixed entry/exit anchors, meet_cost, quadratic rank, extra penalties)
NOINL bool build_ap_path(const vector<int>& nd, double alpha, double mu_mc, double quad_rk, double win_pen,
                   bool resp_forb, vector<int>& out_path, double tcap,
                   int entry_u = -1, int exit_u = -1,
                   vector<pair<int, int>>* ap_edges = nullptr,
                   const vector<pair<int, int>>* extra_forb = nullptr) {
  int k = (int)nd.size(); if (!k) { out_path.clear(); return true; }
  if (k == 1) { out_path = nd; return true; }
  int sz = k + 1;
  double maxw = 1e-3;
  vector<double> mat((size_t)sz * sz, 0.0);
  if (entry_u >= 0 && entry_u < N) for (int i = 0; i < k; ++i) {
    double w = alpha * S_mat[entry_u][nd[i]] - 2.0e-6 * R_mat[entry_u][nd[i]];
    mat[(size_t)k * sz + i] = -w; maxw = max(maxw, fabs(w));
  }
  if (exit_u >= 0 && exit_u < N) for (int i = 0; i < k; ++i) {
    double w = alpha * S_mat[nd[i]][exit_u] - 2.0e-6 * R_mat[nd[i]][exit_u];
    mat[(size_t)i * sz + k] = -w; maxw = max(maxw, fabs(w));
  }
  double invN = 1.0 / max(1, N);
  for (int i = 0; i < k; ++i) {
    int u = nd[i];
    for (int j = 0; j < k; ++j) if (i != j) {
      int v = nd[j];
      if (resp_forb && forbid_adj[u][v]) continue;
      double w = alpha * S_mat[u][v] - 2.0e-6 * R_mat[u][v] - mu_mc * meet_cost[u][v];
      if (quad_rk > 0.0) { double dr = (double)(smith_rk[u] - smith_rk[v]) * invN; w -= quad_rk * dr * dr; }
      if (win_pen > 0.0) { double d = (0.5 * (L[u] + R[u]) - 0.5 * (L[v] + R[v]) + 1.0) * invN; w -= (d > 0 ? win_pen * d : 0.2 * win_pen * (-d)); }
      mat[(size_t)i * sz + j] = -w; maxw = max(maxw, fabs(w));
    }
  }
  double FORB = maxw * 500.0 + 10.0;
  for (int i = 0; i < k; ++i) {
    mat[(size_t)i * sz + i] = FORB * 10.0;
    if (resp_forb) for (int j = 0; j < k; ++j) if (i != j && forbid_adj[nd[i]][nd[j]]) mat[(size_t)i * sz + j] = FORB;
  }
  mat[(size_t)k * sz + k] = FORB * 10.0;
  if (extra_forb && !extra_forb->empty()) {
    static int loc[MAXN]; for (int u : nd) loc[u] = -1;
    for (int i = 0; i < k; ++i) loc[nd[i]] = i;
    for (auto [u, v] : *extra_forb) if (loc[u] >= 0 && loc[v] >= 0) mat[(size_t)loc[u] * sz + loc[v]] = FORB * 0.5;
  }
  vector<int> nxt;
  if (!hungarian_rect(sz, sz, mat, nxt, tcap)) return false;
  if (ap_edges) {
    ap_edges->clear();
    for (int i = 0; i < k; ++i) if (nxt[i] < k && (!resp_forb || !forbid_adj[nd[i]][nd[nxt[i]]])) ap_edges->emplace_back(nd[i], nd[nxt[i]]);
  }
  vector<int> cid(sz, -1); vector<vector<int>> cycs;
  for (int i = 0; i < sz; ++i) if (cid[i] < 0) {
    int id = (int)cycs.size(); vector<int> c;
    for (int cur = i; cid[cur] < 0; cur = nxt[cur]) { cid[cur] = id; c.push_back(cur); }
    cycs.push_back(std::move(c));
  }
  int ac = (int)cycs.size();
  while (ac > 1 && elapsed_sec() < tcap) {
    int sm = -1;
    for (int i = 0; i < (int)cycs.size(); ++i) if (!cycs[i].empty() && (sm < 0 || cycs[i].size() < cycs[sm].size())) sm = i;
    double bi = 1e30; int bo = -1, bis = -1, bio = -1;
    const auto& cs = cycs[sm]; int ls = (int)cs.size();
    for (int o = 0; o < (int)cycs.size(); ++o) if (o != sm && !cycs[o].empty()) {
      const auto& co = cycs[o]; int lo = (int)co.size();
      for (int is = 0; is < ls; ++is) {
        int u = cs[is], un = cs[(is + 1) % ls]; double cu = mat[(size_t)u * sz + un];
        for (int io = 0; io < lo; ++io) {
          int v = co[io], vn = co[(io + 1) % lo];
          double inc = mat[(size_t)u * sz + vn] + mat[(size_t)v * sz + un] - cu - mat[(size_t)v * sz + vn];
          if (inc < bi) { bi = inc; bo = o; bis = is; bio = io; }
        }
      }
    }
    if (bo < 0) break;
    const auto& co = cycs[bo]; int lo = (int)co.size();
    vector<int> mg; mg.reserve(lo + ls);
    for (int t = 0; t <= bio; ++t) mg.push_back(co[t]);
    for (int t = 1; t <= ls; ++t) mg.push_back(cs[(bis + t) % ls]);
    for (int t = bio + 1; t < lo; ++t) mg.push_back(co[t]);
    cycs[bo] = std::move(mg); cycs[sm].clear(); --ac;
  }
  out_path.clear(); out_path.reserve(k);
  for (const auto& c : cycs) if (!c.empty()) {
    int dp = -1; for (int i = 0; i < (int)c.size(); ++i) if (c[i] == k) { dp = i; break; }
    if (dp >= 0) for (int t = 1; t < (int)c.size(); ++t) { int v = c[(dp + t) % c.size()]; if (v < k) out_path.push_back(nd[v]); }
  }
  for (const auto& c : cycs) if (!c.empty()) {
    bool hd = false; for (int v : c) if (v == k) hd = true;
    if (!hd) for (int v : c) if (v < k) out_path.push_back(nd[v]);
  }
  return (int)out_path.size() == k;
}

NOINL void best_cyclic_rot(int* pi) {
  if (!no_constraints || N <= 2) return;
  i64 ctx = L0, c = 0, g = 0, e = 0;
  for (int k = 1; k <= N; ++k) {
    int a = pi[k]; c += P[a] * ctx + Pout[a] * O[a]; ctx += O[a];
    if (k < N) { g += S_mat[a][pi[k + 1]]; e += R_mat[a][pi[k + 1]]; }
  }
  int br = 0; bool bf = (c <= B); long double bs = bf ? compute_pts(g, e, c) : -1.0L; i64 bc = c;
  for (int r = 1; r < N; ++r) {
    int f = pi[r], sc = pi[r + 1], la = pi[r == 1 ? N : r - 1];
    g += S_mat[la][f] - S_mat[f][sc]; e += R_mat[la][f] - R_mat[f][sc];
    c += (totO - O[f]) * P[f] - O[f] * (totP - P[f]);
    if (c <= B) { long double s = compute_pts(g, e, c); if (!bf || s > bs) { bf = true; bs = s; br = r; bc = c; } }
    else if (!bf && c < bc) { bc = c; br = r; }
  }
  if (br > 0) rotate(pi + 1, pi + 1 + br, pi + N + 1);
}

// Forward decl
bool supernode_dp_smart(State& st, const vector<pair<int, int>>& segs, double alpha, bool pure_cost);
bool hungarian_gap_insert(State& st, const vector<pair<int, int>>& blks, double alpha, double mu, bool pc, double mix, double tcap);

// Multi-Fragment (DAG + interval-aware greedy edge contraction, optional Warnsdorff regret + window bias!)
NOINL bool build_multi_fragment(int* opi, double alpha, double mc_w, const vector<pair<int, int>>* seed_edges,
                          double jitter, Rng& rng, double tcap, vector<pair<int, int>>* out_segs = nullptr,
                          bool use_regret = false, double win_w = 0.0) {
  static int head[MAXN], tail[MAXN], clen[MAXN], cL[MAXN], cR[MAXN], cid[MAXN], nxt_nd[MAXN];
  static bool alive[MAXN];
  static Bits cAnc[MAXN], cDesc[MAXN];
  vector<int> act(N);
  for (int i = 0; i < N; ++i) {
    head[i] = tail[i] = cid[i] = i; clen[i] = 1; cL[i] = L[i]; cR[i] = R[i]; nxt_nd[i] = -1; alive[i] = true;
    cAnc[i] = anc[i]; cDesc[i] = desc_[i]; act[i] = i;
  }
  bool need_edf = !no_constraints;
  auto chain_edf = [&](vector<int>* ord, int skip_cv, int mod_cu, int nL, int nR, int nlen, const Bits& nAnc) -> bool {
    int nc = (int)act.size() - (skip_cv >= 0 ? 1 : 0);
    vector<pair<int, int>> byr; byr.reserve(nc);
    for (int c : act) if (c != skip_cv) byr.emplace_back(c == mod_cu ? nR : cR[c], c);
    sort(byr.begin(), byr.end());
    Bits placed; placed.reset();
    if (skip_cv >= 0) placed.set(skip_cv);
    if (ord) { ord->clear(); ord->reserve(nc); }
    int pos = 1;
    for (int s = 0; s < nc; ++s) {
      int pick = -1;
      for (auto [rc, c] : byr) {
        if (placed.test(c)) continue;
        if (rc < pos) return false;
        if ((c == mod_cu ? nL : cL[c]) > pos) continue;
        const Bits& ca = (c == mod_cu) ? nAnc : cAnc[c];
        bool ok = true;
        for (int wi = 0; wi < NW; ++wi) if (ca.w[wi] & ~placed.w[wi]) { ok = false; break; }
        if (ok && skip_cv >= 0 && c != mod_cu && cAnc[c].test(skip_cv) && !placed.test(mod_cu)) ok = false;
        if (ok) { pick = c; break; }
      }
      if (pick < 0) return false;
      placed.set(pick);
      if (ord) ord->push_back(pick);
      pos += (pick == mod_cu) ? nlen : clen[pick];
    }
    return true;
  };

  static double b1_out[MAXN], b2_out[MAXN], b1_in[MAXN], b2_in[MAXN];
  if (use_regret) {
    for (int i = 0; i < N; ++i) b1_out[i] = b2_out[i] = b1_in[i] = b2_in[i] = -1e30;
    for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v) if (u != v && !forbid_adj[u][v]) {
      double w = alpha * S_mat[u][v] - 2.0e-6 * R_mat[u][v] - mc_w * meet_cost[u][v];
      if (w > b1_out[u]) { b2_out[u] = b1_out[u]; b1_out[u] = w; } else if (w > b2_out[u]) b2_out[u] = w;
      if (w > b1_in[v]) { b2_in[v] = b1_in[v]; b1_in[v] = w; } else if (w > b2_in[v]) b2_in[v] = w;
    }
  }
  double invN = 1.0 / max(1, N);
  auto edge_sc = [&](int u, int v) {
    double w = alpha * S_mat[u][v] - 2.0e-6 * R_mat[u][v] - mc_w * meet_cost[u][v];
    if (use_regret) {
      double ro = (w >= b1_out[u] - 1e-12 && b2_out[u] > -1e29) ? (w - b2_out[u]) : 0.0;
      double ri = (w >= b1_in[v] - 1e-12 && b2_in[v] > -1e29) ? (w - b2_in[v]) : 0.0;
      w += 2.0 * (ro + ri);
    }
    if (win_w > 0.0) {
      double d = (0.5 * (L[u] + R[u]) - 0.5 * (L[v] + R[v]) + 1.0) * invN;
      w -= (d > 0 ? win_w * d : 0.25 * win_w * (-d));
    }
    if (jitter > 0) w += rng.r01() * jitter;
    return w;
  };
  vector<pair<double, int>> edges; edges.reserve(N * 26);
  if (seed_edges) {
    for (auto [u, v] : *seed_edges) if (!forbid_adj[u][v]) edges.emplace_back(-(1e6 + edge_sc(u, v)), (u << 10) | v);
  }
  vector<pair<double, int>> row; row.reserve(N);
  for (int u = 0; u < N; ++u) {
    row.clear();
    for (int v = 0; v < N; ++v) if (u != v && !forbid_adj[u][v]) row.emplace_back(-edge_sc(u, v), v);
    int tk = min(20, (int)row.size());
    if (tk > 0) {
      nth_element(row.begin(), row.begin() + tk, row.end());
      for (int i = 0; i < tk; ++i) edges.emplace_back(row[i].first, (u << 10) | row[i].second);
    }
  }
  sort(edges.begin(), edges.end());
  for (size_t ei = 0; ei < edges.size() && act.size() > 1; ++ei) {
    if ((ei & 31) == 0 && elapsed_sec() > tcap) break;
    int u = edges[ei].second >> 10, v = edges[ei].second & 1023, cu = cid[u], cv = cid[v];
    if (cu == cv || !alive[cu] || !alive[cv] || tail[cu] != u || head[cv] != v) continue;
    if (cAnc[cu].test(cv) || (cDesc[cu].test(cv) && cDesc[cu].hit(cAnc[cv], NW))) continue;
    int nL = max(cL[cu], cL[cv] - clen[cu]), nR = min(cR[cu], cR[cv] - clen[cu]);
    if (nL > nR) continue;
    int nlen = clen[cu] + clen[cv];
    Bits nAnc = cAnc[cu]; nAnc.orw(cAnc[cv], NW); nAnc.clr(cu); nAnc.clr(cv);
    if (need_edf && (elapsed_sec() > tcap || !chain_edf(nullptr, cv, cu, nL, nR, nlen, nAnc))) continue;
    nxt_nd[u] = v; tail[cu] = tail[cv]; clen[cu] = nlen; cL[cu] = nL; cR[cu] = nR;
    for (int x = head[cv]; x >= 0; x = nxt_nd[x]) cid[x] = cu;
    Bits nDesc = cDesc[cu]; nDesc.orw(cDesc[cv], NW); nDesc.clr(cu); nDesc.clr(cv);
    cAnc[cu] = nAnc; cDesc[cu] = nDesc; alive[cv] = false;
    act.erase(find(act.begin(), act.end(), cv));
    for (int cw : act) if (cw != cu) {
      if (cDesc[cw].test(cu) || cDesc[cw].test(cv)) { cDesc[cw].set(cu); cDesc[cw].orw(nDesc, NW); cDesc[cw].clr(cv); }
      if (cAnc[cw].test(cu) || cAnc[cw].test(cv)) { cAnc[cw].set(cu); cAnc[cw].orw(nAnc, NW); cAnc[cw].clr(cv); }
    }
  }
  vector<int> ord; Bits dummy; dummy.reset();
  if (!chain_edf(&ord, -1, -1, 0, 0, 0, dummy)) return false;
  opi[0] = opi[N + 1] = N; if (out_segs) out_segs->clear();
  int p = 1;
  for (int c : ord) { int st = p; for (int x = head[c]; x >= 0; x = nxt_nd[x]) opi[p++] = x; if (out_segs) out_segs->emplace_back(st, p - 1); }
  return p == N + 1;
}

// Fast DAG- & Window-aware Beam Search with 1-step deadline lookahead
NOINL bool build_beam(int* opi, int BW, double alpha, double cost_w, double sr_w, double urg_w, double tcap) {
  struct BN { Bits used; u64 h; i64 ctx; double sc, est; int last, par; };
  static Bits must[MAXN + 2];
  for (int k = 1; k <= N + 1; ++k) must[k].reset();
  for (int i = 0; i < N; ++i) must[R[i]].set(i);
  vector<vector<int>> pnd(N + 2), ppr(N + 2);
  vector<BN> cur(1); cur[0].used.reset(); cur[0].h = 0; cur[0].ctx = L0; cur[0].sc = cur[0].est = 0; cur[0].last = N; cur[0].par = -1;
  vector<BN> nxt; nxt.reserve(BW * 10);
  vector<pair<double, int>> ext; ext.reserve(N);
  for (int k = 1; k <= N; ++k) {
    if ((k & 15) == 0 && elapsed_sec() > tcap) return false;
    nxt.clear(); pnd[k - 1].resize(cur.size()); ppr[k - 1].resize(cur.size());
    for (int bi = 0; bi < (int)cur.size(); ++bi) {
      const auto& bn = cur[bi]; pnd[k - 1][bi] = bn.last; ppr[k - 1][bi] = bn.par;
      int forced = -1, fcnt = 0;
      for (int wi = 0; wi < NW; ++wi) if (u64 fm = must[k].w[wi] & ~bn.used.w[wi]) { fcnt += __builtin_popcountll(fm); forced = (wi << 6) | __builtin_ctzll(fm); }
      if (fcnt > 1) continue;
      if (fcnt == 1) {
        if (L[forced] > k || !anc[forced].sub(bn.used, NW)) continue;
        BN nn = bn; nn.used.set(forced); nn.h ^= zob[forced]; nn.last = forced; nn.par = bi;
        double e = alpha * S_mat[bn.last][forced] - 2.0e-6 * R_mat[bn.last][forced] - cost_w * (double)(P[forced] * bn.ctx) * invB;
        nn.sc += e; nn.est = nn.sc; nn.ctx += O[forced]; nxt.push_back(nn); continue;
      }
      // 1-step lookahead: if >= 2 nodes have R == k+1 unplaced, must pick one of them now!
      int f2cnt = 0; Bits f2; f2.reset();
      if (k < N) for (int wi = 0; wi < NW; ++wi) if (u64 fm = must[k + 1].w[wi] & ~bn.used.w[wi]) { f2cnt += __builtin_popcountll(fm); f2.w[wi] = fm; }
      if (f2cnt > 2) continue;
      ext.clear();
      for (int u = 0; u < N; ++u) if (!bn.used.test(u) && L[u] <= k && (f2cnt < 2 || f2.test(u)) && anc[u].sub(bn.used, NW)) {
        double e = alpha * S_mat[bn.last][u] - 2.0e-6 * R_mat[bn.last][u] - cost_w * (double)(P[u] * bn.ctx) * invB;
        ext.emplace_back(-(e - sr_w * (double)sidney_rk[u] / N + urg_w / max(1, R[u] - k + 1)), u);
      }
      int tk = min(8, (int)ext.size()); if (!tk) continue;
      nth_element(ext.begin(), ext.begin() + tk, ext.end());
      for (int t = 0; t < tk; ++t) {
        int u = ext[t].second; BN nn = bn; nn.used.set(u); nn.h ^= zob[u]; nn.last = u; nn.par = bi;
        double e = alpha * S_mat[bn.last][u] - 2.0e-6 * R_mat[bn.last][u] - cost_w * (double)(P[u] * bn.ctx) * invB;
        nn.sc += e; nn.est = bn.sc - ext[t].first; nn.ctx += O[u]; nxt.push_back(nn);
      }
    }
    if (nxt.empty()) return false;
    vector<pair<double, int>> ord; ord.reserve(nxt.size());
    for (int i = 0; i < (int)nxt.size(); ++i) ord.emplace_back(-nxt[i].est, i);
    sort(ord.begin(), ord.end());
    cur.clear(); static u64 sh_arr[2048]; int sh = 0;
    for (auto [nv, idx] : ord) {
      (void)nv; const auto& nn = nxt[idx];
      u64 key = nn.h ^ (zob[nn.last] * 1315423911ULL);
      bool dup = false; for (int i = 0; i < sh; ++i) if (sh_arr[i] == key) { dup = true; break; }
      if (dup) continue;
      if (sh < 2048) sh_arr[sh++] = key;
      cur.push_back(nn); if ((int)cur.size() >= BW) break;
    }
  }
  int best_i = -1; long double best_p = -1.0L; i64 best_c = 1LL << 62;
  static int tpi[MAXN + 2]; tpi[0] = tpi[N + 1] = N;
  for (int bi = 0; bi < (int)cur.size(); ++bi) {
    tpi[N] = cur[bi].last; int p = cur[bi].par;
    for (int k = N - 1; k >= 1; --k) { tpi[k] = pnd[k][p]; p = ppr[k][p]; }
    i64 g, e, c; bool ok; eval_orig(tpi, g, e, c, ok);
    if (!ok) continue;
    if (c <= B) { long double pts = compute_pts(g, e, c); if (best_i < 0 || pts > best_p) { best_p = pts; best_i = bi; memcpy(opi, tpi, sizeof(int) * (N + 2)); } }
    else if (best_i < 0 && c < best_c) { best_c = c; best_i = -2; memcpy(opi, tpi, sizeof(int) * (N + 2)); }
  }
  return best_i != -1;
}

// Supernode exact bitmask DP on W <= 13 contiguous segments partitioning [a, b]
NOINL bool supernode_dp_range(State& st, const vector<pair<int, int>>& segs, double alpha, double mu,
                        bool pure_cost, bool allow_ob, bool& hit_ob, bool& was_id) {
  hit_ob = false; was_id = false;
  int W = (int)segs.size(); if (W < 2 || W > 13) return false;
  int a = segs.front().first, b = segs.back().second, la = st.pi[a - 1], ra = st.pi[b + 1];
  int len[14], hd[14], tl[14], sl[14], sr[14], am[14]; i64 sO[14], sP[14]; Bits sn[14], sa[14];
  for (int i = 0; i < W; ++i) {
    int x = segs[i].first, y = segs[i].second;
    len[i] = y - x + 1; hd[i] = st.pi[x]; tl[i] = st.pi[y];
    sO[i] = st.pO[y] - st.pO[x - 1]; sP[i] = st.pP[y] - st.pP[x - 1];
    int l0 = 1, r0 = N; sn[i].reset(); sa[i].reset();
    for (int t = 0; t < len[i]; ++t) { int u = st.pi[x + t]; l0 = max(l0, L[u] - t); r0 = min(r0, R[u] - t); sn[i].set(u); sa[i].orw(anc[u], NW); }
    sl[i] = l0; sr[i] = r0;
  }
  for (int i = 0; i < W; ++i) { int m = 0; for (int j = 0; j < i; ++j) if (sn[j].hit(sa[i], NW)) m |= 1 << j; am[i] = m; }
  double ew[14][14], ewl[14], ewr[14];
  if (pure_cost) { memset(ew, 0, sizeof(ew)); memset(ewl, 0, sizeof(ewl)); memset(ewr, 0, sizeof(ewr)); }
  else for (int i = 0; i < W; ++i) {
    ewl[i] = alpha * S_mat[la][hd[i]] - 2.0e-6 * R_mat[la][hd[i]];
    ewr[i] = alpha * S_mat[tl[i]][ra] - 2.0e-6 * R_mat[tl[i]][ra];
    for (int j = 0; j < W; ++j) ew[i][j] = (i == j) ? -1e18 : (alpha * S_mat[tl[i]][hd[j]] - 2.0e-6 * R_mat[tl[i]][hd[j]]);
  }
  const int S = 1 << W; const double NINF = -1e30;
  static double dp[(1 << 13) * 13]; static uint8_t par[(1 << 13) * 13]; static int mL[1 << 13]; static i64 mO[1 << 13];
  for (int i = 0; i < S * W; ++i) dp[i] = NINF;
  mL[0] = 0; mO[0] = 0;
  for (int m = 1; m < S; ++m) { int l = m & -m, i = __builtin_ctz(l); mL[m] = mL[m ^ l] + len[i]; mO[m] = mO[m ^ l] + sO[i]; }
  for (int i = 0; i < W; ++i) if (!am[i] && a >= sl[i] && a <= sr[i]) dp[(1 << i) * W + i] = ewl[i];
  for (int m = 1; m < S - 1; ++m) {
    int sp = a + mL[m], rem = (S - 1) ^ m; bool dead = false;
    for (int x = rem; x; x &= x - 1) if (sp > sr[__builtin_ctz(x)]) { dead = true; break; }
    if (dead) continue;
    const double* row = &dp[m * W]; int act[14], ac = 0;
    for (int x = m; x; x &= x - 1) { int l = __builtin_ctz(x); if (row[l] > NINF * 0.5) act[ac++] = l; }
    if (!ac) continue;
    i64 mo = mO[m];
    for (int x = rem; x; x &= x - 1) {
      int nx = __builtin_ctz(x);
      if (sp < sl[nx] || sp > sr[nx] || (m & am[nx]) != am[nx]) continue;
      double cp = -mu * (double)mo * (double)sP[nx], bv = NINF; int bl = -1;
      for (int t = 0; t < ac; ++t) { int l = act[t]; double v = row[l] + ew[l][nx]; if (v > bv) { bv = v; bl = l; } }
      if (bl >= 0) { int idx = (m | (1 << nx)) * W + nx; double nv = bv + cp; if (nv > dp[idx]) { dp[idx] = nv; par[idx] = (uint8_t)bl; } }
    }
  }
  int full = S - 1, last = -1; double bv = NINF;
  for (int i = 0; i < W; ++i) if (dp[full * W + i] > NINF * 0.5) { double v = dp[full * W + i] + ewr[i]; if (v > bv) { bv = v; last = i; } }
  if (last < 0) return false;
  int ord[14]; bool same = true;
  for (int t = W - 1, cur = full; t >= 0; --t) { ord[t] = last; if (last != t) same = false; int pr = par[cur * W + last]; cur ^= 1 << last; last = pr; }
  if (same) { was_id = true; return false; }
  static int ns[MAXN + 2]; int p = 0;
  i64 og = S_mat[la][hd[0]] + S_mat[tl[W - 1]][ra], oe = R_mat[la][hd[0]] + R_mat[tl[W - 1]][ra], oc = 0, ro = 0;
  for (int i = 0; i < W; ++i) { oc += ro * sP[i]; ro += sO[i]; if (i + 1 < W) { og += S_mat[tl[i]][hd[i + 1]]; oe += R_mat[tl[i]][hd[i + 1]]; } }
  i64 ng = S_mat[la][hd[ord[0]]] + S_mat[tl[ord[W - 1]]][ra], ne = R_mat[la][hd[ord[0]]] + R_mat[tl[ord[W - 1]]][ra], nc = 0; ro = 0;
  for (int t = 0; t < W; ++t) {
    int i = ord[t]; nc += ro * sP[i]; ro += sO[i];
    if (t + 1 < W) { ng += S_mat[tl[i]][hd[ord[t + 1]]]; ne += R_mat[tl[i]][hd[ord[t + 1]]]; }
    for (int k = segs[i].first; k <= segs[i].second; ++k) ns[p++] = st.pi[k];
  }
  i64 fg = st.G + ng - og, fe = st.E + ne - oe, fc = st.cost + nc - oc;
  if (fc > B) hit_ob = true;
  bool acc = pure_cost ? (fc < st.cost) : (fc <= B ? (st.cost > B || better_val(fg, fe, fc, st.G, st.E, st.cost)) : (allow_ob && st.cost > B && fc < st.cost));
  if (!acc) return false;
  memcpy(st.pi + a, ns, sizeof(int) * p); st.G = fg; st.E = fe; st.cost = fc; st.rebuild_from(a);
  if (fc <= B) try_best(st.pi, fg, fe, fc);
  return true;
}

NOINL bool supernode_dp_smart(State& st, const vector<pair<int, int>>& segs, double alpha, bool pure_cost) {
  bool ob = false, id = false;
  if (pure_cost) return supernode_dp_range(st, segs, 0.0, invB, true, true, ob, id);
  if (supernode_dp_range(st, segs, alpha, invB, false, false, ob, id)) return true;
  if (id || !ob) return false;
  double ms[] = {2.0, 5.0, 15.0, 50.0, 200.0};
  for (double m : ms) {
    bool ob2 = false, id2 = false;
    if (supernode_dp_range(st, segs, alpha, invB * m, false, false, ob2, id2)) return true;
    if (id2 || !ob2) break;
  }
  return false;
}

// Reversible supernode DP (W <= 9)
NOINL bool rev_supernode_dp(State& st, const vector<pair<int, int>>& segs, double alpha, double mu) {
  int W = (int)segs.size(); if (W < 2 || W > 9) return false;
  int a = segs.front().first, b = segs.back().second, la = st.pi[a - 1], ra = st.pi[b + 1];
  int len[10], en[10][2], ex[10][2], sl[10][2], sr[10][2], am[10]; bool cr[10];
  i64 sO[10], sP[10]; double irw[10]; Bits sn[10], sa[10];
  for (int i = 0; i < W; ++i) {
    int x = segs[i].first, y = segs[i].second; len[i] = y - x + 1;
    en[i][0] = st.pi[x]; ex[i][0] = st.pi[y]; en[i][1] = st.pi[y]; ex[i][1] = st.pi[x];
    sO[i] = st.pO[y] - st.pO[x - 1]; sP[i] = st.pP[y] - st.pP[x - 1];
    int l0 = 1, r0 = N, l1 = 1, r1 = N; sn[i].reset(); sa[i].reset();
    for (int t = 0; t < len[i]; ++t) {
      int u = st.pi[x + t], ur = st.pi[y - t];
      l0 = max(l0, L[u] - t); r0 = min(r0, R[u] - t); l1 = max(l1, L[ur] - t); r1 = min(r1, R[ur] - t);
      sn[i].set(u); sa[i].orw(anc[u], NW);
    }
    sl[i][0] = l0; sr[i][0] = r0; sl[i][1] = l1; sr[i][1] = r1;
    cr[i] = len[i] > 1 && l1 <= r1 && !sn[i].hit(sa[i], NW);
    if (cr[i]) { i64 dg, de, dc; st.rev_int(x, y, dg, de, dc); irw[i] = alpha * dg - 2.0e-6 * de - mu * (double)dc; } else irw[i] = -1e30;
  }
  for (int i = 0; i < W; ++i) { int m = 0; for (int j = 0; j < i; ++j) if (sn[j].hit(sa[i], NW)) m |= 1 << j; am[i] = m; }
  const int S = 1 << W, D = W * 2; const double NINF = -1e30;
  static double dp[(1 << 9) * 18]; static uint8_t par[(1 << 9) * 18]; static int mL[1 << 9]; static i64 mO[1 << 9];
  for (int i = 0; i < S * D; ++i) dp[i] = NINF;
  mL[0] = 0; mO[0] = 0;
  for (int m = 1; m < S; ++m) { int l = m & -m, i = __builtin_ctz(l); mL[m] = mL[m ^ l] + len[i]; mO[m] = mO[m ^ l] + sO[i]; }
  for (int i = 0; i < W; ++i) if (!am[i]) for (int d = 0; d < 2; ++d) if ((!d || cr[i]) && a >= sl[i][d] && a <= sr[i][d])
    dp[(1 << i) * D + i * 2 + d] = alpha * S_mat[la][en[i][d]] - 2.0e-6 * R_mat[la][en[i][d]] + (d ? irw[i] : 0.0);
  for (int m = 1; m < S - 1; ++m) {
    int sp = a + mL[m], rem = (S - 1) ^ m; const double* row = &dp[m * D]; int act[18], ac = 0;
    for (int x = m; x; x &= x - 1) { int i = __builtin_ctz(x); if (row[i * 2] > NINF * 0.5) act[ac++] = i * 2; if (row[i * 2 + 1] > NINF * 0.5) act[ac++] = i * 2 + 1; }
    if (!ac) continue;
    i64 mo = mO[m];
    for (int x = rem; x; x &= x - 1) {
      int nx = __builtin_ctz(x); if ((m & am[nx]) != am[nx]) continue;
      double cp = -mu * (double)mo * (double)sP[nx];
      for (int d = 0; d < 2; ++d) if ((!d || cr[nx]) && sp >= sl[nx][d] && sp <= sr[nx][d]) {
        int e2 = en[nx][d]; double bv = NINF; int bl = -1;
        for (int t = 0; t < ac; ++t) { int li = act[t], e1 = ex[li >> 1][li & 1]; double v = row[li] + alpha * S_mat[e1][e2] - 2.0e-6 * R_mat[e1][e2]; if (v > bv) { bv = v; bl = li; } }
        if (bl >= 0) { int idx = (m | (1 << nx)) * D + nx * 2 + d; double nv = bv + cp + (d ? irw[nx] : 0.0); if (nv > dp[idx]) { dp[idx] = nv; par[idx] = (uint8_t)bl; } }
      }
    }
  }
  int full = S - 1, last = -1; double bv = NINF;
  for (int li = 0; li < D; ++li) if (dp[full * D + li] > NINF * 0.5) {
    int e1 = ex[li >> 1][li & 1]; double v = dp[full * D + li] + alpha * S_mat[e1][ra] - 2.0e-6 * R_mat[e1][ra];
    if (v > bv) { bv = v; last = li; }
  }
  if (last < 0) return false;
  int ord[10], dir[10]; bool same = true;
  for (int t = W - 1, cur = full; t >= 0; --t) { ord[t] = last >> 1; dir[t] = last & 1; if (ord[t] != t || dir[t]) same = false; int pr = par[cur * D + last]; cur ^= 1 << ord[t]; last = pr; }
  if (same) return false;
  static int cpi[MAXN + 2]; memcpy(cpi, st.pi, sizeof(int) * (N + 2)); int p = a;
  for (int t = 0; t < W; ++t) { int x = segs[ord[t]].first, y = segs[ord[t]].second; if (!dir[t]) for (int k = x; k <= y; ++k) cpi[p++] = st.pi[k]; else for (int k = y; k >= x; --k) cpi[p++] = st.pi[k]; }
  i64 ng, ne, nc; bool ok;
  if (!eval_orig(cpi, ng, ne, nc, ok)) return false;
  if (st.cost <= B && !better_val(ng, ne, nc, st.G, st.E, st.cost)) return false;
  st.init(cpi); try_best(st.pi, ng, ne, nc); return true;
}

NOINL vector<pair<int, int>> split_from_cuts(int a, int b, vector<int> pts) {
  sort(pts.begin(), pts.end()); pts.erase(unique(pts.begin(), pts.end()), pts.end());
  vector<pair<int, int>> segs; int c = a;
  for (int x : pts) if (x >= c && x < b) { segs.emplace_back(c, x); c = x + 1; }
  segs.emplace_back(c, b); return segs;
}

NOINL vector<pair<int, int>> split_worst(const State& st, int a, int b, int W, double alpha, bool pc, Rng& rng, int mode) {
  int len = b - a + 1; W = min(W, len);
  vector<pair<double, int>> cuts; cuts.reserve(len - 1);
  for (int k = a; k < b; ++k) {
    int u = st.pi[k], v = st.pi[k + 1];
    double s = pc ? 0.0 : (alpha * S_mat[u][v] - 2.0e-6 * R_mat[u][v]);
    if (mode != 0 && O[u] * P[v] > O[v] * P[u]) s -= (double)(O[u] * P[v] - O[v] * P[u]) * invB * 20.0;
    if (mode == 2) s += rng.r01() * max(1e-4, top_edge_gain * 0.6);
    cuts.emplace_back(s, k);
  }
  vector<int> pts;
  if (mode == 3 && (int)cuts.size() > W - 1) {
    int pool = min((int)cuts.size(), 3 * (W - 1));
    nth_element(cuts.begin(), cuts.begin() + pool, cuts.end());
    for (int i = 0; i < pool; ++i) swap(cuts[i], cuts[rng.rr(i, pool - 1)]);
    for (int i = 0; i < W - 1; ++i) pts.push_back(cuts[i].second);
  } else {
    nth_element(cuts.begin(), cuts.begin() + (W - 1), cuts.end());
    for (int i = 0; i < W - 1; ++i) pts.push_back(cuts[i].second);
  }
  return split_from_cuts(a, b, std::move(pts));
}

// Get maximal contiguous antichain strips inside st.pi (each strip [s, e] has no internal DAG edges)
NOINL vector<pair<int, int>> get_antichain_strips(const State& st) {
  vector<pair<int, int>> res;
  int s = 1;
  while (s <= N) {
    Bits d; d.reset(); int e = s;
    while (e <= N) {
      int u = st.pi[e];
      if (d.test(u) || is_pinned[u]) break;
      d.orw(desc_[u], NW); ++e;
    }
    if (e - 1 >= s + 1) res.emplace_back(s, e - 1);
    s = (e == s) ? s + 1 : e;
  }
  return res;
}

// Independent-set Hungarian (with cycle-by-cycle greedy fallback when full sigma overshoots B!)
NOINL bool hungarian_indep(State& st, const vector<int>& starts, int blen, double alpha, double mu, bool pc, double mix, double tcap) {
  vector<int> pl; pl.reserve(starts.size());
  Bits uad, un; uad.reset(); un.reset();
  static bool fr[MAXN + 2]; memset(fr, 0, sizeof(bool) * (N + 2));
  for (int s : starts) {
    if (s < 1 || s + blen - 1 > N || fr[s - 1] || fr[s + blen]) continue;
    bool bad = false;
    for (int t = 0; t < blen; ++t) { int u = st.pi[s + t]; if (fr[s + t] || is_pinned[u] || uad.test(u)) { bad = true; break; } }
    if (bad) continue;
    Bits bn, bd; bn.reset(); bd.reset();
    for (int t = 0; t < blen; ++t) { int u = st.pi[s + t]; bn.set(u); bd.orw(anc[u], NW); bd.orw(desc_[u], NW); }
    if (bd.hit(un, NW)) continue;
    pl.push_back(s); un.orw(bn, NW); uad.orw(bd, NW);
    for (int t = 0; t < blen; ++t) fr[s + t] = true;
  }
  int k = (int)pl.size(); if (k < 2) return false;
  sort(pl.begin(), pl.end());
  static i64 fO[MAXN + 2], fPs[MAXN + 2]; fO[0] = 0; fPs[N + 1] = 0;
  for (int p = 1; p <= N; ++p) fO[p] = fO[p - 1] + (fr[p] ? 0 : O[st.pi[p]]);
  for (int p = N; p >= 1; --p) fPs[p] = fPs[p + 1] + (fr[p] ? 0 : P[st.pi[p]]);
  vector<i64> bO(k), bP(k), uOp(k + 1, 0), uPs(k + 1, 0);
  vector<int> bH(k), bT(k), bL(k), bR(k);
  for (int i = 0; i < k; ++i) {
    int s = pl[i], e = s + blen - 1;
    bO[i] = st.pO[e] - st.pO[s - 1]; bP[i] = st.pP[e] - st.pP[s - 1]; bH[i] = st.pi[s]; bT[i] = st.pi[e];
    int le = 1, re = N - blen + 1;
    for (int t = 0; t < blen; ++t) {
      int u = st.pi[s + t]; le = max(le, L[u] - t); re = min(re, R[u] - t);
      for (int w : tin[u]) if (st.pos[w] < s) le = max(le, st.pos[w] + 1 - t);
      for (int w : tout[u]) if (st.pos[w] > e) re = min(re, st.pos[w] - 1 - t);
    }
    bL[i] = le; bR[i] = re;
  }
  for (int i = 0; i < k; ++i) uOp[i + 1] = uOp[i] + bO[i];
  for (int i = k - 1; i >= 0; --i) uPs[i] = uPs[i + 1] + bP[i];
  vector<double> mat((size_t)k * k, 1e18);
  for (int i = 0; i < k; ++i) for (int j = 0; j < k; ++j) {
    int sj = pl[j], ej = sj + blen - 1; if (sj < bL[i] || sj > bR[i]) continue;
    double sc = pc ? 0.0 : (alpha * (S_mat[st.pi[sj - 1]][bH[i]] + S_mat[bT[i]][st.pi[ej + 1]])
                          - 2.0e-6 * (R_mat[st.pi[sj - 1]][bH[i]] + R_mat[bT[i]][st.pi[ej + 1]]));
    double ob = (double)fO[sj - 1] + mix * (double)(uOp[j] - (i < j ? bO[i] : 0));
    double pa = (double)fPs[ej + 1] + mix * (double)(uPs[j + 1] - (i > j ? bP[i] : 0));
    mat[(size_t)i * k + j] = -(sc - mu * ((double)bP[i] * ob + (double)bO[i] * pa));
  }
  vector<int> as; if (!hungarian_rect(k, k, mat, as, tcap)) return false;
  bool same = true; for (int i = 0; i < k; ++i) if (as[i] != i) { same = false; break; }
  if (same) return false;
  static int cpi[MAXN + 2]; memcpy(cpi, st.pi, sizeof(int) * (N + 2));
  for (int i = 0; i < k; ++i) for (int t = 0; t < blen; ++t) cpi[pl[as[i]] + t] = st.pi[pl[i] + t];
  i64 ng, ne, nc; bool ok; eval_orig(cpi, ng, ne, nc, ok);
  if (ok && (pc ? (nc < st.cost) : (nc <= B && (st.cost > B || better_val(ng, ne, nc, st.G, st.E, st.cost))))) {
    st.init(cpi); if (nc <= B) try_best(st.pi, ng, ne, nc); return true;
  }
  // Cycle-by-cycle greedy fallback when full permutation overshot B or cross-cost hurt!
  vector<char> vis(k, 0);
  vector<vector<int>> cycs; vector<pair<double, int>> cord;
  for (int i = 0; i < k; ++i) if (!vis[i] && as[i] != i) {
    vector<int> c; double gain = 0;
    for (int x = i; !vis[x]; x = as[x]) { vis[x] = 1; c.push_back(x); gain += mat[(size_t)x * k + x] - mat[(size_t)x * k + as[x]]; }
    if (c.size() >= 2 && gain > 1e-12) { cord.emplace_back(-gain, (int)cycs.size()); cycs.push_back(std::move(c)); }
  }
  if (cycs.size() <= 1) return false;
  sort(cord.begin(), cord.end());
  bool any = false;
  for (auto [ngn, ci] : cord) {
    (void)ngn; const auto& cyc = cycs[ci];
    memcpy(cpi, st.pi, sizeof(int) * (N + 2));
    for (int x : cyc) for (int t = 0; t < blen; ++t) cpi[pl[as[x]] + t] = st.pi[pl[x] + t];
    eval_orig(cpi, ng, ne, nc, ok);
    if (ok && (pc ? (nc < st.cost) : (nc <= B && (st.cost > B || better_val(ng, ne, nc, st.G, st.E, st.cost))))) {
      st.init(cpi); if (nc <= B) try_best(st.pi, ng, ne, nc); any = true;
    }
  }
  return any;
}

// WEAPON A: Rectangular Gap-Insertion Hungarian!
// Extracts k pairwise non-adjacent, DAG-incomparable blocks (singletons OR unequal-length chains!)
// and simultaneously assigns them to k distinct gaps among the (m + 1) gaps of the remaining backbone!
NOINL bool hungarian_gap_insert(State& st, const vector<pair<int, int>>& raw_blks, double alpha, double mu, bool pc, double mix, double tcap) {
  static bool fr[MAXN + 2]; memset(fr, 0, sizeof(bool) * (N + 2));
  vector<pair<int, int>> blks; blks.reserve(raw_blks.size());
  Bits uad, un; uad.reset(); un.reset();
  int rem_sum = 0;
  for (auto [s, e] : raw_blks) {
    if ((int)blks.size() >= 130) break;
    if (s < 1 || e > N || s > e || fr[s - 1] || fr[e + 1]) continue;
    int len = e - s + 1;
    if ((int)blks.size() + 1 > N - (rem_sum + len) + 1) continue; // keep k <= m + 1
    bool bad = false;
    for (int p = s; p <= e; ++p) { int u = st.pi[p]; if (fr[p] || is_pinned[u] || uad.test(u)) { bad = true; break; } }
    if (bad) continue;
    Bits bn, bd; bn.reset(); bd.reset();
    for (int p = s; p <= e; ++p) { int u = st.pi[p]; bn.set(u); bd.orw(anc[u], NW); bd.orw(desc_[u], NW); }
    if (bd.hit(un, NW)) continue;
    blks.emplace_back(s, e); un.orw(bn, NW); uad.orw(bd, NW); rem_sum += len;
    for (int p = s; p <= e; ++p) fr[p] = true;
  }
  int k = (int)blks.size(); if (k < 2) return false;
  sort(blks.begin(), blks.end());
  vector<int> seq; seq.reserve(N - rem_sum);
  static int sidx[MAXN + 1];
  for (int p = 1; p <= N; ++p) if (!fr[p]) { sidx[st.pi[p]] = (int)seq.size(); seq.push_back(st.pi[p]); }
  int m = (int)seq.size(), ngaps = m + 1;
  if (k > ngaps) return false;
  // Note: if any pinned anchor exists, only allow if all blocks sit inside ONE inter-anchor span
  if (has_pinned) {
    for (int p = blks.front().first; p <= blks.back().second; ++p) if (is_pinned[st.pi[p]]) return false;
  }
  vector<int> orig_g(k), bLen(k), bH(k), bT(k), bLg(k), bRg(k);
  vector<i64> bO(k), bP(k);
  {
    int bi = 0, gi = 0;
    for (int p = 1; p <= N; ++p) {
      if (bi < k && p == blks[bi].first) { orig_g[bi] = gi; ++bi; }
      if (!fr[p]) ++gi;
    }
  }
  int min_pin_g = 0, max_pin_g = m;
  if (has_pinned) {
    for (int g = orig_g[0] - 1; g >= 0; --g) if (is_pinned[seq[g]]) { min_pin_g = g + 1; break; }
    for (int g = orig_g.back(); g < m; ++g) if (is_pinned[seq[g]]) { max_pin_g = g; break; }
  }
  for (int i = 0; i < k; ++i) {
    auto [s, e] = blks[i]; bLen[i] = e - s + 1; bH[i] = st.pi[s]; bT[i] = st.pi[e];
    bO[i] = st.pO[e] - st.pO[s - 1]; bP[i] = st.pP[e] - st.pP[s - 1];
    int lg = min_pin_g, rg = max_pin_g;
    for (int p = s; p <= e; ++p) {
      int u = st.pi[p];
      for (int w : tin[u]) if (st.pos[w] < s) lg = max(lg, sidx[w] + 1);
      for (int w : tout[u]) if (st.pos[w] > e) rg = min(rg, sidx[w]);
    }
    bLg[i] = lg; bRg[i] = rg;
  }
  vector<i64> sOp(ngaps, 0), sPs(ngaps, 0), uOb(ngaps, 0), uPa(ngaps, 0);
  for (int i = 0; i < m; ++i) sOp[i + 1] = sOp[i] + O[seq[i]];
  for (int i = m - 1; i >= 0; --i) sPs[i] = sPs[i + 1] + P[seq[i]];
  vector<int> at_og(ngaps, -1);
  for (int i = 0; i < k; ++i) at_og[orig_g[i]] = i;
  for (int g = 0; g < m; ++g) uOb[g + 1] = uOb[g] + (at_og[g] >= 0 ? bO[at_og[g]] : 0);
  for (int g = m; g >= 1; --g) uPa[g - 1] = uPa[g] + (at_og[g] >= 0 ? bP[at_og[g]] : 0);
  vector<int> approx_p(ngaps);
  {
    int acc = 0;
    for (int g = 0; g < ngaps; ++g) { approx_p[g] = g + 1 + acc; if (at_og[g] >= 0) acc += bLen[at_og[g]]; }
  }
  // Compress columns if pinned restricts range
  int g_lo = min_pin_g, g_hi = max_pin_g, nc = g_hi - g_lo + 1;
  if (nc < k) return false;
  vector<double> mat((size_t)k * nc, 1e18);
  int pad = min(rem_sum, 10);
  for (int i = 0; i < k; ++i) {
    auto [s, e] = blks[i];
    for (int g = bLg[i]; g <= bRg[i]; ++g) {
      if (!no_constraints && g != orig_g[i]) {
        bool okw = true;
        int ap = approx_p[g];
        for (int t = 0; t < bLen[i]; ++t) {
          int u = st.pi[s + t];
          if (ap + t + pad < L[u] || ap + t - pad > R[u]) { okw = false; break; }
        }
        if (!okw) continue;
      }
      int pl = (g > 0) ? seq[g - 1] : N, pr = (g < m) ? seq[g] : N;
      double sc = pc ? 0.0 : (alpha * (S_mat[pl][bH[i]] + S_mat[bT[i]][pr] - S_mat[pl][pr])
                            - 2.0e-6 * (R_mat[pl][bH[i]] + R_mat[bT[i]][pr] - R_mat[pl][pr]));
      double ob = (double)sOp[g] + mix * (double)(uOb[g] - (orig_g[i] < g ? bO[i] : 0));
      double pa = (double)sPs[g] + mix * (double)(uPa[g] - (orig_g[i] > g ? bP[i] : 0));
      mat[(size_t)i * nc + (g - g_lo)] = -(sc - mu * ((double)bP[i] * ob + (double)bO[i] * pa));
    }
  }
  vector<int> as; if (!hungarian_rect(k, nc, mat, as, tcap)) return false;
  bool same = true; for (int i = 0; i < k; ++i) if (as[i] + g_lo != orig_g[i]) { same = false; break; }
  if (same) return false;
  vector<int> ins_at(ngaps, -1);
  for (int i = 0; i < k; ++i) ins_at[as[i] + g_lo] = i;
  static int cpi[MAXN + 2]; cpi[0] = cpi[N + 1] = N; int p = 1;
  for (int g = 0; g < ngaps; ++g) {
    if (ins_at[g] >= 0) { auto [s, e] = blks[ins_at[g]]; for (int x = s; x <= e; ++x) cpi[p++] = st.pi[x]; }
    if (g < m) cpi[p++] = seq[g];
  }
  if (p != N + 1) return false;
  i64 ng, ne, ncst; bool ok; eval_orig(cpi, ng, ne, ncst, ok);
  if (!ok) return false;
  bool acc = pc ? (ncst < st.cost) : (ncst <= B && (st.cost > B || better_val(ng, ne, ncst, st.G, st.E, st.cost)));
  if (!acc) return false;
  st.init(cpi); if (ncst <= B) try_best(st.pi, ng, ne, ncst); return true;
}

// Band AP LNS on a contiguous slice [a, b] (must be an internal antichain with no pinned nodes!)
NOINL bool band_ap_slice(State& st, int a, int b, double alpha, double mu_mc, double tcap) {
  int m = b - a + 1; if (m < 8 || m > 180 || elapsed_sec() >= tcap) return false;
  if (!no_constraints) {
    for (int k = a; k <= b; ++k) if (L[st.pi[k]] > a || R[st.pi[k]] < b) return false;
    Bits d; d.reset();
    for (int k = a; k <= b; ++k) { int u = st.pi[k]; if (d.test(u)) return false; d.orw(desc_[u], NW); }
  }
  vector<int> nd(st.pi + a, st.pi + b + 1), sp;
  if (!build_ap_path(nd, alpha, mu_mc, 0.0, 0.0, true, sp, tcap, st.pi[a - 1], st.pi[b + 1])) return false;
  static int cpi[MAXN + 2]; memcpy(cpi, st.pi, sizeof(int) * (N + 2));
  for (int i = 0; i < m; ++i) cpi[a + i] = sp[i];
  i64 ng, ne, nc; bool ok;
  if (!eval_orig(cpi, ng, ne, nc, ok)) return false;
  if (st.cost <= B && !better_val(ng, ne, nc, st.G, st.E, st.cost)) return false;
  st.init(cpi); try_best(st.pi, ng, ne, nc); return true;
}

NOINL bool dag_closure_move(State& st, int a, int c, bool pc, bool aob, double pm) {
  if (a == c) return false;
  int lo = min(a, c), hi = max(a, c), u = st.pi[a];
  static int sub[MAXN + 2], xb[MAXN], yb[MAXN]; int xc = 0, yc = 0, p = 0;
  if (c < a) {
    for (int k = c; k < a; ++k) (anc[u].test(st.pi[k]) ? xb[xc++] : yb[yc++]) = st.pi[k];
    xb[xc++] = u; if (!yc) return false;
    for (int i = 0; i < xc; ++i) sub[p++] = xb[i];
    for (int i = 0; i < yc; ++i) sub[p++] = yb[i];
  } else {
    xb[xc++] = u;
    for (int k = a + 1; k <= c; ++k) (desc_[u].test(st.pi[k]) ? xb[xc++] : yb[yc++]) = st.pi[k];
    if (!yc) return false;
    for (int i = 0; i < yc; ++i) sub[p++] = yb[i];
    for (int i = 0; i < xc; ++i) sub[p++] = xb[i];
  }
  for (int i = 0; i < p; ++i) if (lo + i < L[sub[i]] || lo + i > R[sub[i]]) return false;
  i64 dg = S_mat[st.pi[lo - 1]][sub[0]] + S_mat[sub[p - 1]][st.pi[hi + 1]] - S_mat[st.pi[lo - 1]][st.pi[lo]] - S_mat[st.pi[hi]][st.pi[hi + 1]];
  i64 de = R_mat[st.pi[lo - 1]][sub[0]] + R_mat[sub[p - 1]][st.pi[hi + 1]] - R_mat[st.pi[lo - 1]][st.pi[lo]] - R_mat[st.pi[hi]][st.pi[hi + 1]];
  i64 oic = 0, nic = 0, ro = 0, rn = 0;
  for (int i = 0; i < p; ++i) {
    int uo = st.pi[lo + i], un = sub[i];
    oic += ro * P[uo]; ro += O[uo]; nic += rn * P[un]; rn += O[un];
    if (i + 1 < p) { dg += S_mat[un][sub[i + 1]] - S_mat[uo][st.pi[lo + i + 1]]; de += R_mat[un][sub[i + 1]] - R_mat[uo][st.pi[lo + i + 1]]; }
  }
  i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + nic - oic;
  bool acc = pc ? (nc < st.cost) : (nc <= B ? (st.cost > B || better_val(ng, ne, nc, st.G, st.E, st.cost)) :
    (aob && fast_obj(ng, ne, nc) - pm * (double)(nc - B) * invB > fast_obj(st.G, st.E, st.cost) - pm * max(0.0, (double)(st.cost - B) * invB) + 1e-12));
  if (!acc) return false;
  memcpy(st.pi + lo, sub, sizeof(int) * p); st.G = ng; st.E = ne; st.cost = nc; st.rebuild_from(lo);
  if (nc <= B) try_best(st.pi, ng, ne, nc); return true;
}

// Get worst edge cut positions k in [1..N-1] sorted worst-first
NOINL vector<int> get_worst_cuts(const State& st, double alpha, int limit) {
  if (N < 2) return {};
  vector<pair<double, int>> v; v.reserve(N - 1);
  for (int k = 1; k < N; ++k) v.emplace_back(alpha * S_mat[st.pi[k]][st.pi[k + 1]] - 2.0e-6 * R_mat[st.pi[k]][st.pi[k + 1]], k);
  int tk = min(limit, (int)v.size());
  nth_element(v.begin(), v.begin() + tk, v.end());
  sort(v.begin(), v.begin() + tk);
  vector<int> r; r.reserve(tk); for (int i = 0; i < tk; ++i) r.push_back(v[i].second);
  return r;
}

NOINL bool try_cand_blk(State& st, double& alpha, bool do_rev, int a, int b, int c) {
  if (c < 1 || c > N || (c >= a && c <= b)) return false;
  auto fp = [&](i64 dg, i64 de, i64 dc) {
    if (st.cost + dc > B) return false;
    if (Q_s + st.G <= 0) return dg > 0 || (dg == 0 && (dc < 0 || (dc == 0 && de < 0)));
    return alpha * (double)dg - 2.0e-6 * (double)de - invB * (double)dc > 1e-13;
  };
  i64 dg, de, dc;
  if (c > b) {
    if (c > R[st.pi[b]]) return false;
    ev_shift_r(st, a, b, c, dg, de, dc);
    if (fp(dg, de, dc) && better_val(st.G + dg, st.E + de, st.cost + dc, st.G, st.E, st.cost) && st.can_shift_r(a, b, c)) {
      st.app_shift_r(a, b, c, dg, de, dc); try_best(st.pi, st.G, st.E, st.cost);
      alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2; return true;
    }
  } else {
    if (c < L[st.pi[a]]) return false;
    ev_shift_r(st, c, a - 1, b, dg, de, dc);
    if (fp(dg, de, dc) && better_val(st.G + dg, st.E + de, st.cost + dc, st.G, st.E, st.cost) && st.can_shift_l(a, b, c)) {
      st.app_shift_r(c, a - 1, b, dg, de, dc); try_best(st.pi, st.G, st.E, st.cost);
      alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2; return true;
    }
  }
  if (do_rev && b > a && (c > b ? (c <= R[st.pi[a]]) : (c >= L[st.pi[b]]))) {
    ev_rev_shift(st, a, b, c, dg, de, dc);
    if (fp(dg, de, dc) && better_val(st.G + dg, st.E + de, st.cost + dc, st.G, st.E, st.cost) && st.can_rev_shift(a, b, c)) {
      st.app_rev_shift(a, b, c, dg, de, dc); try_best(st.pi, st.G, st.E, st.cost);
      alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2; return true;
    }
  }
  return false;
}

// Candidate-driven arbitrary-length ATSP 3-opt + reversible 3-opt (concavity pre-filtered!)
NOINL bool run_cand_3opt(State& st, double tcap, int K = 18) {
  if (N < 4) return false;
  bool any = false;
  double alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2;
  auto bad = get_worst_cuts(st, alpha, 16);
  bool do_rev = (sym_ratio > 0.35);
  auto try_blk = [&](int a, int b, int c) { return try_cand_blk(st, alpha, do_rev, a, b, c); };

  for (int a = 1; a < N && elapsed_sec() < tcap; ++a) {
    int x = st.pi[a];
    int lx = min(K, cand_out_cnt[x]);
    for (int i = 0; i < lx; ++i) {
      int p = st.pos[cand_out[x][i]];
      bool hit = false;
      if (p > a + 1) {
        // Block X = [a+1, p-1] (removes X so x -> v!)
        int xh = st.pi[a + 1], xt = st.pi[p - 1];
        int ly = min(K, cand_in_cnt[xh]);
        for (int j = 0; j < ly && !hit; ++j) { int q = st.pos[cand_in[xh][j]]; hit = try_blk(a + 1, p - 1, q > p - 1 ? q : q + 1); }
        int lt = min(K, cand_out_cnt[xt]);
        for (int j = 0; j < lt && !hit; ++j) { int q = st.pos[cand_out[xt][j]]; hit = try_blk(a + 1, p - 1, q < a + 1 ? q : q - 1); }
        for (int bc : bad) { if (hit) break; hit = try_blk(a + 1, p - 1, bc > p - 1 ? bc : bc + 1); }
        if (!hit) hit = try_blk(a + 1, p - 1, 1);
        if (!hit) hit = try_blk(a + 1, p - 1, N);
      } else if (p < a && i < min(K, 8)) {
        // Swap [p..q] and [q+1..a] so x=pi[a] -> v=pi[p]!
        for (int bc : bad) { if (hit) break; if (bc >= p && bc < a) hit = try_blk(p, bc, a); }
        if (!hit && p > 1) {
          int pr = st.pi[p - 1], lp = min(K, cand_out_cnt[pr]);
          for (int j = 0; j < lp && !hit; ++j) { int q = st.pos[cand_out[pr][j]] - 1; if (q >= p && q < a) hit = try_blk(p, q, a); }
        }
        if (!hit && a < N) {
          int nx = st.pi[a + 1], ln = min(K, cand_in_cnt[nx]);
          for (int j = 0; j < ln && !hit; ++j) { int q = st.pos[cand_in[nx][j]]; if (q >= p && q < a) hit = try_blk(p, q, a); }
        }
      }
      if (hit) { any = true; break; }
    }
  }
  // Exhaustive 3-opt bridge scan for the worst 18 cuts (finds exact splices even inside chains!)
  int nb_ex = min((int)bad.size(), 18);
  for (int bi = 0; bi < nb_ex && elapsed_sec() < tcap; ++bi) {
    int a = bad[bi]; if (a < 1 || a >= N) continue;
    int x = st.pi[a];
    int lx = min(8, cand_out_cnt[x]);
    for (int i = 0; i < lx; ++i) {
      int p = st.pos[cand_out[x][i]];
      bool hit = false;
      if (p > a + 1) {
        for (int c = p; c <= N && !hit; ++c) hit = try_blk(a + 1, p - 1, c);
        for (int c = 1; c <= a && !hit; ++c) hit = try_blk(a + 1, p - 1, c);
      } else if (p < a) {
        for (int q = p; q < a && !hit; ++q) hit = try_blk(p, q, a);
      }
      if (hit) { any = true; break; }
    }
  }
  for (int b = 2; b <= N && elapsed_sec() < tcap; ++b) {
    int z = st.pi[b];
    int lz = min(K, cand_in_cnt[z]);
    for (int i = 0; i < lz; ++i) {
      int p = st.pos[cand_in[z][i]];
      if (p >= b - 1) continue;
      int xh = st.pi[p + 1], xt = st.pi[b - 1];
      bool hit = false;
      int lh = min(K, cand_in_cnt[xh]);
      for (int j = 0; j < lh && !hit; ++j) { int q = st.pos[cand_in[xh][j]]; hit = try_blk(p + 1, b - 1, q > b - 1 ? q : q + 1); }
      int lt = min(K, cand_out_cnt[xt]);
      for (int j = 0; j < lt && !hit; ++j) { int q = st.pos[cand_out[xt][j]]; hit = try_blk(p + 1, b - 1, q < p + 1 ? q : q - 1); }
      if (hit) { any = true; break; }
    }
  }
  return any;
}

// Deterministic candidate-driven 3-cycle in VND (huge win on fixed-anchor / tight-window instances!)
NOINL bool run_cyc3_vnd(State& st, double tcap, int K = 14) {
  if (N < 3) return false;
  bool any = false;
  double alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2;
  for (int a = 1; a <= N && elapsed_sec() < tcap; ++a) {
    int ua = st.pi[a]; if (is_pinned[ua]) continue;
    int la = min(K, cand_in_cnt[ua]);
    for (int ia = 0; ia < la; ++ia) {
      int b = st.pos[cand_in[ua][ia]] + 1;
      if (b < 1 || b > N || b == a || b < L[ua] || b > R[ua]) continue;
      int ub = st.pi[b]; if (is_pinned[ub]) continue;
      int lb = min(K, cand_in_cnt[ub]);
      for (int ib = 0; ib < lb; ++ib) {
        int c = st.pos[cand_in[ub][ib]] + 1;
        if (c < 1 || c > N || c == a || c == b || c < L[ub] || c > R[ub]) continue;
        int uc = st.pi[c]; if (a < L[uc] || a > R[uc] || is_pinned[uc]) continue;
        int p[3] = {a, b, c}, nv[3] = {uc, ua, ub};
        if (p[0] > p[1]) { swap(p[0], p[1]); swap(nv[0], nv[1]); }
        if (p[1] > p[2]) { swap(p[1], p[2]); swap(nv[1], nv[2]); }
        if (p[0] > p[1]) { swap(p[0], p[1]); swap(nv[0], nv[1]); }
        int q0 = p[0], q1 = p[1], q2 = p[2], nx0 = nv[0], nx1 = nv[1], nx2 = nv[2];
        auto gn = [&](int i) { return i == q0 ? nx0 : (i == q1 ? nx1 : (i == q2 ? nx2 : st.pi[i])); };
        int id[6] = {q0 - 1, q0, q1 - 1, q1, q2 - 1, q2};
        int un = (int)(unique(id, id + 6) - id); i64 dg = 0, de = 0;
        for (int t = 0; t < un; ++t) { int k = id[t]; dg += S_mat[gn(k)][gn(k + 1)] - S_mat[st.pi[k]][st.pi[k + 1]]; de += R_mat[gn(k)][gn(k + 1)] - R_mat[st.pi[k]][st.pi[k + 1]]; }
        i64 o1 = st.pO[q1 - 1] - st.pO[q0], p1 = st.pP[q1 - 1] - st.pP[q0], o2 = st.pO[q2 - 1] - st.pO[q1], p2 = st.pP[q2 - 1] - st.pP[q1];
        auto c3v = [&](int y0, int y1, int y2) { return O[y0] * (p1 + p2 + P[y1] + P[y2]) + O[y1] * (p2 + P[y2]) + P[y1] * o1 + P[y2] * (o1 + o2); };
        i64 dc = c3v(nx0, nx1, nx2) - c3v(st.pi[q0], st.pi[q1], st.pi[q2]);
        if (st.cost + dc > B) continue;
        if (Q_s + st.G > 0 && alpha * (double)dg - 2.0e-6 * (double)de - invB * (double)dc <= 1e-13) continue;
        if (!better_val(st.G + dg, st.E + de, st.cost + dc, st.G, st.E, st.cost)) continue;
        bool ok = true;
        if (has_dag) {
          auto np = [&](int w) { return w == nx0 ? q0 : (w == nx1 ? q1 : (w == nx2 ? q2 : st.pos[w])); };
          for (int t = 0; t < 3 && ok; ++t) {
            for (int w : tout[nv[t]]) if (np(w) <= p[t]) { ok = false; break; }
            for (int w : tin[nv[t]]) if (ok && np(w) >= p[t]) { ok = false; break; }
          }
        }
        if (ok) {
          st.pi[q0] = nx0; st.pi[q1] = nx1; st.pi[q2] = nx2;
          st.G += dg; st.E += de; st.cost += dc; st.rebuild_from(q0);
          try_best(st.pi, st.G, st.E, st.cost);
          alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2;
          any = true; goto next_a;
        }
      }
    }
    next_a:;
  }
  return any;
}

// Fast VND with concavity pre-filter, cand_3opt, cyc3, and adaptive cooldowns
NOINL bool run_vnd(State& st, bool pc, double tcap, bool full = false) {
  bool any = false;
  double alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2;
  auto bet = [&](i64 dg, i64 de, i64 dc) -> bool {
    if (pc) return dc < 0;
    if (st.cost + dc > B) return false;
    if (st.cost > B) return true;
    if (Q_s + st.G > 0 && alpha * (double)dg - 2.0e-6 * (double)de - invB * (double)dc <= 1e-13) return false;
    return better_val(st.G + dg, st.E + de, st.cost + dc, st.G, st.E, st.cost);
  };
  for (int pass = 0; pass < 4 && elapsed_sec() < tcap; ++pass) {
    bool imp = false;
    // 1. Or-opt L=1..5 (and up to 20 when pc/full)
    int maxL = (pc || full) ? min(N - 1, 20) : min(N - 1, 6);
    for (int a = 1; a <= N && elapsed_sec() < tcap; ++a) {
      int u = st.pi[a];
      if (!pc && (w_spread > 1e-12 || top_edge_gain > 1e-9)) {
        int bc_p = -1; i64 bg = 0, be = 0, bc = 0; double bsc = -1e30;
        auto tst = [&](int c) {
          if (c < 1 || c > N || c == a || c < L[u] || c > R[u]) return;
          i64 dg, de, dc;
          if (c > a) ev_shift_r(st, a, a, c, dg, de, dc); else ev_shift_r(st, c, a - 1, a, dg, de, dc);
          if (!bet(dg, de, dc)) return;
          double sc = alpha * (double)dg - 2.0e-6 * (double)de - invB * (double)dc;
          if (sc <= bsc) return;
          if (c > a ? st.can_shift_r(a, a, c) : st.can_shift_l(a, a, c)) { bsc = sc; bc_p = c; bg = dg; be = de; bc = dc; }
        };
        for (int i = 0; i < cand_in_cnt[u]; ++i) { int p = st.pos[cand_in[u][i]]; tst(p < a ? p + 1 : p); }
        for (int i = 0; i < cand_out_cnt[u]; ++i) { int p = st.pos[cand_out[u][i]]; tst(p > a ? p - 1 : p); }
        if (bc_p > 0) {
          if (bc_p > a) st.app_shift_r(a, a, bc_p, bg, be, bc); else st.app_shift_r(bc_p, a - 1, a, bg, be, bc);
          if (st.cost <= B) { try_best(st.pi, st.G, st.E, st.cost); alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2; }
          imp = any = true; continue;
        }
      }
      for (int len = (pc || full ? 1 : 2); len <= maxL && a + len - 1 <= N; ++len) {
        int b = a + len - 1, v = st.pi[b]; bool mv = false;
        auto try_c = [&](int c) -> bool {
          if (c < 1 || c > N || (c >= a && c <= b)) return false;
          i64 dg, de, dc;
          if (c > b) {
            if (c > R[v]) return false;
            ev_shift_r(st, a, b, c, dg, de, dc);
            if (bet(dg, de, dc) && st.can_shift_r(a, b, c)) { st.app_shift_r(a, b, c, dg, de, dc); if (st.cost <= B) { try_best(st.pi, st.G, st.E, st.cost); alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2; } return true; }
          } else {
            if (c < L[u]) return false;
            ev_shift_r(st, c, a - 1, b, dg, de, dc);
            if (bet(dg, de, dc) && st.can_shift_l(a, b, c)) { st.app_shift_r(c, a - 1, b, dg, de, dc); if (st.cost <= B) { try_best(st.pi, st.G, st.E, st.cost); alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2; } return true; }
          }
          return false;
        };
        if (pc || full) {
          int step = (N > 250 && len > 5) ? 2 : 1;
          for (int c = b + 1; c <= R[v] && !mv; c += step) mv = try_c(c);
          for (int c = a - 1; c >= L[u] && !mv; c -= step) mv = try_c(c);
        } else {
          int li = min(cand_in_cnt[u], 24), lo = min(cand_out_cnt[v], 24);
          for (int i = 0; i < li && !mv; ++i) { int p = st.pos[cand_in[u][i]]; mv = try_c(p > b ? p : p + 1); }
          for (int i = 0; i < lo && !mv; ++i) { int p = st.pos[cand_out[v][i]]; mv = try_c(p < a ? p : p - 1); }
        }
        if (mv) { imp = any = true; break; }
      }
    }
    // 2. Full O(N^2) single swap
    for (int a = 1; a < N && elapsed_sec() < tcap; ++a) {
      int u = st.pi[a], lim = min(N, R[u]);
      for (int b = a + 1; b <= lim; ++b) {
        if (L[st.pi[b]] > a) continue;
        i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
        if (bet(dg, de, dc) && st.can_swap1(a, b)) {
          st.app_swap1(a, b, dg, de, dc); if (st.cost <= B) { try_best(st.pi, st.G, st.E, st.cost); alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2; }
          imp = any = true; u = st.pi[a]; lim = min(N, R[u]);
        }
      }
    }
    // 3. Candidate-driven arbitrary-length 3-opt + bad-cut chain swap/shift!
    if (!pc && (w_spread > 1e-12 || top_edge_gain > 1e-9) && (!has_pinned || full || cd_3opt <= 0) && elapsed_sec() < tcap) {
      bool hit = run_cand_3opt(st, tcap, has_pinned ? 10 : (full ? 20 : 14));
      // Exhaustive shift/swap among chains formed by the worst 20 cuts (O(20^3) = 8K ops!)
      if (N >= 8 && elapsed_sec() < tcap) {
        auto wc = get_worst_cuts(st, alpha, 20);
        auto segs = split_from_cuts(1, N, wc);
        int ns = (int)segs.size();
        for (int i = 0; i < ns && elapsed_sec() < tcap; ++i) {
          int a = segs[i].first, b = segs[i].second;
          for (int j = 0; j < ns; ++j) if (j != i) {
            int c = (j > i) ? segs[j].second : segs[j].first;
            i64 dg, de, dc;
            if (j > i) {
              if (c > R[st.pi[b]]) continue;
              ev_shift_r(st, a, b, c, dg, de, dc);
              if (bet(dg, de, dc) && st.can_shift_r(a, b, c)) {
                st.app_shift_r(a, b, c, dg, de, dc); try_best(st.pi, st.G, st.E, st.cost);
                alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2;
                hit = true; goto done_chain_mv;
              }
            } else {
              if (c < L[st.pi[a]]) continue;
              ev_shift_r(st, c, a - 1, b, dg, de, dc);
              if (bet(dg, de, dc) && st.can_shift_l(a, b, c)) {
                st.app_shift_r(c, a - 1, b, dg, de, dc); try_best(st.pi, st.G, st.E, st.cost);
                alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2;
                hit = true; goto done_chain_mv;
              }
            }
          }
          for (int j = i + 2; j < ns; ++j) {
            int c = segs[j].first, d = segs[j].second;
            if (d > R[st.pi[b]] || a < L[st.pi[c]]) continue;
            i64 dg, de, dc; ev_swap_blk(st, a, b, c, d, dg, de, dc);
            if (bet(dg, de, dc) && st.can_swap_blk(a, b, c, d)) {
              st.app_swap_blk(a, b, c, d, dg, de, dc); try_best(st.pi, st.G, st.E, st.cost);
              alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2;
              hit = true; goto done_chain_mv;
            }
          }
        }
        done_chain_mv:;
      }
      if (hit) { imp = any = true; alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2; }
      cd_3opt = hit ? 0 : 2;
    } else if (cd_3opt > 0) --cd_3opt;
    // 4. Short equal-length block swap (L=2,3) with cooldown
    if (!pc && (full || cd_ssw <= 0) && N >= 6 && elapsed_sec() < tcap) {
      bool hit = false;
      for (int bl = 2; bl <= 3; ++bl) for (int a = 1; a + 2 * bl - 1 <= N && elapsed_sec() < tcap; ++a) {
        int b = a + bl - 1, lim = min(N - bl + 1, R[st.pi[b]] - bl + 1);
        for (int c = b + 1; c <= lim; ++c) {
          if (L[st.pi[c]] > a) continue;
          int d = c + bl - 1; i64 dg, de, dc; ev_swap_blk(st, a, b, c, d, dg, de, dc);
          if (bet(dg, de, dc) && st.can_swap_blk(a, b, c, d)) {
            st.app_swap_blk(a, b, c, d, dg, de, dc); try_best(st.pi, st.G, st.E, st.cost);
            alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2;
            hit = imp = any = true; lim = min(N - bl + 1, R[st.pi[b]] - bl + 1);
          }
        }
      }
      cd_ssw = hit ? 0 : 4;
    } else if (cd_ssw > 0) --cd_ssw;
    // 5. 2-opt reversal with cooldown (always on when symmetric!)
    if ((sym_ratio > 0.45 || pc || full || cd_two <= 0) && elapsed_sec() < tcap) {
      bool hit = false;
      for (int a = 1; a < N && elapsed_sec() < tcap; ++a) for (int b = a + 2; b <= N; ++b) {
        if (b > R[st.pi[a]]) break;
        i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
        if (bet(dg, de, dc) && st.can_rev(a, b)) {
          st.app_rev(a, b, dg, de, dc); if (st.cost <= B) { try_best(st.pi, st.G, st.E, st.cost); alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2; }
          hit = imp = any = true;
        }
      }
      cd_two = hit ? 0 : 5;
    } else if (cd_two > 0) --cd_two;
    // 6. Deterministic candidate-driven 3-cycle with cooldown (huge on anchors/tight windows!)
    if (!pc && (w_spread > 1e-12 || top_edge_gain > 1e-9) && (has_pinned || intervals_tight || full || cd_cyc3 <= 0) && elapsed_sec() < tcap) {
      bool hit = run_cyc3_vnd(st, tcap, (has_pinned || intervals_tight) ? 16 : 10);
      if (hit) { imp = any = true; alpha = (Q_s + st.G > 0) ? (1.0 / (double)(Q_s + st.G)) : 1e-2; }
      cd_cyc3 = hit ? 0 : 5;
    } else if (cd_cyc3 > 0) --cd_cyc3;
    // 7. DAG-closure shift with cooldown
    if (has_dag && (pc || full || cd_dag <= 0) && elapsed_sec() < tcap) {
      bool hit = false; int step = (N > 200) ? 3 : 1;
      for (int a = 1; a <= N && elapsed_sec() < tcap; ++a) {
        int u = st.pi[a];
        if (L[u] < a) for (int c = max(L[u], a - 120); c < a; c += step) if (dag_closure_move(st, a, c, pc, false, 10.0)) { hit = imp = any = true; break; }
        u = st.pi[a];
        if (R[u] > a) for (int c = min(R[u], a + 120); c > a; c -= step) if (dag_closure_move(st, a, c, pc, false, 10.0)) { hit = imp = any = true; break; }
      }
      cd_dag = hit ? 0 : 4;
    } else if (cd_dag > 0) --cd_dag;
    if (!imp) break;
  }
  return any;
}

NOINL bool ruin_recreate(State& st, int nr, bool clust, double alpha, double mu, Rng& rng, bool acc_always = false) {
  if (N <= 4 || nr < 2) return false;
  nr = min(nr, min(28, N - 2));
  vector<char> rf(N + 2, 0); vector<int> rem; rem.reserve(nr);
  if (clust) {
    int sd = rng.rr(1, N);
    if (rng.ri(2) == 0 && (w_spread > 1e-12 || top_edge_gain > 1e-9)) {
      double wst = 1e30;
      for (int t = 0; t < 24; ++t) { int k = rng.rr(1, N - 1); double w = alpha * S_mat[st.pi[k]][st.pi[k + 1]] - 2.0e-6 * R_mat[st.pi[k]][st.pi[k + 1]]; if (w < wst) { wst = w; sd = k + rng.ri(2); } }
    }
    int lo = max(1, sd - nr / 2), hi = min(N, lo + nr - 1); lo = max(1, hi - nr + 1);
    for (int k = lo; k <= hi; ++k) if (!is_pinned[st.pi[k]]) { rf[k] = 1; rem.push_back(st.pi[k]); }
  } else {
    vector<pair<double, int>> bad; bad.reserve(N);
    for (int k = 1; k <= N; ++k) if (!is_pinned[st.pi[k]]) {
      double w = alpha * (S_mat[st.pi[k - 1]][st.pi[k]] + S_mat[st.pi[k]][st.pi[k + 1]])
               - 2.0e-6 * (R_mat[st.pi[k - 1]][st.pi[k]] + R_mat[st.pi[k]][st.pi[k + 1]])
               + rng.r01() * max(1e-4, top_edge_gain * 1.5);
      bad.emplace_back(w, k);
    }
    if ((int)bad.size() < 2) return false;
    nr = min(nr, (int)bad.size());
    nth_element(bad.begin(), bad.begin() + nr, bad.end());
    for (int i = 0; i < nr; ++i) { rf[bad[i].second] = 1; rem.push_back(st.pi[bad[i].second]); }
  }
  if ((int)rem.size() < 2) return false;
  vector<int> seq; seq.reserve(N);
  for (int k = 1; k <= N; ++k) if (!rf[k]) seq.push_back(st.pi[k]);
  vector<char> pl(rem.size(), 0); static i64 pO[MAXN + 2], pP[MAXN + 2];
  for (int s = 0; s < (int)rem.size(); ++s) {
    int m = (int)seq.size(); pO[0] = pP[0] = 0;
    for (int i = 0; i < m; ++i) { pO[i + 1] = pO[i] + O[seq[i]]; pP[i + 1] = pP[i] + P[seq[i]]; }
    int pri = -1, pins = -1, ua = (int)rem.size() - 1 - s; double breg = -1e30;
    for (int ri = 0; ri < (int)rem.size(); ++ri) if (!pl[ri]) {
      int u = rem[ri], lo = 0, hi = m;
      for (int i = 0; i < m; ++i) { if (anc[u].test(seq[i])) lo = max(lo, i + 1); if (desc_[u].test(seq[i])) hi = min(hi, i); }
      lo = max(lo, L[u] - 1 - ua); hi = min(hi, R[u] - 1);
      if (lo > hi) return false;
      double b1 = -1e30, b2 = -1e30; int p1 = -1;
      for (int ins = lo; ins <= hi; ++ins) {
        int l0 = ins ? seq[ins - 1] : N, r0 = ins < m ? seq[ins] : N;
        double sc = alpha * (S_mat[l0][u] + S_mat[u][r0] - S_mat[l0][r0]) - 2.0e-6 * (R_mat[l0][u] + R_mat[u][r0] - R_mat[l0][r0])
                  - mu * (double)(P[u] * pO[ins] + O[u] * (pP[m] - pP[ins]));
        if (sc > b1) { b2 = b1; b1 = sc; p1 = ins; } else if (sc > b2) b2 = sc;
      }
      if (p1 < 0) return false;
      double reg = (b2 < -1e29) ? 1e18 : (b1 - b2);
      if (reg > breg) { breg = reg; pri = ri; pins = p1; }
    }
    if (pri < 0) return false;
    seq.insert(seq.begin() + pins, rem[pri]); pl[pri] = 1;
  }
  static int cpi[MAXN + 2]; cpi[0] = cpi[N + 1] = N;
  for (int i = 0; i < N; ++i) cpi[i + 1] = seq[i];
  i64 ng, ne, nc; bool ok; eval_orig(cpi, ng, ne, nc, ok); if (!ok) return false;
  if (nc <= B) try_best(cpi, ng, ne, nc);
  if (acc_always) { if (nc <= (i64)(B * 1.05)) { st.init(cpi); return true; } return false; }
  if (nc <= B && (st.cost > B || better_val(ng, ne, nc, st.G, st.E, st.cost))) { st.init(cpi); return true; }
  return false;
}

NOINL bool lns_band_ap(State& st, double& alpha, double tcap, Rng& rng, bool thorough) {
  bool any = false;
  if (no_constraints) {
    int trials = thorough ? 22 : 10;
    static const int seam_ks[] = {2, 3, 4, 6, 8};
    for (int t = 0; t < trials && elapsed_sec() < tcap; ++t) {
      int sp = rng.rr(min(N, 22), min(N, thorough ? 160 : 95));
      int a;
      if (cost_matters && t < 6 && N >= 30) {
        int K = seam_ks[rng.ri(5)], bi = rng.rr(1, K - 1), mid = bi * N / K;
        a = clamp(mid - sp / 2 + rng.rr(-8, 8), 1, N - sp + 1);
      } else a = rng.rr(1, N - sp + 1);
      double mm = (cost_matters && (t & 1)) ? (t % 4 == 1 ? 0.35 : 1.5) : 0.0;
      if (band_ap_slice(st, a, a + sp - 1, alpha, mm, tcap)) { any = true; alpha = 1.0 / max(1.0, (double)(Q_s + st.G)); }
    }
  } else {
    auto strips = get_antichain_strips(st);
    if (!strips.empty()) {
      int trials = thorough ? min((int)strips.size(), 16) : min((int)strips.size(), 6);
      for (int t = 0; t < trials && elapsed_sec() < tcap; ++t) {
        auto [a, b] = strips[rng.ri((int)strips.size())];
        if (b - a + 1 < 8) continue;
        if (b - a + 1 > 100) { a = rng.rr(a, b - 60); b = a + 60; }
        if (band_ap_slice(st, a, b, alpha, cost_matters ? 0.3 : 0.0, tcap)) { any = true; alpha = 1.0 / max(1.0, (double)(Q_s + st.G)); }
      }
    }
    int str_tr = thorough ? 10 : 4;
    for (int t = 0; t < str_tr && elapsed_sec() < tcap; ++t) {
      int a = rng.rr(1, N - 7);
      if (is_pinned[st.pi[a]]) continue;
      Bits d; d.reset(); int b = a - 1, min_r = N;
      for (int k = a; k <= min(N, a + 90); ++k) {
        int u = st.pi[k];
        if (is_pinned[u] || L[u] > a || d.test(u) || k > min_r) break;
        min_r = min(min_r, R[u]);
        d.orw(desc_[u], NW); b = k;
      }
      if (b - a + 1 >= 8 && band_ap_slice(st, a, b, alpha, cost_matters ? 0.3 : 0.0, tcap)) {
        any = true; alpha = 1.0 / max(1.0, (double)(Q_s + st.G));
      }
    }
  }
  return any;
}

NOINL bool lns_gap_insert(State& st, bool pc, double& alpha, double tcap, Rng& rng, bool thorough) {
  bool any = false;
  auto try_gi = [&](const vector<pair<int, int>>& blks, double mix) {
    if (blks.size() < 2) return;
    if (hungarian_gap_insert(st, blks, alpha, invB, pc, mix, tcap)) { any = true; alpha = 1.0 / max(1.0, (double)(Q_s + st.G)); }
    else if (!pc && st.cost >= B * 0.90 && elapsed_sec() < tcap) {
      if (hungarian_gap_insert(st, blks, alpha, invB * 4.0, false, mix, tcap)) { any = true; alpha = 1.0 / max(1.0, (double)(Q_s + st.G)); }
    }
  };
  int kmax = no_constraints ? (thorough ? 120 : 70) : min(40, max(6, avg_win / 2));
  kmax = min(kmax, N / 3);
  if (kmax < 2) return false;
  if (cost_matters && !pc) {
    vector<pair<double, int>> sens; sens.reserve(N);
    for (int k = 1; k <= N; ++k) { int u = st.pi[k]; sens.emplace_back((double)O[u] * (double)totP + (double)P[u] * (double)totO, k); }
    sort(sens.begin(), sens.end());
    if (rng.ri(2) == 0) {
      vector<pair<int, int>> blks;
      for (int i = 0; i < (int)sens.size() && (int)blks.size() < kmax * 2; ++i) blks.emplace_back(sens[i].second, sens[i].second);
      try_gi(blks, 0.5);
    } else {
      int pool = max(4, N / 3);
      vector<pair<double, int>> sub; sub.reserve(pool);
      for (int i = 0; i < pool; ++i) {
        int k = sens[i].second;
        double w = alpha * (S_mat[st.pi[k - 1]][st.pi[k]] + S_mat[st.pi[k]][st.pi[k + 1]])
                 - 2.0e-6 * (R_mat[st.pi[k - 1]][st.pi[k]] + R_mat[st.pi[k]][st.pi[k + 1]]);
        sub.emplace_back(w, k);
      }
      sort(sub.begin(), sub.end());
      int tk = min((int)sub.size(), rng.rr(10, 28));
      vector<pair<int, int>> blks; for (int i = 0; i < tk; ++i) blks.emplace_back(sub[i].second, sub[i].second);
      try_gi(blks, 1.0);
    }
  }
  if (!pc && elapsed_sec() < tcap) {
    vector<pair<double, int>> bad; bad.reserve(N);
    for (int k = 1; k <= N; ++k) {
      double w = alpha * (S_mat[st.pi[k - 1]][st.pi[k]] + S_mat[st.pi[k]][st.pi[k + 1]])
               - 2.0e-6 * (R_mat[st.pi[k - 1]][st.pi[k]] + R_mat[st.pi[k]][st.pi[k + 1]])
               + rng.r01() * max(1e-4, top_edge_gain * 0.4);
      bad.emplace_back(w, k);
    }
    int tk = min(N, kmax * 2); nth_element(bad.begin(), bad.begin() + tk, bad.end());
    vector<pair<int, int>> blks; for (int i = 0; i < tk; ++i) blks.emplace_back(bad[i].second, bad[i].second);
    try_gi(blks, 1.0);
  }
  if (!pc && N >= 20 && elapsed_sec() < tcap) {
    auto wc = get_worst_cuts(st, alpha, min(N - 1, 48));
    auto segs = split_from_cuts(1, N, wc);
    vector<pair<int, int>> blks;
    for (int i = rng.ri(2); i < (int)segs.size(); i += 2) {
      if (segs[i].second - segs[i].first + 1 <= 20) blks.push_back(segs[i]);
    }
    try_gi(blks, 1.0);
  }
  if (elapsed_sec() < tcap) {
    int bl = (rng.ri(3) == 0 && N >= 24) ? 2 : 1;
    vector<pair<int, int>> blks;
    for (int k = 1; k + bl - 1 <= N; k += bl + 1) blks.emplace_back(k, k + bl - 1);
    for (int i = (int)blks.size() - 1; i > 0; --i) swap(blks[i], blks[rng.ri(i + 1)]);
    if ((int)blks.size() > kmax) blks.resize(kmax);
    try_gi(blks, rng.ri(2) ? 1.0 : 0.0);
  }
  return any;
}

NOINL bool lns_supernode(State& st, bool pc, double& alpha, double tcap, Rng& rng, bool thorough) {
  bool any = false;
  if (N >= 3 && elapsed_sec() < tcap) {
    int W = thorough ? min(N, 12) : min(N, 10), step = max(2, W / 2);
    vector<pair<int, int>> sg; sg.reserve(W);
    for (int a = 1; a <= N - W + 1 && elapsed_sec() < tcap; a += step) {
      sg.clear(); for (int k = a; k < a + W; ++k) sg.emplace_back(k, k);
      if (supernode_dp_smart(st, sg, alpha, pc)) { any = true; alpha = 1.0 / max(1.0, (double)(Q_s + st.G)); }
    }
    if (N > W && elapsed_sec() < tcap) {
      sg.clear(); for (int k = N - W + 1; k <= N; ++k) sg.emplace_back(k, k);
      if (supernode_dp_smart(st, sg, alpha, pc)) { any = true; alpha = 1.0 / max(1.0, (double)(Q_s + st.G)); }
    }
  }
  if (N > 12 && elapsed_sec() < tcap) {
    if (supernode_dp_smart(st, split_worst(st, 1, N, thorough ? 13 : 12, alpha, pc, rng, 0), alpha, pc)) any = true;
    if (elapsed_sec() < tcap && supernode_dp_smart(st, split_worst(st, 1, N, 12, alpha, pc, rng, 1), alpha, pc)) any = true;
    if (!pc && (sym_ratio > 0.35 || thorough) && elapsed_sec() < tcap)
      if (rev_supernode_dp(st, split_worst(st, 1, N, 9, alpha, false, rng, 0), alpha, invB)) any = true;
    auto wc = get_worst_cuts(st, alpha, 24);
    int cs_tr = thorough ? min((int)wc.size(), 10) : min((int)wc.size(), 4);
    for (int t = 0; t < cs_tr && elapsed_sec() < tcap; ++t) {
      int k0 = wc[t];
      vector<int> pts; pts.push_back(k0);
      int x = st.pi[k0], y = st.pi[k0 + 1];
      for (int i = 0; i < min(4, cand_out_cnt[x]); ++i) { int p = st.pos[cand_out[x][i]]; if (p > 1) pts.push_back(p - 1); }
      for (int i = 0; i < min(4, cand_in_cnt[y]); ++i) { int p = st.pos[cand_in[y][i]]; if (p < N) pts.push_back(p); }
      for (int ok : wc) { if ((int)pts.size() >= 12) break; if (abs(ok - k0) <= 180) pts.push_back(ok); }
      if ((int)pts.size() > 12) pts.resize(12);
      auto segs = split_from_cuts(1, N, std::move(pts));
      if ((int)segs.size() >= 3 && (int)segs.size() <= 13) if (supernode_dp_smart(st, segs, alpha, pc)) any = true;
    }
    int nw = thorough ? 18 : 8;
    for (int t = 0; t < nw && elapsed_sec() < tcap; ++t) {
      int sp = rng.rr(min(N, 18), N), a = rng.rr(1, N - sp + 1), b = a + sp - 1;
      if (supernode_dp_smart(st, split_worst(st, a, b, thorough ? rng.rr(11, 13) : 11, alpha, pc, rng, t % 4), alpha, pc)) any = true;
      if (!pc && sym_ratio > 0.35 && t % 3 == 0 && elapsed_sec() < tcap)
        if (rev_supernode_dp(st, split_worst(st, a, b, 8, alpha, false, rng, 2), alpha, invB)) any = true;
    }
  }
  return any;
}

NOINL bool lns_indep_hung(State& st, bool pc, double& alpha, double tcap, Rng& rng, bool thorough) {
  bool any = false;
  auto try_h = [&](const vector<int>& ss, int bl, double mix) {
    if (pc) { if (hungarian_indep(st, ss, bl, 0.0, invB, true, mix, tcap)) any = true; return; }
    if (hungarian_indep(st, ss, bl, alpha, invB, false, mix, tcap)) { any = true; alpha = 1.0 / max(1.0, (double)(Q_s + st.G)); }
    else if (st.cost >= B * 0.90 && elapsed_sec() < tcap) {
      if (hungarian_indep(st, ss, bl, alpha, invB * 4.0, false, mix, tcap)) { any = true; alpha = 1.0 / max(1.0, (double)(Q_s + st.G)); }
    }
  };
  for (int par = 1; par <= 2 && elapsed_sec() < tcap; ++par) {
    vector<int> ss; for (int k = par; k <= N; k += 2) ss.push_back(k);
    if (has_dag) for (int i = (int)ss.size() - 1; i > 0; --i) swap(ss[i], ss[rng.ri(i + 1)]);
    if (thorough || (int)ss.size() <= 160) try_h(ss, 1, 1.0);
    else { int mid = (int)ss.size() / 2; try_h({ss.begin(), ss.begin() + mid}, 1, 1.0); if (elapsed_sec() < tcap) try_h({ss.begin() + mid, ss.end()}, 1, 1.0); }
  }
  int tr = (has_pinned || thorough) ? 14 : 6;
  for (int t = 0; t < tr && elapsed_sec() < tcap; ++t) {
    int bl = (t % 3 == 0 && N >= 12) ? 2 : ((t == 5 && N >= 20) ? 3 : 1);
    int sp = (t % 3 == 0) ? N : rng.rr(min(N, 25), min(N, max(45, avg_win * 2)));
    int a = rng.rr(1, N - sp + 1), b = a + sp - 1, off = rng.ri(bl + 1);
    vector<int> ss; for (int k = a + off; k + bl - 1 <= b; k += bl + 1) ss.push_back(k);
    for (int i = (int)ss.size() - 1; i > 0; --i) swap(ss[i], ss[rng.ri(i + 1)]);
    int cap = thorough ? 140 : 85; if ((int)ss.size() > cap) ss.resize(cap);
    try_h(ss, bl, (t % 3 == 0) ? 1.0 : ((t % 3 == 1) ? 0.5 : 0.0));
  }
  if (cost_matters && N >= 16 && elapsed_sec() < tcap) {
    int r0 = rng.rr(0, N - 1), bw = min(N, max(30, N / 4));
    vector<int> ss;
    for (int k = 1; k <= N; ++k) if (abs(smith_rk[st.pi[k]] - r0) <= bw) ss.push_back(k);
    for (int i = (int)ss.size() - 1; i > 0; --i) swap(ss[i], ss[rng.ri(i + 1)]);
    if ((int)ss.size() > 120) ss.resize(120);
    try_h(ss, 1, 1.0);
  }
  return any;
}

// Comprehensive Exact LNS: Band AP, Rectangular Gap-Insert, Sliding/Supernode/Cand-Split DP, Indep-Set Hungarian, Regret-2!
NOINL bool run_lns(State& st, bool pc, double tcap, Rng& rng, bool thorough) {
  bool any = false;
  double alpha = 1.0 / max(1.0, (double)(Q_s + st.G));
  if (!pc && (w_spread > 1e-12 || top_edge_gain > 1e-9) && N >= 12 && elapsed_sec() < tcap)
    if (lns_band_ap(st, alpha, tcap, rng, thorough)) any = true;
  if (!has_pinned && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20))
    if (lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;
  if (lns_supernode(st, pc, alpha, tcap, rng, thorough)) any = true;
  if (N >= 4 && elapsed_sec() < tcap)
    if (lns_indep_hung(st, pc, alpha, tcap, rng, thorough)) any = true;
  if (!pc && !has_pinned && avg_win >= 12 && elapsed_sec() < tcap) {
    int tr = thorough ? 8 : 3;
    for (int t = 0; t < tr && elapsed_sec() < tcap; ++t) {
      if (ruin_recreate(st, rng.rr(6, min(22, max(6, N / 6))), (t & 1) != 0, alpha, invB, rng, false)) any = true;
    }
  }
  return any;
}

// Bang-for-buck cost repair (for slightly over-budget high-quality AP/greedy/beam seeds!)
NOINL bool repair_bang_for_buck(State& st, double tcap) {
  if (st.cost <= B) return true;
  double alpha = 1.0 / max(1.0, (double)(Q_s + st.G));
  for (int it = 0; it < 250 && st.cost > B && elapsed_sec() < tcap; ++it) {
    int bm = 0, ba = 0, bb = 0; i64 bg = 0, be = 0, bc = 0; double br = -1e30;
    int step = N > 300 ? 2 : 1;
    for (int a = 1; a <= N; ++a) {
      int u = st.pi[a];
      for (int c = L[u]; c <= R[u]; c += step) if (c != a) {
        i64 dg, de, dc;
        if (c > a) ev_shift_r(st, a, a, c, dg, de, dc); else ev_shift_r(st, c, a - 1, a, dg, de, dc);
        if (dc >= 0) continue;
        double dw = alpha * (double)dg - 2.0e-6 * (double)de;
        double rat = (-(double)dc * invB) / max(1e-6, -dw);
        if (dw > 0) rat += 1e6 * dw;
        if (rat > br && (c > a ? st.can_shift_r(a, a, c) : st.can_shift_l(a, a, c))) { br = rat; bm = 1; ba = a; bb = c; bg = dg; be = de; bc = dc; }
      }
      int lim = min(N, R[u]);
      for (int b = a + 1; b <= lim; b += step) {
        if (L[st.pi[b]] > a) continue;
        i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
        if (dc >= 0) continue;
        double dw = alpha * (double)dg - 2.0e-6 * (double)de;
        double rat = (-(double)dc * invB) / max(1e-6, -dw);
        if (dw > 0) rat += 1e6 * dw;
        if (rat > br && st.can_swap1(a, b)) { br = rat; bm = 2; ba = a; bb = b; bg = dg; be = de; bc = dc; }
      }
    }
    if (!bm) break;
    if (bm == 1) { if (bb > ba) st.app_shift_r(ba, ba, bb, bg, be, bc); else st.app_shift_r(bb, ba - 1, ba, bg, be, bc); }
    else st.app_swap1(ba, bb, bg, be, bc);
  }
  if (st.cost <= B) { try_best(st.pi, st.G, st.E, st.cost); return true; }
  return false;
}

NOINL void soft_feas_sa(State& st, double tcap, Rng& rng) {
  static int cur[MAXN + 2], cp[MAXN]; memcpy(cur, st.pi, sizeof(int) * (N + 2));
  auto eval = [&](int& iv, int& pv, i64& c) {
    iv = pv = 0;
    for (int k = 1; k <= N; ++k) { int a = cur[k]; cp[a] = k; if (k < L[a]) iv += L[a] - k; else if (k > R[a]) iv += k - R[a]; }
    for (int u = 0; u < N; ++u) for (int v : tout[u]) if (cp[u] >= cp[v]) ++pv;
    i64 ctx = L0; c = 0; for (int k = 1; k <= N; ++k) { int a = cur[k]; c += P[a] * ctx + Pout[a] * O[a]; ctx += O[a]; }
  };
  int iv, pv; i64 c; eval(iv, pv, c);
  auto en = [&](int i, int p, i64 cc) { return (cc > B ? (double)(cc - B) * invB * 100.0 : 0.0) + i * 5.0 + p * 20.0; };
  double ce = en(iv, pv, c), ts = elapsed_sec();
  for (int it = 0; !has_best; ++it) {
    if ((it & 255) == 0 && elapsed_sec() >= tcap) break;
    double pr = min(1.0, (elapsed_sec() - ts) / max(1e-4, tcap - ts)), T = 2.0 * pow(2.5e-4, pr);
    int a = rng.rr(1, N), b = rng.rr(1, N); if (a == b) continue;
    swap(cur[a], cur[b]); int ni, np; i64 nc; eval(ni, np, nc); double ne = en(ni, np, nc);
    if (ne <= ce || rng.rlog() * T < ce - ne) {
      iv = ni; pv = np; c = nc; ce = ne;
      if (!iv && !pv && c <= B && try_best_chk(cur)) { st.init(cur); return; }
    } else swap(cur[a], cur[b]);
  }
}

NOINL void repair_budget(State& st, double tcap, Rng& rng) {
  if (st.cost <= B) return;
  run_vnd(st, true, min(tcap, elapsed_sec() + 0.14), true); if (st.cost <= B) return;
  run_lns(st, true, min(tcap, elapsed_sec() + 0.14), rng, true); if (st.cost <= B) return;
  double ts = elapsed_sec(), t0 = max(1.0, 0.02 * (double)B / max(1, N));
  i64 bc = st.cost; static int ba[MAXN + 2]; memcpy(ba, st.pi, sizeof(int) * (N + 2));
  for (int it = 0; st.cost > B; ++it) {
    if ((it & 2047) == 0 && elapsed_sec() >= tcap) break;
    double T = t0 * pow(1e-4 / t0, min(1.0, (elapsed_sec() - ts) / max(1e-4, tcap - ts)));
    int mv = rng.ri(100);
    if (mv < 50) {
      int len = rng.rr(1, max(1, min(N - 1, mv < 25 ? 4 : N / 3))), a = rng.rr(1, N - len + 1), b = a + len - 1, c = rng.rr(1, N);
      if (c >= a && c <= b) continue;
      i64 dg, de, dc;
      if (c > b) { ev_shift_r(st, a, b, c, dg, de, dc); if ((dc <= 0 || rng.rlog() * T < -(double)dc) && st.can_shift_r(a, b, c)) { st.app_shift_r(a, b, c, dg, de, dc); if (st.cost < bc) { bc = st.cost; memcpy(ba, st.pi, sizeof(int) * (N + 2)); } } }
      else { ev_shift_r(st, c, a - 1, b, dg, de, dc); if ((dc <= 0 || rng.rlog() * T < -(double)dc) && st.can_shift_l(a, b, c)) { st.app_shift_r(c, a - 1, b, dg, de, dc); if (st.cost < bc) { bc = st.cost; memcpy(ba, st.pi, sizeof(int) * (N + 2)); } } }
    } else if (mv < 80) {
      int a = rng.rr(1, N - 1); if (R[st.pi[a]] <= a) continue;
      int b = rng.rr(a + 1, min(N, R[st.pi[a]])); if (L[st.pi[b]] > a) continue;
      i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
      if ((dc <= 0 || rng.rlog() * T < -(double)dc) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); if (st.cost < bc) { bc = st.cost; memcpy(ba, st.pi, sizeof(int) * (N + 2)); } }
    } else if (mv < 92) {
      int a = rng.rr(1, N - 1), b = rng.rr(a + 1, min(N, a + 40)); i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
      if ((dc <= 0 || rng.rlog() * T < -(double)dc) && st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); if (st.cost < bc) { bc = st.cost; memcpy(ba, st.pi, sizeof(int) * (N + 2)); } }
    } else if (has_dag) {
      if (dag_closure_move(st, rng.rr(1, N), rng.rr(1, N), true, true, 10.0) && st.cost < bc) { bc = st.cost; memcpy(ba, st.pi, sizeof(int) * (N + 2)); }
    }
  }
  if (st.cost > bc) st.init(ba);
  if (st.cost <= B) { try_best(st.pi, st.G, st.E, st.cost); return; }
  if (elapsed_sec() < tcap) run_vnd(st, true, tcap, true);
}

// Calibrated Two-Regime SA with bad-edge-aligned chain moves!
NOINL void run_sa(State& st, double t_end, Rng& rng, double t0_sc = 1.0, double t1_sc = 1.0) {
  double t0_w = elapsed_sec(), dur = t_end - t0_w;
  if (dur <= 0.002 || N <= 2) return;
  double base_t0 = max(top_edge_gain * 0.55, w_spread * 0.7);
  {
    vector<double> negs; negs.reserve(256); double f0 = fast_obj(st.G, st.E, st.cost);
    for (int t = 0; t < 400 && negs.size() < 200; ++t) {
      int a = rng.rr(1, N), u = st.pi[a], c;
      if (cand_in_cnt[u] > 0 && (t & 1)) { int p = st.pos[cand_in[u][rng.pick_cand(cand_in_cnt[u])]]; c = p < a ? p + 1 : p; }
      else if (cand_out_cnt[u] > 0) { int p = st.pos[cand_out[u][rng.pick_cand(cand_out_cnt[u])]]; c = p > a ? p - 1 : p; }
      else c = rng.rr(L[u], R[u]);
      if (c == a || c < L[u] || c > R[u]) continue;
      i64 dg, de, dc;
      if (c > a) ev_shift_r(st, a, a, c, dg, de, dc); else ev_shift_r(st, c, a - 1, a, dg, de, dc);
      double df = fast_obj(st.G + dg, st.E + de, st.cost + dc) - f0;
      if (df < -1e-9 && df > -0.2) negs.push_back(-df);
    }
    if (negs.size() >= 16) {
      size_t q = negs.size() / 2; nth_element(negs.begin(), negs.begin() + q, negs.end());
      base_t0 = negs[q] * 0.55;
    }
  }
  base_t0 = clamp(base_t0, 8e-5, 0.04);
  double T0 = base_t0 * t0_sc, T1 = min(T0 * 0.4, max(1.5e-7, base_t0 * 0.002 * t1_sc));
  double pm = (st.cost > B) ? 35.0 : 10.0, sp = 1e-4;
  auto ep = [&](i64 g, i64 e, i64 c) { double f = fast_obj(g, e, c); if (c > B) f -= pm * (double)(c - B) * invB + sp; return f; };
  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0);
  int is = 0, fs = 0;

  int w_or1 = 310, w_ork = 220, w_sw = 155, w_bsw = 115;
  int w_rev = sym_ratio > 0.65 ? 110 : (sym_ratio > 0.35 ? 45 : 15);
  int w_rsh = sym_ratio > 0.65 ? 90 : (sym_ratio > 0.35 ? 35 : 10);
  int w_adj = 35, w_c3 = (has_pinned || intervals_tight) ? 80 : 20, w_dag = has_dag ? 18 : 0;
  int c1 = w_or1, c2 = c1 + w_ork, c3 = c2 + w_sw, c4 = c3 + w_bsw, c5 = c4 + w_rev, c6 = c5 + w_rsh, c7 = c6 + w_adj, c8 = c7 + w_c3, wt = c8 + w_dag;
  bool uc = (w_spread > 1e-12 || top_edge_gain > 1e-9);
  int cp = 72; i64 lg = st.G;
  vector<int> bad_cuts = uc ? get_worst_cuts(st, 1.0 / max(1.0, (double)(Q_s + st.G)), 44) : vector<int>{};

  for (u64 it = 0; ; ++it) {
    if ((it & 4095) == 0) {
      double now = elapsed_sec(); if (now >= t_end) break;
      T = T0 * exp(lr * (now - t0_w) / dur);
      if (st.cost > B) { if (++is >= 3) { pm = min(1e7, pm * 1.8); sp = min(0.05, sp * 1.5); cf = ep(st.G, st.E, st.cost); is = 0; } fs = 0; }
      else { if (++fs >= 10) { pm = max(2.0, pm * 0.85); sp = max(1e-6, sp * 0.85); cf = ep(st.G, st.E, st.cost); fs = 0; } is = 0; }
      if (uc && (it & 16383) == 0) bad_cuts = get_worst_cuts(st, 1.0 / max(1.0, (double)(Q_s + st.G)), 44);
      if ((it & 65535) == 0 && llabs(st.G - lg) > max(5000LL, (Q_s + lg) / 25)) {
        lg = st.G; rebuild_candidates(1.0 / max(1.0, (double)(Q_s + st.G)));
      }
    }
    int mv = rng.ri(wt);
    if (mv < c1) {
      int a = rng.rr(1, N), u = st.pi[a], c;
      if (uc && rng.ri(100) < cp) {
        if ((rng.ri(2) == 0 && cand_in_cnt[u] > 0) || !cand_out_cnt[u]) {
          c = cand_in_cnt[u] ? st.pos[cand_in[u][rng.pick_cand(cand_in_cnt[u])]] : rng.rr(L[u], R[u]);
          if (cand_in_cnt[u] && c < a) ++c;
        } else { c = st.pos[cand_out[u][rng.pick_cand(cand_out_cnt[u])]]; if (c > a) --c; }
      } else if (rng.ri(2) == 0) {
        int rad = min(N, max(8, avg_win / 2)); c = rng.rr(max(L[u], a - rad), min(R[u], a + rad));
      } else c = rng.rr(L[u], R[u]);
      if (c == a || c < L[u] || c > R[u]) continue;
      i64 dg, de, dc;
      if (c > a) ev_shift_r(st, a, a, c, dg, de, dc); else ev_shift_r(st, c, a - 1, a, dg, de, dc);
      i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + dc; double nf = ep(ng, ne, nc);
      if ((nf >= cf || rng.rlog() * T < nf - cf) && (c > a ? st.can_shift_r(a, a, c) : st.can_shift_l(a, a, c))) {
        if (c > a) st.app_shift_r(a, a, c, dg, de, dc); else st.app_shift_r(c, a - 1, a, dg, de, dc);
        cf = nf; if (nc <= B) try_best(st.pi, ng, ne, nc);
      }
    } else if (mv < c2) {
      int a, b, c = -1;
      int rr = rng.ri(100);
      if (uc && bad_cuts.size() >= 1 && rr < 28) {
        // Stochastic candidate-guided 3-opt bridge splice from a bad edge!
        int k1 = bad_cuts[rng.ri(min((int)bad_cuts.size(), 18))];
        int x = st.pi[k1];
        if (cand_out_cnt[x] == 0) continue;
        int p = st.pos[cand_out[x][rng.pick_cand(cand_out_cnt[x])]];
        if (p > k1 + 1) { a = k1 + 1; b = p - 1; }
        else if (p < k1) {
          int q = (bad_cuts.size() >= 2 && rng.ri(2) == 0) ? bad_cuts[rng.ri((int)bad_cuts.size())] : rng.rr(p, k1 - 1);
          if (q < p || q >= k1) q = rng.rr(p, k1 - 1);
          a = p; b = q; c = k1;
        } else continue;
      } else if (bad_cuts.size() >= 3 && rr < 60) {
        int lim = (rng.ri(100) < 70) ? min((int)bad_cuts.size(), 18) : (int)bad_cuts.size();
        int k1 = bad_cuts[rng.ri(lim)], k2 = bad_cuts[rng.ri(lim)];
        if (k1 == k2) continue;
        if (k1 > k2) swap(k1, k2);
        a = k1 + 1; b = k2;
      } else {
        int r = rng.ri(100), mL = min(N - 1, r < 45 ? 5 : (r < 78 ? 20 : max(2, N / 3)));
        int len = rng.rr(2, max(2, mL)); a = rng.rr(1, N - len + 1); b = a + len - 1;
      }
      int u = st.pi[a], v = st.pi[b];
      if (c < 1) {
        if (uc && rng.ri(100) < cp) {
          if (rng.ri(2) == 0 && cand_in_cnt[u] > 0) { int p = st.pos[cand_in[u][rng.pick_cand(cand_in_cnt[u])]]; c = p > b ? p : p + 1; }
          else if (cand_out_cnt[v] > 0) { int p = st.pos[cand_out[v][rng.pick_cand(cand_out_cnt[v])]]; c = p < a ? p : p - 1; }
          else c = rng.rr(1, N);
        } else c = (!bad_cuts.empty() && rng.ri(2) == 0) ? bad_cuts[rng.ri((int)bad_cuts.size())] : rng.rr(1, N);
      }
      if (c < 1 || c > N || (c >= a && c <= b)) continue;
      i64 dg, de, dc;
      if (c > b) {
        if (c > R[v]) continue;
        ev_shift_r(st, a, b, c, dg, de, dc);
        i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + dc; double nf = ep(ng, ne, nc);
        if ((nf >= cf || rng.rlog() * T < nf - cf) && st.can_shift_r(a, b, c)) { st.app_shift_r(a, b, c, dg, de, dc); cf = nf; if (nc <= B) try_best(st.pi, ng, ne, nc); }
      } else {
        if (c < L[u]) continue;
        ev_shift_r(st, c, a - 1, b, dg, de, dc);
        i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + dc; double nf = ep(ng, ne, nc);
        if ((nf >= cf || rng.rlog() * T < nf - cf) && st.can_shift_l(a, b, c)) { st.app_shift_r(c, a - 1, b, dg, de, dc); cf = nf; if (nc <= B) try_best(st.pi, ng, ne, nc); }
      }
    } else if (mv < c3) {
      int a = rng.rr(1, N), u = st.pi[a], b;
      if (uc && rng.ri(100) < cp) {
        if (rng.ri(2) == 0 && cand_in_cnt[u] > 0) b = st.pos[cand_in[u][rng.pick_cand(cand_in_cnt[u])]] + 1;
        else if (cand_out_cnt[u] > 0) b = st.pos[cand_out[u][rng.pick_cand(cand_out_cnt[u])]] - 1;
        else b = rng.rr(L[u], R[u]);
      } else b = rng.rr(L[u], R[u]);
      if (b < 1 || b > N || b == a) continue;
      if (a > b) swap(a, b);
      if (b > R[st.pi[a]] || a < L[st.pi[b]]) continue;
      i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
      i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + dc; double nf = ep(ng, ne, nc);
      if ((nf >= cf || rng.rlog() * T < nf - cf) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); cf = nf; if (nc <= B) try_best(st.pi, ng, ne, nc); }
    } else if (mv < c4) {
      int l1 = rng.rr(1, min(32, max(1, N / 3)));
      int l2 = (has_pinned || intervals_tight || rng.ri(3) != 0) ? l1 : rng.rr(max(1, l1 - 3), min(34, l1 + 3));
      if (l1 + l2 > N) continue;
      int a = rng.rr(1, N - l1 + 1), b = a + l1 - 1, c = -1;
      if (uc && rng.ri(2) == 0 && a > 1 && cand_out_cnt[st.pi[a - 1]] > 0) {
        c = st.pos[cand_out[st.pi[a - 1]][rng.pick_cand(cand_out_cnt[st.pi[a - 1]])]];
        if (c + l2 - 1 > N) c = -1;
      }
      if (c < 1 || (c <= b && c + l2 - 1 >= a)) c = rng.rr(1, N - l2 + 1);
      int d = c + l2 - 1;
      if (!(b < c || d < a)) continue;
      if (d < a) { swap(a, c); swap(b, d); }
      if (d > R[st.pi[b]] || a < L[st.pi[c]]) continue;
      i64 dg, de, dc; ev_swap_blk(st, a, b, c, d, dg, de, dc);
      i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + dc; double nf = ep(ng, ne, nc);
      if ((nf >= cf || rng.rlog() * T < nf - cf) && st.can_swap_blk(a, b, c, d)) { st.app_swap_blk(a, b, c, d, dg, de, dc); cf = nf; if (nc <= B) try_best(st.pi, ng, ne, nc); }
    } else if (mv < c5) {
      int a = rng.rr(1, N - 1), b;
      if (uc && sym_ratio > 0.45 && rng.ri(100) < 70 && a > 1 && cand_out_cnt[st.pi[a - 1]] > 0) {
        b = st.pos[cand_out[st.pi[a - 1]][rng.pick_cand(cand_out_cnt[st.pi[a - 1]])]];
        if (b <= a) b = rng.rr(a + 1, N);
      } else b = rng.ri(2) ? rng.rr(a + 1, min(N, a + max(4, min(60, avg_win)))) : rng.rr(a + 1, N);
      if (b <= a || b > N || b > R[st.pi[a]] || a < L[st.pi[b]]) continue;
      i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
      i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + dc; double nf = ep(ng, ne, nc);
      if ((nf >= cf || rng.rlog() * T < nf - cf) && st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); cf = nf; if (nc <= B) try_best(st.pi, ng, ne, nc); }
    } else if (mv < c6) {
      int len = rng.rr(2, max(2, min(24, N - 1))), a = rng.rr(1, N - len + 1), b = a + len - 1, c;
      int u = st.pi[a], v = st.pi[b];
      if (uc && rng.ri(100) < 60 && cand_in_cnt[v] > 0) { int p = st.pos[cand_in[v][rng.pick_cand(cand_in_cnt[v])]]; c = p > b ? p : p + 1; }
      else c = rng.rr(1, N);
      if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? (c > R[u]) : (c < L[v]))) continue;
      i64 dg, de, dc; ev_rev_shift(st, a, b, c, dg, de, dc);
      i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + dc; double nf = ep(ng, ne, nc);
      if ((nf >= cf || rng.rlog() * T < nf - cf) && st.can_rev_shift(a, b, c)) { st.app_rev_shift(a, b, c, dg, de, dc); cf = nf; if (nc <= B) try_best(st.pi, ng, ne, nc); }
    } else if (mv < c7) {
      int a = rng.rr(1, N - 1), u = st.pi[a], v = st.pi[a + 1];
      if (a + 1 > R[u] || a < L[v] || anc[v].test(u)) continue;
      int pr = st.pi[a - 1], nx = st.pi[a + 2];
      i64 dg = S_mat[pr][v] + S_mat[v][u] + S_mat[u][nx] - S_mat[pr][u] - S_mat[u][v] - S_mat[v][nx];
      i64 de = R_mat[pr][v] + R_mat[v][u] + R_mat[u][nx] - R_mat[pr][u] - R_mat[u][v] - R_mat[v][nx];
      i64 dc = O[v] * P[u] - O[u] * P[v];
      i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + dc; double nf = ep(ng, ne, nc);
      if (nf >= cf || rng.rlog() * T < nf - cf) { st.app_swap1(a, a + 1, dg, de, dc); cf = nf; if (nc <= B) try_best(st.pi, ng, ne, nc); }
    } else if (mv < c8) {
      int a = rng.rr(1, N), ua = st.pi[a]; if (is_pinned[ua]) continue;
      int b = (uc && rng.ri(2) == 0 && cand_in_cnt[ua] > 0) ? st.pos[cand_in[ua][rng.pick_cand(cand_in_cnt[ua])]] + 1 : rng.rr(L[ua], R[ua]);
      if (b < 1 || b > N || b == a || b < L[ua] || b > R[ua]) continue;
      int ub = st.pi[b]; if (is_pinned[ub]) continue;
      int c = (uc && rng.ri(2) == 0 && cand_in_cnt[ub] > 0) ? st.pos[cand_in[ub][rng.pick_cand(cand_in_cnt[ub])]] + 1 : rng.rr(L[ub], R[ub]);
      if (c < 1 || c > N || c == a || c == b || c < L[ub] || c > R[ub]) continue;
      int uc_ = st.pi[c]; if (a < L[uc_] || a > R[uc_] || is_pinned[uc_]) continue;
      int p[3] = {a, b, c}, nv[3] = {uc_, ua, ub};
      if (p[0] > p[1]) { swap(p[0], p[1]); swap(nv[0], nv[1]); }
      if (p[1] > p[2]) { swap(p[1], p[2]); swap(nv[1], nv[2]); }
      if (p[0] > p[1]) { swap(p[0], p[1]); swap(nv[0], nv[1]); }
      int q0 = p[0], q1 = p[1], q2 = p[2], nx0 = nv[0], nx1 = nv[1], nx2 = nv[2];
      auto gn = [&](int i) { return i == q0 ? nx0 : (i == q1 ? nx1 : (i == q2 ? nx2 : st.pi[i])); };
      int id[6] = {q0 - 1, q0, q1 - 1, q1, q2 - 1, q2};
      int un = (int)(unique(id, id + 6) - id); i64 dg = 0, de = 0;
      for (int t = 0; t < un; ++t) { int k = id[t]; dg += S_mat[gn(k)][gn(k + 1)] - S_mat[st.pi[k]][st.pi[k + 1]]; de += R_mat[gn(k)][gn(k + 1)] - R_mat[st.pi[k]][st.pi[k + 1]]; }
      i64 o1 = st.pO[q1 - 1] - st.pO[q0], p1 = st.pP[q1 - 1] - st.pP[q0], o2 = st.pO[q2 - 1] - st.pO[q1], p2 = st.pP[q2 - 1] - st.pP[q1];
      auto c3v = [&](int y0, int y1, int y2) { return O[y0] * (p1 + p2 + P[y1] + P[y2]) + O[y1] * (p2 + P[y2]) + P[y1] * o1 + P[y2] * (o1 + o2); };
      i64 dc = c3v(nx0, nx1, nx2) - c3v(st.pi[q0], st.pi[q1], st.pi[q2]);
      i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + dc; double nf = ep(ng, ne, nc);
      if (nf >= cf || rng.rlog() * T < nf - cf) {
        bool ok = true;
        if (has_dag) {
          auto np = [&](int w) { return w == nx0 ? q0 : (w == nx1 ? q1 : (w == nx2 ? q2 : st.pos[w])); };
          for (int t = 0; t < 3 && ok; ++t) {
            for (int w : tout[nv[t]]) if (np(w) <= p[t]) { ok = false; break; }
            for (int w : tin[nv[t]]) if (ok && np(w) >= p[t]) { ok = false; break; }
          }
        }
        if (ok) { st.pi[q0] = nx0; st.pi[q1] = nx1; st.pi[q2] = nx2; st.G = ng; st.E = ne; st.cost = nc; st.rebuild_from(q0); cf = nf; if (nc <= B) try_best(st.pi, ng, ne, nc); }
      }
    } else if (has_dag) {
      int a = rng.rr(1, N), c = rng.rr(L[st.pi[a]], R[st.pi[a]]);
      if (c != a && abs(c - a) <= 100 && dag_closure_move(st, a, c, false, true, pm)) cf = ep(st.G, st.E, st.cost);
    }
  }
}

NOINL void perturb(State& st, Rng& rng, int str) {
  if (N < 8 || str <= 0) return;
  int app = 0;
  for (int t = 0; t < str * 14 && app < str; ++t) {
    if (!has_pinned && rng.ri(2) == 0) {
      int len = rng.rr(1, min(max(1, N / 6), 30)), a = rng.rr(1, N - len + 1), b = a + len - 1, c = rng.rr(1, N);
      if (c >= a && c <= b) continue;
      if (c > b && st.can_shift_r(a, b, c)) { i64 dg, de, dc; ev_shift_r(st, a, b, c, dg, de, dc); if (st.cost + dc <= (i64)(B * 1.04)) { st.app_shift_r(a, b, c, dg, de, dc); if (st.cost <= B) try_best(st.pi, st.G, st.E, st.cost); ++app; } }
      else if (c < a && st.can_shift_l(a, b, c)) { i64 dg, de, dc; ev_shift_r(st, c, a - 1, b, dg, de, dc); if (st.cost + dc <= (i64)(B * 1.04)) { st.app_shift_r(c, a - 1, b, dg, de, dc); if (st.cost <= B) try_best(st.pi, st.G, st.E, st.cost); ++app; } }
    } else {
      int a = rng.rr(1, N - 1); if (is_pinned[st.pi[a]] || R[st.pi[a]] <= a) continue;
      int b = rng.rr(a + 1, min(N, R[st.pi[a]])); if (is_pinned[st.pi[b]]) continue;
      if (st.can_swap1(a, b)) { i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc); if (st.cost + dc <= (i64)(B * 1.04)) { st.app_swap1(a, b, dg, de, dc); if (st.cost <= B) try_best(st.pi, st.G, st.E, st.cost); ++app; } }
    }
  }
  if (!has_pinned && avg_win >= 15 && rng.ri(2) == 0) ruin_recreate(st, min(18, N / 5), rng.ri(2) == 0, 1.0 / max(1.0, (double)(Q_s + st.G)), invB, rng, true);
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

struct CS { array<int, MAXN + 2> pi; i64 g = 0, e = 0, c = 0; bool ok = false, feas = false; long double pts = -1; int tag = 0; };
struct EdfGrd { double av, cw; };
struct EdfAp { double av; const int* nap; };
double edf_r_smith(int u, int, int, void*) { return -(double)R[u] * 1e6 - smith_rk[u]; }
double edf_l_smith(int u, int, int, void*) { return (double)L[u] * 1e6 + smith_rk[u]; }
double edf_smith_f(int u, int, int, void*) { return -(double)smith_rk[u]; }
double edf_smith_b(int u, int, int, void*) { return (double)smith_rk[u]; }
double edf_sidney_f(int u, int, int, void*) { return -(double)sidney_rk[u]; }
double edf_sidney_b(int u, int, int, void*) { return (double)sidney_rk[u]; }
double edf_greedy(int u, int pr, int k, void* p) {
  const auto& c = *(const EdfGrd*)p;
  double e = pr < N ? (c.av * S_mat[pr][u] - 2.0e-6 * R_mat[pr][u]) : 0.0;
  double sr = (double)sidney_rk[u] / N;
  double ur = R[u] - k < 5 ? 1e-4 / max(1, R[u] - k + 1) : 0.0;
  return e - c.cw * 0.002 * sr + ur;
}
double edf_ap_guide(int u, int pr, int, void* p) {
  const auto& c = *(const EdfAp*)p;
  double bon = (pr < N && c.nap[pr] == u) ? 10.0 : 0.0;
  double e = pr < N ? (c.av * S_mat[pr][u] - 2.0e-6 * R_mat[pr][u]) : 0.0;
  double mid = 0.5 * (L[u] + R[u]) / N;
  return bon + e - 0.0004 * (cost_matters ? (double)sidney_rk[u] / N : mid);
}
double edf_sidney_jit(int u, int, int, void* p) { return -(double)sidney_rk[u] + ((Rng*)p)->r01() * 100.0; }

NOINL void add_cand(vector<CS>& inits, const int* a, int tag) {
  CS s; s.pi[0] = s.pi[N + 1] = N; memcpy(&s.pi[1], a + 1, sizeof(int) * N); s.tag = tag;
  eval_orig(s.pi.data(), s.g, s.e, s.c, s.ok); if (!s.ok) return;
  s.feas = s.c <= B; if (s.feas) { s.pts = compute_pts(s.g, s.e, s.c); try_best(s.pi.data(), s.g, s.e, s.c); }
  inits.push_back(std::move(s));
}
inline bool cs_better(const CS& a, const CS& b) {
  if (a.feas != b.feas) return a.feas > b.feas;
  return a.feas ? a.pts > b.pts : a.c < b.c;
}
NOINL void sort_inits(vector<CS>& inits) {
  for (size_t i = 1; i < inits.size(); ++i) {
    CS key = std::move(inits[i]); size_t j = i;
    while (j > 0 && cs_better(key, inits[j - 1])) { inits[j] = std::move(inits[j - 1]); --j; }
    inits[j] = std::move(key);
  }
}

NOINL i64 run_ap_one(vector<CS>& inits, const vector<int>& all, double av, double mu_mc, double qrk, double wp,
                     int tag, double ap_cap, vector<pair<int, int>>* save_to) {
  if (elapsed_sec() >= ap_cap) return -1;
  vector<int> path; vector<pair<int, int>> edges;
  if (!build_ap_path(all, av, mu_mc, qrk, wp, true, path, ap_cap, -1, -1, save_to ? &edges : nullptr)) return -1;
  if (save_to && !edges.empty()) *save_to = std::move(edges);
  i64 g_ret = 0; for (int i = 0; i + 1 < N; ++i) g_ret += S_mat[path[i]][path[i + 1]];
  static int tpi[MAXN + 2];
  if (no_constraints) {
    tpi[0] = tpi[N + 1] = N; for (int i = 0; i < N; ++i) tpi[i + 1] = path[i];
    best_cyclic_rot(tpi); add_cand(inits, tpi, tag);
    if (sym_ratio > 0.7) { reverse(tpi + 1, tpi + N + 1); best_cyclic_rot(tpi); add_cand(inits, tpi, tag + 100); }
  } else {
    static int nap[MAXN]; fill(nap, nap + N, -1);
    for (int i = 0; i + 1 < N; ++i) if (!forbid_adj[path[i]][path[i + 1]]) nap[path[i]] = path[i + 1];
    EdfAp ctx{av, nap};
    if (build_edf(tpi, true, edf_ap_guide, &ctx, 40, ap_cap)) add_cand(inits, tpi, tag);
  }
  return g_ret;
}

NOINL void run_groups_ap(vector<CS>& inits, const vector<vector<int>>& grps, double alpha_ap, double ap_cap, int tag, double mm) {
  if (elapsed_sec() >= ap_cap) return;
  static int tpi[MAXN + 2]; tpi[0] = tpi[N + 1] = N; int po = 1;
  for (const auto& grp : grps) {
    vector<int> sp;
    int ent = po > 1 ? tpi[po - 1] : -1;
    if ((int)grp.size() <= 1 || !build_ap_path(grp, alpha_ap, mm, 0.0, 0.0, true, sp, ap_cap, ent, -1)) sp = grp;
    for (int u : sp) tpi[po++] = u;
  }
  if (po == N + 1) add_cand(inits, tpi, tag);
}

NOINL void phase_ap_cutplane(const vector<int>& all, double alpha_ap, double ap_cap,
                             vector<pair<int, int>>& ap_seed_pure, vector<pair<int, int>>& ap_seed_win) {
  vector<pair<int, int>> forb_e, cur_e = ap_seed_pure;
  for (int it = 0; it < 5 && elapsed_sec() < ap_cap; ++it) {
    vector<int> ind(N, 0), q; q.reserve(N); vector<vector<int>> g(N);
    for (int u = 0; u < N; ++u) for (int v : tout[u]) { g[u].push_back(v); ++ind[v]; }
    for (auto [u, v] : cur_e) { g[u].push_back(v); ++ind[v]; }
    int vis = 0;
    for (int u = 0; u < N; ++u) if (!ind[u]) q.push_back(u);
    for (size_t qh = 0; qh < q.size(); ++qh) { int u = q[qh]; ++vis; for (int v : g[u]) if (!--ind[v]) q.push_back(v); }
    if (vis == N) { ap_seed_pure = cur_e; break; }
    vector<pair<double, int>> bad_e;
    for (auto [u, v] : cur_e) if (ind[u] > 0 && ind[v] > 0) {
      double w = alpha_ap * S_mat[u][v] - 2.0e-6 * R_mat[u][v];
      double bw = max(0.0, 0.5 * (L[u] + R[u]) - 0.5 * (L[v] + R[v]));
      bad_e.emplace_back(w - 0.004 * bw / N, (u << 10) | v);
    }
    if (bad_e.empty()) break;
    sort(bad_e.begin(), bad_e.end());
    int add_n = min((int)bad_e.size(), 3);
    for (int i = 0; i < add_n; ++i) forb_e.emplace_back(bad_e[i].second >> 10, bad_e[i].second & 1023);
    vector<int> path;
    if (!build_ap_path(all, alpha_ap, 0.0, 0.0, 0.002, true, path, ap_cap, -1, -1, &cur_e, &forb_e)) break;
  }
  if (!cur_e.empty() && ap_seed_win.empty()) ap_seed_win = cur_e;
}

NOINL void phase_ap_bands(vector<CS>& inits, double alpha_ap, double ap_cap) {
  vector<vector<int>> sg;
  for (int i = 0; i < N; ) {
    int j = i + 1; while (j < N && O[smith_ord[i]] * P[smith_ord[j]] == O[smith_ord[j]] * P[smith_ord[i]]) ++j;
    sg.emplace_back(smith_ord + i, smith_ord + j); i = j;
  }
  if (sg.size() >= 2 && sg.size() <= 32) run_groups_ap(inits, sg, alpha_ap, ap_cap, 31, 0.0);
  vector<pair<double, int>> sens; sens.reserve(N);
  for (int i = 0; i < N; ++i) sens.emplace_back((double)O[i] * (double)totP + (double)P[i] * (double)totO, i);
  sort(sens.begin(), sens.end());
  if (sens[0].first < 0.05 * sens[N / 2].first && elapsed_sec() < ap_cap) {
    int kf = 0; double thr = 0.05 * sens[N / 2].first;
    while (kf < N / 2 && sens[kf].first < thr) ++kf;
    if (kf >= 4 && kf <= N - 4) {
      vector<char> is_f(N, 0); vector<int> fnd, bnd;
      for (int i = 0; i < kf; ++i) { is_f[sens[i].second] = 1; fnd.push_back(sens[i].second); }
      for (int i = 0; i < N; ++i) if (!is_f[smith_ord[i]]) bnd.push_back(smith_ord[i]);
      vector<vector<int>> bgrps;
      for (size_t i = 0; i < bnd.size(); ) {
        size_t j = i + 1; while (j < bnd.size() && O[bnd[i]] * P[bnd[j]] == O[bnd[j]] * P[bnd[i]]) ++j;
        bgrps.emplace_back(bnd.begin() + i, bnd.begin() + j); i = j;
      }
      if (bgrps.size() > 12) {
        bgrps.clear(); int K = 4;
        for (int bi = 0; bi < K; ++bi) bgrps.emplace_back(bnd.begin() + bi * bnd.size() / K, bnd.begin() + (bi + 1) * bnd.size() / K);
      }
      int nb = (int)bgrps.size();
      vector<i64> bO(nb, 0), bP(nb, 0), preO(nb + 1, 0), sufP(nb + 1, 0);
      for (int c = 0; c < nb; ++c) for (int v : bgrps[c]) { bO[c] += O[v]; bP[c] += P[v]; }
      for (int c = 0; c < nb; ++c) preO[c + 1] = preO[c] + bO[c];
      for (int c = nb - 1; c >= 0; --c) sufP[c] = sufP[c + 1] + bP[c];
      auto aug = bgrps;
      for (int u : fnd) {
        int bc = 0; double bs = -1e30;
        for (int c = 0; c < nb; ++c) {
          double mi = -1e30, mo = -1e30;
          for (int v : bgrps[c]) {
            mi = max(mi, alpha_ap * S_mat[v][u] - 2.0e-6 * R_mat[v][u]);
            mo = max(mo, alpha_ap * S_mat[u][v] - 2.0e-6 * R_mat[u][v]);
          }
          double cp = invB * (double)(P[u] * preO[c] + O[u] * sufP[c + 1]);
          if (mi + mo - cp > bs) { bs = mi + mo - cp; bc = c; }
        }
        aug[bc].push_back(u);
      }
      run_groups_ap(inits, aug, alpha_ap, ap_cap, 30, 0.0);
      for (int em = 0; em < 2; ++em) {
        auto aug2 = bgrps;
        for (int u : fnd) {
          int bc = 0; double bs = -1e30;
          for (int c = 0; c < nb; ++c) {
            double mi = -1e30, mo = -1e30;
            for (int v : aug[c]) if (v != u) {
              mi = max(mi, alpha_ap * S_mat[v][u] - 2.0e-6 * R_mat[v][u]);
              mo = max(mo, alpha_ap * S_mat[u][v] - 2.0e-6 * R_mat[u][v]);
            }
            double cp = invB * (double)(P[u] * preO[c] + O[u] * sufP[c + 1]);
            if (mi + mo - cp > bs) { bs = mi + mo - cp; bc = c; }
          }
          aug2[bc].push_back(u);
        }
        aug = std::move(aug2);
      }
      run_groups_ap(inits, aug, alpha_ap, ap_cap, 130, 0.0);
    }
  }
  int Ks[] = {2, 3, 4, 5, 6, 8, 12, 16, 24};
  for (int K : Ks) if (K * 3 <= N && elapsed_sec() < ap_cap) {
    vector<vector<int>> bg;
    for (int bi = 0; bi < K; ++bi) bg.emplace_back(smith_ord + bi * N / K, smith_ord + (bi + 1) * N / K);
    run_groups_ap(inits, bg, alpha_ap, ap_cap, 32 + K, 0.25);
    if (K == 2 || K == 3 || K == 4 || K == 6 || K == 8) {
      int sh = N / (2 * K); vector<vector<int>> sbg;
      sbg.emplace_back(smith_ord, smith_ord + sh);
      for (int bi = 0; bi < K - 1; ++bi) sbg.emplace_back(smith_ord + sh + bi * N / K, smith_ord + sh + (bi + 1) * N / K);
      sbg.emplace_back(smith_ord + sh + (K - 1) * N / K, smith_ord + N);
      run_groups_ap(inits, sbg, alpha_ap, ap_cap, 132 + K, 0.25);
    }
  }
}

NOINL void phase_ap_constrained(vector<CS>& inits, double alpha_ap, double ap_cap) {
  if (!inits.empty()) {
    State ref; ref.init(inits[0].pi.data());
    for (const auto& cs : inits) if (cs.tag == 5 || cs.tag == 3) { ref.init(cs.pi.data()); break; }
    for (auto [a, b] : get_antichain_strips(ref)) {
      if (elapsed_sec() >= ap_cap) break;
      band_ap_slice(ref, a, b, alpha_ap, cost_matters ? 0.2 : 0.0, ap_cap);
    }
    add_cand(inits, ref.pi, 54);
  }
  vector<int> cuts; cuts.push_back(0);
  for (int c = 1; c < N; ++c) {
    bool ok = true; for (int i = 0; i < N; ++i) if (L[i] <= c && R[i] >= c + 1) { ok = false; break; }
    if (ok) cuts.push_back(c);
  }
  cuts.push_back(N);
  if (cuts.size() >= 3) {
    vector<vector<int>> cg(cuts.size() - 1);
    for (int i = 0; i < N; ++i) cg[(int)(lower_bound(cuts.begin(), cuts.end(), R[i]) - cuts.begin()) - 1].push_back(i);
    run_groups_ap(inits, cg, alpha_ap, ap_cap, 55, cost_matters ? 0.2 : 0.0);
  }
  if (has_dag && avg_win > N / 2) {
    int ml = *max_element(dag_lvl, dag_lvl + N);
    if (ml >= 1 && ml <= 30) {
      vector<vector<int>> lg(ml + 1); for (int i = 0; i < N; ++i) lg[dag_lvl[i]].push_back(i);
      run_groups_ap(inits, lg, alpha_ap, ap_cap, 56, cost_matters ? 0.2 : 0.0);
    }
  }
}

NOINL void phase_ap(vector<CS>& inits, double& alpha_ap, i64 max_g_est, double ap_cap,
                    vector<pair<int, int>>& ap_seed_pure, vector<pair<int, int>>& ap_seed_win) {
  vector<int> all(N); iota(all.begin(), all.end(), 0);
  i64 gap = run_ap_one(inits, all, alpha_ap, 0.0, 0.0, 0.0, 20, ap_cap, &ap_seed_pure);
  if (gap >= 0 && llabs(gap - max_g_est) > (Q_s + gap) / 10 && elapsed_sec() < ap_cap) {
    double a2 = 1.0 / max(1.0, (double)(Q_s + gap));
    i64 g2 = run_ap_one(inits, all, a2, 0.0, 0.0, 0.0, 29, ap_cap, &ap_seed_pure);
    if (g2 >= 0) alpha_ap = 1.0 / max(1.0, (double)(Q_s + g2));
  }
  if (cost_matters && no_constraints) {
    double mcs[] = {0.5, 2.0, 8.0, 25.0};
    for (int i = 0; i < 4 && elapsed_sec() < ap_cap; ++i) run_ap_one(inits, all, alpha_ap, mcs[i], 0.0, 0.0, 21 + i, ap_cap, nullptr);
    double qks[] = {0.003, 0.015, 0.06};
    for (int i = 0; i < 3 && elapsed_sec() < ap_cap; ++i) run_ap_one(inits, all, alpha_ap, 0.0, qks[i], 0.0, 25 + i, ap_cap, nullptr);
  } else if (!no_constraints && elapsed_sec() < ap_cap) {
    run_ap_one(inits, all, alpha_ap, cost_matters ? 1.0 : 0.0, 0.0, 0.0025, 28, ap_cap, &ap_seed_win);
    if (!cost_matters && elapsed_sec() < ap_cap) {
      vector<pair<int, int>> tmp_e;
      run_ap_one(inits, all, alpha_ap, 0.0, 0.0, 0.006, 27, ap_cap, &tmp_e);
    }
  }
  if (has_dag && !cost_matters && !ap_seed_pure.empty() && elapsed_sec() < ap_cap)
    phase_ap_cutplane(all, alpha_ap, ap_cap, ap_seed_pure, ap_seed_win);
  if (no_constraints && cost_matters && N >= 20) phase_ap_bands(inits, alpha_ap, ap_cap);
  if (!no_constraints && elapsed_sec() < ap_cap) phase_ap_constrained(inits, alpha_ap, ap_cap);
}

NOINL void phase_mf_beam_p0(vector<CS>& inits, double alpha_ap, bool edge_matters,
                            const vector<pair<int, int>>& ap_seed_pure, const vector<pair<int, int>>& ap_seed_win, Rng& rng) {
  static int tpi[MAXN + 2];
  // Multi-Fragment (DAG + interval-aware greedy edge contraction) — pure, win-pen, and Warnsdorff regret!
  double mf_cap = min(TL * 0.36, elapsed_sec() + 0.14);
  if (edge_matters && elapsed_sec() < mf_cap) {
    struct MfCfg { double mcw; int seed; double jit; bool reg; double ww; };
    MfCfg cfgs[] = {
      {cost_matters ? 0.5 : 0.0, 2, 0.0, true, 0.002},
      {cost_matters ? 0.5 : 0.0, 1, 0.0, true, 0.002},
      {cost_matters ? 0.5 : 0.0, 1, 0.0, false, 0.0},
      {0.0, 0, 0.0, true, 0.0025},
      {0.8, 0, 0.0, false, 0.0},
      {0.0, 2, max(1e-4, top_edge_gain * 0.25), true, 0.002},
      {cost_matters ? 0.5 : 0.0, 0, max(1e-4, top_edge_gain * 0.35), false, 0.0},
    };
    for (int i = 0; i < 7 && elapsed_sec() < mf_cap; ++i) {
      const vector<pair<int, int>>* sd = (cfgs[i].seed == 1) ? &ap_seed_pure : ((cfgs[i].seed == 2) ? &ap_seed_win : nullptr);
      if (sd && sd->empty()) continue;
      if (cfgs[i].mcw > 0 && !cost_matters) continue;
      vector<pair<int, int>> segs;
      if (build_multi_fragment(tpi, alpha_ap, cfgs[i].mcw, sd, cfgs[i].jit, rng, mf_cap, &segs, cfgs[i].reg, no_constraints ? 0.0 : cfgs[i].ww)) {
        if ((int)segs.size() >= 2 && (int)segs.size() <= 13) {
          State ts; ts.init(tpi); supernode_dp_smart(ts, segs, alpha_ap, false); memcpy(tpi, ts.pi, sizeof(int) * (N + 2));
        }
        add_cand(inits, tpi, 60 + i);
      }
    }
  }

  // Beam Search (BW = 96..128 with 1-step deadline lookahead, 3 profiles!)
  double bm_cap = min(TL * 0.42, elapsed_sec() + 0.14);
  if (!no_constraints && edge_matters && elapsed_sec() < bm_cap) {
    double ba = has_best ? (1.0 / max(1.0, (double)(Q_s + best_G))) : alpha_ap;
    if (build_beam(tpi, 112, ba, cost_matters ? 1.0 : 0.0, cost_matters ? 0.0005 : 0.0, 0.0002, bm_cap)) add_cand(inits, tpi, 70);
    if (elapsed_sec() < bm_cap && cost_matters) if (build_beam(tpi, 96, ba, 2.0, 0.0025, 0.0005, bm_cap)) add_cand(inits, tpi, 71);
    if (elapsed_sec() < bm_cap) if (build_beam(tpi, 96, ba, cost_matters ? 1.0 : 0.0, 0.0, 0.0025, bm_cap)) add_cand(inits, tpi, 72);
  }

  if (inits.empty()) {
    CS s; s.pi[0] = s.pi[N + 1] = N; for (int i = 0; i < N; ++i) s.pi[i + 1] = topo[i];
    eval_orig(s.pi.data(), s.g, s.e, s.c, s.ok); inits.push_back(std::move(s));
  }
  sort_inits(inits);

  // Bang-for-buck repair on top slightly over-budget high-potential seeds (AP, greedy, MF, or beam!)
  if (has_best && elapsed_sec() < TL * 0.48) {
    vector<pair<double, int>> ob_cands;
    for (size_t i = 0; i < inits.size(); ++i) {
      if (inits[i].feas || inits[i].c > (i64)(B * 1.15)) continue;
      long double pot = compute_pts(inits[i].g, inits[i].e, B);
      if (pot > best_pts) ob_cands.emplace_back(-(double)pot, (int)i);
    }
    sort(ob_cands.begin(), ob_cands.end());
    int rep_cnt = 0;
    for (auto [pot, idx] : ob_cands) {
      (void)pot;
      State st; st.init(inits[(size_t)idx].pi.data());
      if (repair_bang_for_buck(st, min(TL * 0.50, elapsed_sec() + 0.045))) add_cand(inits, st.pi, 190 + rep_cnt);
      if (++rep_cnt >= 4 || elapsed_sec() >= TL * 0.48) break;
    }
    sort_inits(inits);
  }

  // Phase 0: relentless feasibility repair if no feasible solution yet (all EDF calls strictly time-capped!)
  if (!has_best) {
    propagate(true, min(TL * 0.52, elapsed_sec() + 0.15));
    if (has_dag) compute_sidney(min(TL * 0.56, elapsed_sec() + 0.12));
    double p0_edf = min(TL * 0.62, elapsed_sec() + 0.22);
    if (elapsed_sec() < p0_edf && build_edf(tpi, true, edf_sidney_f, nullptr, 128, p0_edf)) add_cand(inits, tpi, 80);
    if (elapsed_sec() < p0_edf && build_edf(tpi, true, edf_smith_f, nullptr, 128, p0_edf)) add_cand(inits, tpi, 81);
    if (elapsed_sec() < p0_edf && build_edf(tpi, false, edf_sidney_b, nullptr, 128, p0_edf)) add_cand(inits, tpi, 82);
    sort_inits(inits);
    for (int r = 0; !has_best && elapsed_sec() < TL * 0.90; ++r) {
      int idx = min(r, (int)inits.size() - 1);
      State st; st.init(inits[idx].pi.data());
      if (!inits[idx].ok) {
        soft_feas_sa(st, min(TL * 0.94, elapsed_sec() + 0.6), rng);
      } else {
        repair_budget(st, min(TL * 0.90, elapsed_sec() + 0.45), rng);
        if (st.cost <= B && try_best_chk(st.pi)) break;
        if (r >= 2 && !has_best) soft_feas_sa(st, min(TL * 0.94, elapsed_sec() + 0.6), rng);
      }
      if (r >= 6 && !has_best && elapsed_sec() < TL * 0.88) {
        if (build_edf(tpi, true, edf_sidney_jit, &rng, 32, min(TL * 0.90, elapsed_sec() + 0.08))) { add_cand(inits, tpi, 85 + r); sort_inits(inits); }
      }
    }
  }
}

NOINL void phase_ils(vector<CS>& inits, double alpha_ap, bool edge_matters, Rng& rng) {
  double best_alpha = has_best ? (1.0 / max(1.0, (double)(Q_s + best_G))) : alpha_ap;
  if (edge_matters) rebuild_candidates(best_alpha);

  int best_init_tag = (!inits.empty() && inits[0].feas) ? inits[0].tag : 0;
  vector<array<int, MAXN + 2>> starts;
  if (has_best) starts.push_back(best_pi);
  for (const auto& cs : inits) {
    if (!cs.feas && has_best) continue;
    bool dist = true;
    for (const auto& s : starts) { int d = 0; for (int k = 1; k <= N; ++k) if (s[k] != cs.pi[k]) ++d; if (d < max(4, N / 10)) { dist = false; break; } }
    if (dist) { starts.push_back(cs.pi); if (starts.size() >= 4) break; }
  }
  if (starts.empty()) starts.push_back(inits[0].pi);

  // Fast multi-seed VND + LNS polish on top 4 diverse seeds (lets runner-up AP bands overtake!)
  {
    double pol_end = min(TL * 0.54, elapsed_sec() + 0.24);
    for (size_t si = 0; si < starts.size() && elapsed_sec() < pol_end; ++si) {
      double slot = (si == 0) ? min(pol_end, elapsed_sec() + 0.12) : min(pol_end, elapsed_sec() + 0.045);
      State st; st.init(starts[si].data());
      if (st.cost <= B) {
        run_vnd(st, false, elapsed_sec() + (slot - elapsed_sec()) * 0.55, false);
        run_lns(st, false, slot, rng, false);
        starts[si].fill(N); memcpy(&starts[si][1], &st.pi[1], sizeof(int) * N);
      }
    }
    if (has_best && edge_matters) rebuild_candidates(1.0 / max(1.0, (double)(Q_s + best_G)));
  }

  // Unified Adaptive Hybrid ILS: dynamically shifts budget between SA and VND+Exact-LNS!
  bool ap_won = (best_init_tag >= 20 && best_init_tag < 60) || (best_init_tag >= 120 && best_init_tag < 160);
  bool razor_b = (has_best && best_cost >= (i64)((long double)B * 0.992L));
  if (has_best && ((!ap_won && !has_pinned && !razor_b) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
    double burst = min(0.42, (TL - elapsed_sec()) * 0.28);
    if (burst > 0.04) {
      State st; st.init(best_pi.data());
      run_sa(st, elapsed_sec() + burst, rng, 0.55, 0.30);
      if (st.cost <= B && elapsed_sec() < TL - 0.05) {
        run_vnd(st, false, min(TL - 0.04, elapsed_sec() + 0.08), false);
      }
      if (edge_matters) rebuild_candidates(1.0 / max(1.0, (double)(Q_s + best_G)));
    }
  }
  double sa_floor = (ap_won || razor_b) ? 0.05 : (has_pinned ? 0.12 : 0.22);
  double sa_frac = (ap_won || razor_b) ? 0.10 : (has_pinned ? 0.24 : 0.45);
  State cur; cur.init(has_best ? best_pi.data() : inits[0].pi.data());
  i64 last_G = best_G; long double last_pts = best_pts; int stag = 0, rd = 0;
  double loop_end = TL - 0.01;
  double tier_t[] = {0.30, 0.70, 1.35};
  int tier_p[] = {0, 3, 7};
  while (elapsed_sec() < loop_end) {
    ++rd;
    double left = loop_end - elapsed_sec();
    if (left < 0.012) break;
    double sl = min(0.24, left), se = elapsed_sec() + sl;
    if (has_best) cur.init(best_pi.data());
    int ti = (rd - 1) % 3;
    int pstr = tier_p[ti] + (stag >= 3 ? min(10, stag) : 0);
    if (pstr > 0 && rd > 1) perturb(cur, rng, min(pstr, max(4, min(20, N / 8))));
    double eff_sa = (stag >= 3 && (rd % 3 == 0)) ? max(sa_frac, 0.42) : sa_frac;
    long double pre_sa = best_pts;
    if (eff_sa > 0.04) run_sa(cur, elapsed_sec() + sl * eff_sa, rng, tier_t[ti], 0.25);
    bool sa_imp = (has_best && best_pts > pre_sa + 1e-12L);
    long double pre_vl = best_pts;
    if (cur.cost <= B && elapsed_sec() < se) {
      run_vnd(cur, false, elapsed_sec() + (se - elapsed_sec()) * 0.50, stag >= 2 || rd == 1);
      run_lns(cur, false, se, rng, true);
    } else if (has_best && elapsed_sec() < se) {
      cur.init(best_pi.data());
      run_lns(cur, false, se, rng, true);
    }
    bool vl_imp = (has_best && best_pts > pre_vl + 1e-12L);
    if (sa_imp || (eff_sa >= 0.12 && vl_imp && pstr > 0)) sa_frac = min(0.65, sa_frac * 1.25 + 0.06);
    else if (eff_sa > 0.04) sa_frac = max(sa_floor, sa_frac * 0.78);
    if (vl_imp && !sa_imp && pstr == 0) sa_frac = max(sa_floor, sa_frac * 0.88);

    if (has_best && best_pts > last_pts + 1e-12L) {
      last_pts = best_pts; stag = 0;
      if (edge_matters && llabs(best_G - last_G) > max(2000LL, (Q_s + last_G) / 50)) {
        last_G = best_G; rebuild_candidates(1.0 / max(1.0, (double)(Q_s + best_G)));
      }
    } else {
      ++stag;
      if (has_best && elapsed_sec() < loop_end) {
        cur.init(best_pi.data());
        run_vnd(cur, false, min(loop_end, elapsed_sec() + 0.05), (stag % 2 == 0));
        run_lns(cur, false, min(loop_end, elapsed_sec() + 0.06), rng, true);
        if (best_pts > last_pts + 1e-12L) { last_pts = best_pts; stag = 0; }
      }
      if (stag >= 8) stag = 0;
    }
  }
  static int tpi[MAXN + 2];
  if (no_constraints && has_best) {
    memcpy(tpi, best_pi.data(), sizeof(int) * (N + 2));
    best_cyclic_rot(tpi); try_best_chk(tpi);
  }
  if (has_best) {
    i64 g, e, c; bool ok;
    if (!eval_orig(best_pi.data(), g, e, c, ok)) {
      has_best = false; for (const auto& cs : inits) if (try_best_chk(cs.pi.data())) break;
    }
  }
}

} // namespace sol

int main() {
  using namespace sol;
  G_START = Clock::now();
  static FastIn in;
  N = (int)in.i64n(); if (N <= 0) return 0;
  L0 = in.i64n(); B = in.i64n(); NW = (N + 63) >> 6; invB = 1.0 / (double)B;
  for (int i = 0; i < N; ++i) {
    Q_i[i] = in.milli(); O[i] = in.i64n(); P[i] = in.i64n(); Pout[i] = in.i64n();
    Q_s += Q_i[i]; C0 += P[i] * L0 + Pout[i] * O[i]; totO += O[i]; totP += P[i];
  }
  O[N] = P[N] = Pout[N] = Q_i[N] = 0; U_s = Q_s + 100000LL * (N - 1);
  for (int i = 0; i < N; ++i) { for (int j = 0; j < N; ++j) S_mat[i][j] = in.milli(); S_mat[i][N] = S_mat[N][i] = 0; }
  S_mat[N][N] = 0;
  for (int i = 0; i < N; ++i) { for (int j = 0; j < N; ++j) R_mat[i][j] = (int16_t)in.milli(); R_mat[i][N] = R_mat[N][i] = 0; }
  R_mat[N][N] = 0;
  M = (int)in.i64n(); orig_edges.resize(M);
  for (int i = 0; i < M; ++i) { int u = (int)in.i64n() - 1, v = (int)in.i64n() - 1; orig_edges[i] = {u, v}; tout[u].push_back(v); tin[v].push_back(u); }
  for (int i = 0; i < N; ++i) { origL[i] = L[i] = (int)in.i64n(); origR[i] = R[i] = (int)in.i64n(); }

  if (N == 1) { int p[3] = {1, 0, 1}; print_sol(p); return 0; }
  if (N == 2) { int p1[4] = {2, 0, 1, 2}, p2[4] = {2, 1, 0, 2}; try_best_chk(p1); try_best_chk(p2); print_sol(has_best ? best_pi.data() : p1); return 0; }

  Rng rng(0x2291A20261217ULL ^ (u64)(N * 1000003 + M) ^ (u64)B);
  for (int i = 0; i < N; ++i) zob[i] = rng.u64n();

  iota(smith_ord, smith_ord + N, 0); sort(smith_ord, smith_ord + N, smith_less);
  { i64 ctx = L0; smith_cost = 0; for (int i = 0; i < N; ++i) { int u = smith_ord[i]; smith_rk[u] = i; smith_cost += P[u] * ctx + Pout[u] * O[u]; ctx += O[u]; } }
  cost_matters = (double)totO * (double)totP * 0.1 * invB > 0.03;

  propagate(false, min(TL * 0.08, 0.25));

  i64 sw = 0; for (int i = 0; i < N; ++i) sw += R[i] - L[i] + 1;
  avg_win = (int)(sw / N); intervals_tight = (avg_win <= max(12, N / 5));
  max_active = 0;
  for (int k = 1; k <= N; ++k) { int c = 0; for (int i = 0; i < N; ++i) if (L[i] <= k && R[i] >= k) ++c; max_active = max(max_active, c); }
  no_win = true;
  for (int i = 0; i < N && no_win; ++i) if (origL[i] > 1 || origR[i] < N) no_win = false;
  no_constraints = !has_dag && no_win;

  double init_alpha = 1.0 / max(1.0, (double)(Q_s + 50000LL * (N - 1)));
  {
    double s1 = 0, s2 = 0, sd = 0, mn = 1e30, mx = -1e30; int cnt = 0, step = N > 200 ? 2 : 1;
    for (int i = 0; i < N; i += step) for (int j = i + 1; j < N; j += step) {
      double a = init_alpha * S_mat[i][j] - 2.0e-6 * R_mat[i][j], b = init_alpha * S_mat[j][i] - 2.0e-6 * R_mat[j][i];
      s1 += a + b; s2 += a * a + b * b; sd += fabs(a - b); mn = min({mn, a, b}); mx = max({mx, a, b}); cnt += 2;
    }
    if (cnt) {
      double m = s1 / cnt, sig = sqrt(max(0.0, s2 / cnt - m * m));
      w_spread = sig > 1e-12 ? sig : (mx - mn);
      sym_ratio = sig > 1e-12 ? clamp(1.0 - (sd / (cnt / 2)) / (1.5 * sig), 0.0, 1.0) : 0.0;
    }
  }
  bool edge_matters = (w_spread > 1e-12);
  if (!edge_matters) {
    for (int i = 0; i < N && !edge_matters; ++i) for (int j = 0; j < N; ++j) if (i != j && (S_mat[i][j] || R_mat[i][j])) { edge_matters = true; break; }
  }
  if (edge_matters) compute_meet_cost();
  else memset(meet_cost, 0, sizeof(meet_cost));

  if (N <= 18) {
    solve_parametric_dp(small_dp, min(TL * 0.55, 1.4));
    if (has_best && proved_exact) { print_sol(best_pi.data()); return 0; }
    if (N <= 16) {
      double as[] = {1e-2, 1e-3, 1e-4, 1e-5, 1e-6}; int tp[MAXN + 2]; i64 g, e, c;
      for (double a : as) if (elapsed_sec() < min(TL * 0.65, 1.5)) if (small_dp(a, 2e-6, invB, tp, g, e, c, TL)) try_best_chk(tp);
      if (has_best) {
        State st; st.init(best_pi.data());
        rebuild_candidates(1.0 / max(1.0, (double)(Q_s + best_G)));
        run_sa(st, min(TL * 0.85, elapsed_sec() + 0.15), rng, 1.0, 0.5);
        st.init(best_pi.data()); run_vnd(st, false, min(TL, elapsed_sec() + 0.08), true);
        print_sol(best_pi.data()); return 0;
      }
    }
  }

  if (max_active <= 14 && N > 18) {
    solve_parametric_dp(frontier_dp, min(TL * 0.45, 1.5));
    if (has_best && proved_exact) { print_sol(best_pi.data()); return 0; }
  }

  if (has_dag) compute_sidney(min(TL * 0.20, elapsed_sec() + 0.35));
  else for (int i = 0; i < N; ++i) sidney_rk[i] = smith_rk[i];

  vector<CS> inits;
  int tpi[MAXN + 2];
  double edf_cap = min(TL * 0.22, elapsed_sec() + 0.30);
  if (build_edf(tpi, true, edf_r_smith, nullptr, 0, edf_cap)) add_cand(inits, tpi, 1);
  if (build_edf(tpi, false, edf_l_smith, nullptr, 0, edf_cap)) add_cand(inits, tpi, 2);
  if (elapsed_sec() < edf_cap && build_edf(tpi, true, edf_smith_f, nullptr, 64, edf_cap)) add_cand(inits, tpi, 3);
  if (elapsed_sec() < edf_cap && build_edf(tpi, false, edf_smith_b, nullptr, 64, edf_cap)) add_cand(inits, tpi, 4);
  if (has_dag && elapsed_sec() < edf_cap) {
    if (build_edf(tpi, true, edf_sidney_f, nullptr, 64, edf_cap)) add_cand(inits, tpi, 5);
    if (elapsed_sec() < edf_cap && build_edf(tpi, false, edf_sidney_b, nullptr, 64, edf_cap)) add_cand(inits, tpi, 6);
  }

  i64 max_g_est = 0;
  for (int i = 0; i < N; ++i) { i32 mx = 0; for (int j = 0; j < N; ++j) if (!forbid_adj[i][j] && S_mat[i][j] > mx) mx = S_mat[i][j]; max_g_est += mx; }
  double alpha_ap = 1.0 / max(1.0, (double)(Q_s + max_g_est));
  if (edge_matters) rebuild_candidates(alpha_ap);

  if (edge_matters) {
    double cws[] = {0.0, 0.25, 1.0, 4.0, 16.0};
    for (int wi = 0; wi < 5 && elapsed_sec() < TL * 0.22; ++wi) {
      if (!cost_matters && wi >= 2) break;
      EdfGrd ctx{alpha_ap, cws[wi]};
      if (build_edf(tpi, true, edf_greedy, &ctx, 32, TL * 0.25)) add_cand(inits, tpi, 10 + wi);
    }
  }

  double ap_cap = min(TL * 0.30, elapsed_sec() + 0.50);
  vector<pair<int, int>> ap_seed_pure, ap_seed_win;
  if (edge_matters && elapsed_sec() < ap_cap) phase_ap(inits, alpha_ap, max_g_est, ap_cap, ap_seed_pure, ap_seed_win);
  phase_mf_beam_p0(inits, alpha_ap, edge_matters, ap_seed_pure, ap_seed_win, rng);
  phase_ils(inits, alpha_ap, edge_matters, rng);
  print_sol(has_best ? best_pi.data() : inits[0].pi.data());
  return 0;
}
