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
i64 L0, B, C0, totO, totP, smith_cost = 0, dag_pair_lb = 0, Q_s = 0, U_s = 0;
double invB = 0.0, mu_lam = 0.0;
inline double cur_mu() { return (1.0 + mu_lam) * invB; }
i32 Q_i[MAXN + 1], S_mat[MAXN + 1][MAXN + 1];
int16_t R_mat[MAXN + 1][MAXN + 1];
i64 O[MAXN + 1], P[MAXN + 1], Pout[MAXN + 1], forced_ex[MAXN];
int origL[MAXN], origR[MAXN], L[MAXN], R[MAXN];
vector<pair<int, int>> orig_edges;

Bits anc[MAXN], desc_[MAXN];
bool forbid_adj[MAXN][MAXN], is_pinned[MAXN], pos_pinned[MAXN + 2];
vector<int> tout[MAXN], tin[MAXN], topo, unpinned_pos;
vector<pair<int, int>> unpinned_spans;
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
array<int, MAXN + 2> best_pi;
i64 best_G = -1, best_E = 0, best_cost = numeric_limits<i64>::max();
long double best_pts = -1.0L;
double best_fast = -1e30;

int cd_two = 0, cd_cyc3 = 0, cd_dag = 0, cd_3opt = 0;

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
inline double g_alpha(i64 g) { return 1.0 / max(1.0, (double)(Q_s + g)); }
inline double e_val(int u, int v, double al) { return al * S_mat[u][v] - 2.0e-6 * R_mat[u][v]; }
inline bool acc_cand(i64 ng, i64 ne, i64 nc, i64 bg, i64 be, i64 bc, bool pc) { return pc ? (nc < bc) : (nc <= B && (bc > B || better_val(ng, ne, nc, bg, be, bc))); }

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
  memset(pos_pinned, 0, sizeof(bool) * (N + 2));
  has_dag = false; pinned_cnt = 0;
  for (int u = 0; u < N; ++u) {
    if (is_pinned[u]) { ++pinned_cnt; if (L[u] >= 1 && L[u] <= N) pos_pinned[L[u]] = true; }
    for (int wi = 0; wi < NW; ++wi) for (u64 m = desc_[u].w[wi]; m; m &= m - 1) {
      int v = (wi << 6) | __builtin_ctzll(m);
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
    for (int wi = 0; wi < NW; ++wi) for (u64 m = desc_[u].w[wi]; m; m &= m - 1) {
      int v = (wi << 6) | __builtin_ctzll(m);
      if (smith_rk[v] < smith_rk[u]) fe += O[u] * P[v] - O[v] * P[u];
    }
    forced_ex[u] = fe;
    dag_pair_lb += fe;
  }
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
    for (int d = 0; d < 2; ++d) for (int v = 0; v < N; ++v) {
      int mn = N + 1, mx = 0;
      const Bits& bs = d ? desc_[v] : anc[v];
      for (int wi = 0; wi < NW; ++wi) for (u64 m = bs.w[wi]; m; m &= m - 1) { int k = (d ? R : L)[(wi << 6) | __builtin_ctzll(m)]; ++cnt[k]; mn = min(mn, k); mx = max(mx, k); }
      if (mx >= mn) {
        if (!d) { int cur = 0; for (int k = mn; k <= mx; ++k) if (cnt[k]) { cur = max(cur, k - 1) + cnt[k]; cnt[k] = 0; } if (L[v] < cur + 1) { L[v] = cur + 1; chg = true; } }
        else { int cur = N + 1; for (int k = mx; k >= mn; --k) if (cnt[k]) { cur = min(cur, k + 1) - cnt[k]; cnt[k] = 0; } if (R[v] > cur - 1) { R[v] = cur - 1; chg = true; } }
      }
    }
    static int p2[MAXN + 2][MAXN + 2];
    for (int a = 1; a <= N; ++a) memset(p2[a] + 1, 0, sizeof(int) * N);
    for (int i = 0; i < N; ++i) ++p2[L[i]][R[i]];
    for (int a = N; a >= 1; --a) for (int b = 1; b <= N; ++b)
      p2[a][b] += (a < N ? p2[a + 1][b] : 0) + (b > 1 ? p2[a][b - 1] : 0) - (a < N && b > 1 ? p2[a + 1][b - 1] : 0);
    for (int a = 1; a <= N; ++a) for (int b = a; b <= N; ++b) {
      int in = p2[a][b];
      if (in == b - a + 1 && in < N && (p2[1][b] - (a > 1 ? p2[1][a - 1] : 0) > in || p2[a][N] - (b < N ? p2[b + 1][N] : 0) > in))
        for (int j = 0; j < N; ++j) if (L[j] < a || R[j] > b) {
          if (L[j] >= a && L[j] <= b) { L[j] = b + 1; chg = true; }
          if (R[j] >= a && R[j] <= b) { R[j] = a - 1; chg = true; }
        }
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
  static int ord[MAXN], rk[MAXN];
  if (has_dag) {
    for (int i = 0; i < N; ++i) { rk[i] = sidney_rk[i]; ord[sidney_rk[i]] = i; }
  } else {
    for (int i = 0; i < N; ++i) { ord[i] = smith_ord[i]; rk[i] = smith_rk[i]; }
  }
  sm_prefO[0] = sm_prefP[0] = 0;
  for (int i = 0; i < N; ++i) { int u = ord[i]; sm_prefO[i + 1] = sm_prefO[i] + O[u]; sm_prefP[i + 1] = sm_prefP[i] + P[u]; }
  auto cat = [&](int u, int k) -> i64 { return P[u] * sm_prefO[k] + O[u] * (totP - sm_prefP[k]); };
  static i64 base[MAXN];
  for (int u = 0; u < N; ++u) base[u] = cat(u, rk[u]);
  for (int u = 0; u < N; ++u) {
    meet_cost[u][u] = 0.0f;
    for (int v = 0; v < N; ++v) if (u != v) {
      int lwin = max(L[u], L[v] - 1) - 1, rwin = min(R[u], R[v] - 1) - 1;
      i64 best_d;
      if (!has_dag) {
        i64 os = O[u] + O[v], ps = P[u] + P[v];
        int lo = 0, hi = N;
        while (lo < hi) { int mid = (lo + hi) >> 1; int x = ord[mid]; if (os * P[x] <= ps * O[x]) hi = mid; else lo = mid + 1; }
        if (lwin <= rwin) lo = clamp(lo, max(0, lwin), min(N, rwin));
        best_d = max(0LL, cat(u, lo) - base[u]) + max(0LL, cat(v, lo) - base[v]);
      } else {
        int cands[3] = {rk[u], rk[v], (rk[u] + rk[v]) >> 1};
        best_d = 1LL << 62;
        for (int lo : cands) {
          if (lwin <= rwin) lo = clamp(lo, max(0, lwin), min(N, rwin));
          i64 d = max(0LL, cat(u, lo) - base[u]) + max(0LL, cat(v, lo) - base[v]);
          if (d < best_d) best_d = d;
        }
      }
      meet_cost[u][v] = (float)((double)(best_d + max(0LL, O[u] * P[v] - O[v] * P[u]) / 2) * invB);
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
    for (int u : t) sidney_rk[u] = nr++;
    return;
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
    for (int u : t) sidney_rk[u] = nr++;
    return;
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
NOINL bool hungarian_rect(int nr, int nc, const vector<double>& ad, vector<int>& r2c, double tcap = 1e9,
                          vector<double>* du = nullptr, vector<double>* dv = nullptr) {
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
  if (du) { du->resize(nr); for (int i = 0; i < nr; ++i) (*du)[i] = mn + (double)u[i + 1] / (double)SCALE * span; }
  if (dv) { dv->resize(nc); for (int j = 0; j < nc; ++j) (*dv)[j] = (double)v[j + 1] / (double)SCALE * span; }
  return true;
}

NOINL void rebuild_candidates(double alpha) {
  i64 c_ref = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb);
  double cb = (double)c_ref * invB;
  double cpen = (cb > 0.65) ? min(3.5, 0.85 * sqrt(1.0 + mu_lam)) : ((cb > 0.10) ? 0.35 : 0.02);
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
        double w = e_val(a, b, alpha) - cpen * meet_cost[a][b];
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
        for (auto& kv : tmp) { int v = kv.second, a = od ? u : v, b = od ? v : u; kv.first = -(e_val(a, b, alpha)); }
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
  bool rev_dirty = false;
  NOINL void init(const int* a) { pi[0] = pi[N + 1] = N; memcpy(pi + 1, a + 1, sizeof(int) * N); rebuild_all(); }
  NOINL void rebuild_all() {
    pO[0] = pP[0] = pOP[0] = pD[0] = pRG[0] = pRG[1] = pRE[0] = pRE[1] = 0;
    i64 ctx = L0, c = 0, g = 0, e = 0;
    for (int k = 1; k <= N; ++k) {
      int a = pi[k]; c += P[a] * ctx + Pout[a] * O[a]; ctx += O[a];
      if (k < N) { g += S_mat[a][pi[k + 1]]; e += R_mat[a][pi[k + 1]]; }
    }
    G = g; E = e; cost = c; rebuild_from(1);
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
    if (sym_ratio > 0.35) { rebuild_from(lo); return; }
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
    int lx = b - a + 1, ly = c - b;
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; }
    return true;
  }
  NOINL bool can_rev(int a, int b) const {
    for (int k = a; k <= b; ++k) { int np = a + b - k; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) if (pos[w] <= b) return false;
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
  NOINL void app_swap1(int a, int b, i64 dg, i64 de, i64 dc) { swap(pi[a], pi[b]); G += dg; E += de; cost += dc; rebuild_range(a, b); }
  NOINL void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) { rotate(pi + a, pi + b + 1, pi + c + 1); G += dg; E += de; cost += dc; rebuild_range(a, c); }
  NOINL void app_rev(int a, int b, i64 dg, i64 de, i64 dc) { reverse(pi + a, pi + b + 1); G += dg; E += de; cost += dc; rebuild_range(a, b); }
  NOINL void app_rev_shift(int a, int b, int c, i64 dg, i64 de, i64 dc) {
    reverse(pi + a, pi + b + 1);
    if (c > b) rotate(pi + a, pi + b + 1, pi + c + 1);
    else rotate(pi + c, pi + a, pi + b + 1);
    G += dg; E += de; cost += dc; rebuild_range(min(a, c), max(b, c));
  }
};

inline void ae(int u, int v, int sg, i64& dg, i64& de) { dg += sg * S_mat[u][v]; de += sg * R_mat[u][v]; }
inline void ev_swap1(const State& s, int a, int b, i64& dg, i64& de, i64& dc) {
  const int* pi = s.pi; int u = pi[a], v = pi[b];
  dc = (O[v] - O[u]) * (s.pP[b - 1] - s.pP[a]) + (P[u] - P[v]) * (s.pO[b - 1] - s.pO[a]) + O[v] * P[u] - O[u] * P[v]; dg = de = 0;
  ae(pi[a - 1], v, 1, dg, de); ae(u, pi[b + 1], 1, dg, de); ae(pi[a - 1], u, -1, dg, de); ae(v, pi[b + 1], -1, dg, de);
  if (a + 1 == b) { ae(v, u, 1, dg, de); ae(u, v, -1, dg, de); }
  else { ae(v, pi[a + 1], 1, dg, de); ae(pi[b - 1], u, 1, dg, de); ae(u, pi[a + 1], -1, dg, de); ae(pi[b - 1], v, -1, dg, de); }
}
inline void ev_shift_r(const State& s, int a, int b, int c, i64& dg, i64& de, i64& dc) {
  const int* pi = s.pi; dg = de = 0;
  dc = (s.pO[c] - s.pO[b]) * (s.pP[b] - s.pP[a - 1]) - (s.pO[b] - s.pO[a - 1]) * (s.pP[c] - s.pP[b]);
  ae(pi[a - 1], pi[b + 1], 1, dg, de); ae(pi[c], pi[a], 1, dg, de); ae(pi[b], pi[c + 1], 1, dg, de);
  ae(pi[a - 1], pi[a], -1, dg, de); ae(pi[b], pi[b + 1], -1, dg, de); ae(pi[c], pi[c + 1], -1, dg, de);
}
inline void ev_rev(const State& s, int a, int b, i64& dg, i64& de, i64& dc) {
  s.rev_int(a, b, dg, de, dc);
  ae(s.pi[a - 1], s.pi[b], 1, dg, de); ae(s.pi[a], s.pi[b + 1], 1, dg, de);
  ae(s.pi[a - 1], s.pi[a], -1, dg, de); ae(s.pi[b], s.pi[b + 1], -1, dg, de);
}
inline void ev_rev_shift(const State& s, int a, int b, int c, i64& dg, i64& de, i64& dc) {
  s.rev_int(a, b, dg, de, dc); const int* pi = s.pi;
  i64 oX = s.pO[b] - s.pO[a - 1], pX = s.pP[b] - s.pP[a - 1];
  if (c > b) {
    dc += (s.pO[c] - s.pO[b]) * pX - oX * (s.pP[c] - s.pP[b]);
    ae(pi[a - 1], pi[b + 1], 1, dg, de); ae(pi[c], pi[b], 1, dg, de); ae(pi[a], pi[c + 1], 1, dg, de);
    ae(pi[a - 1], pi[a], -1, dg, de); ae(pi[b], pi[b + 1], -1, dg, de); ae(pi[c], pi[c + 1], -1, dg, de);
  } else {
    dc += oX * (s.pP[a - 1] - s.pP[c - 1]) - (s.pO[a - 1] - s.pO[c - 1]) * pX;
    ae(pi[c - 1], pi[b], 1, dg, de); ae(pi[a], pi[c], 1, dg, de); ae(pi[a - 1], pi[b + 1], 1, dg, de);
    ae(pi[c - 1], pi[c], -1, dg, de); ae(pi[a - 1], pi[a], -1, dg, de); ae(pi[b], pi[b + 1], -1, dg, de);
  }
}
// 2-Way Symmetric / Balanced Cost-Aware AP-Blend Reduced Edge Weights (exact constant-sum potential)
static double rw_gl[MAXN + 1][MAXN + 1];
static float drwT[MAXN + 1][MAXN + 1];
NOINL void build_reduced_w(double alpha, double beta, double mc_w = 0.0, bool use_ap = false, double tcap = 1e9) {
  static double r1[MAXN + 1], c1[MAXN + 1], r2[MAXN + 1], c2[MAXN + 1], ru[MAXN + 1], cv[MAXN + 1];
  for (int i = 0; i <= N; ++i) r1[i] = c1[i] = r2[i] = c2[i] = -1e18;
  auto ew = [&](int u, int v) { return (u == N || v == N) ? 0.0 : (alpha * S_mat[u][v] - beta * R_mat[u][v]); };
  auto ewm = [&](int u, int v) { return (u == N || v == N) ? 0.0 : (alpha * S_mat[u][v] - beta * R_mat[u][v] - mc_w * meet_cost[u][v]); };
  auto ok = [&](int u, int v) { return u == N ? (v < N && L[v] <= 1) : (v == N ? (u < N && R[u] >= N) : !forbid_adj[u][v]); };
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) { double w = ewm(u, v); r1[u] = max(r1[u], w); c2[v] = max(c2[v], w); }
  for (int i = 0; i <= N; ++i) { if (r1[i] < -1e17) r1[i] = 0.0; if (c2[i] < -1e17) c2[i] = 0.0; }
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) { double w = ewm(u, v); c1[v] = max(c1[v], w - r1[u]); r2[u] = max(r2[u], w - c2[v]); }
  for (int i = 0; i <= N; ++i) { if (c1[i] < -1e17) c1[i] = 0.0; if (r2[i] < -1e17) r2[i] = 0.0; ru[i] = 0.5 * (r1[i] + r2[i]); cv[i] = 0.5 * (c1[i] + c2[i]); }
  if (use_ap && N >= 6 && elapsed_sec() < tcap) {
    int sz = N + 1; vector<double> m1((size_t)sz * sz, 1e18), m2((size_t)sz * sz, 1e18), du1, dv1, du2, dv2;
    for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) if (ok(u, v)) { double c = -ewm(u, v); m1[(size_t)u * sz + v] = c; m2[(size_t)v * sz + u] = c; }
    vector<int> r2c;
    if (hungarian_rect(sz, sz, m1, r2c, tcap, &du1, &dv1) && hungarian_rect(sz, sz, m2, r2c, tcap, &du2, &dv2)) {
      bool sane = true;
      for (int i = 0; i < sz; ++i) if (fabs(du1[i]) > 1e6 || fabs(dv1[i]) > 1e6 || fabs(du2[i]) > 1e6 || fabs(dv2[i]) > 1e6) { sane = false; break; }
      if (sane) for (int i = 0; i <= N; ++i) {
        ru[i] = 0.5 * ru[i] - 0.25 * (du1[i] + dv2[i]);
        cv[i] = 0.5 * cv[i] - 0.25 * (dv1[i] + du2[i]);
      }
    }
  }
  for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v) {
    double w = ew(u, v) - ru[u] - cv[v];
    rw_gl[u][v] = w; drwT[v][u] = (float)w;
  }
}

static Bits s_gin[MAXN], s_gout[MAXN];
static vector<int> s_gout_ls[MAXN], s_gin_ls[MAXN];
static float spen_in[MAXN], spen_out[MAXN];

NOINL bool build_strand_masks(double alpha, double beta) {
  int sc = 0;
  vector<double> vals; vals.reserve(N);
  for (int w = 0; w < N; ++w) {
    s_gin[w].reset(); s_gout[w].reset(); spen_in[w] = spen_out[w] = 0.0f;
    s_gout_ls[w].clear(); s_gin_ls[w].clear();
  }
  auto ew = [&](int u, int v) { return alpha * S_mat[u][v] - beta * R_mat[u][v]; };
  for (int w = 0; w < N; ++w) {
    bool sp = false;
    if (L[w] > 1) {
      vals.clear();
      for (int u = 0; u < N; ++u) if (!forbid_adj[u][w]) vals.push_back(ew(u, w));
      int nv = (int)vals.size();
      if (nv >= 10) {
        int md = nv / 2; nth_element(vals.begin(), vals.begin() + md, vals.end());
        double mx = *max_element(vals.begin() + md, vals.end()), gap = mx - vals[md];
        if (gap > 1e-6) {
          double thr = mx - 0.45 * gap; int cnt = 0;
          for (int u = 0; u < N; ++u) if (!forbid_adj[u][w] && ew(u, w) >= thr) ++cnt;
          if (cnt >= 1 && cnt <= min(14, nv / 6)) {
            for (int u = 0; u < N; ++u) if (!forbid_adj[u][w] && ew(u, w) >= thr) s_gin[w].set(u);
            spen_in[w] = (float)(0.80 * gap); sp = true;
          }
        }
      }
    }
    if (R[w] < N) {
      vals.clear();
      for (int v = 0; v < N; ++v) if (!forbid_adj[w][v]) vals.push_back(ew(w, v));
      int nv = (int)vals.size();
      if (nv >= 10) {
        int md = nv / 2; nth_element(vals.begin(), vals.begin() + md, vals.end());
        double mx = *max_element(vals.begin() + md, vals.end()), gap = mx - vals[md];
        if (gap > 1e-6) {
          double thr = mx - 0.45 * gap; int cnt = 0;
          for (int v = 0; v < N; ++v) if (!forbid_adj[w][v] && ew(w, v) >= thr) ++cnt;
          if (cnt >= 1 && cnt <= min(14, nv / 6)) {
            for (int v = 0; v < N; ++v) if (!forbid_adj[w][v] && ew(w, v) >= thr) s_gout[w].set(v);
            spen_out[w] = (float)(0.80 * gap); sp = true;
          }
        }
      }
    }
    if (sp) ++sc;
  }
  if (sc < max(8, N / 4)) return false;
  for (int w = 0; w < N; ++w) {
    if (spen_in[w] > 0.0f) for (int wi = 0; wi < NW; ++wi) for (u64 m = s_gin[w].w[wi]; m; m &= m - 1) s_gout_ls[(wi << 6) | __builtin_ctzll(m)].push_back(w);
    if (spen_out[w] > 0.0f) for (int wi = 0; wi < NW; ++wi) for (u64 m = s_gout[w].w[wi]; m; m &= m - 1) s_gin_ls[(wi << 6) | __builtin_ctzll(m)].push_back(w);
  }
  return true;
}

NOINL void build_pav_from_sid() {
  i64 ctx = L0, sc = 0;
  for (int i = 0; i < N; ++i) { int u = sid_ord[i]; sc += P[u] * ctx + Pout[u] * O[u]; ctx += O[u]; }
  struct PBlk { int l, r; double sO, sP; };
  vector<PBlk> stk; stk.reserve(N);
  for (int i = 0; i < N; ++i) {
    int u = sid_ord[i];
    stk.push_back({i, i, (double)O[u], (double)P[u]});
    while (stk.size() >= 2) {
      auto& a = stk[stk.size() - 2]; auto& b = stk.back();
      if (a.sO * b.sP > b.sO * a.sP) { a.r = b.r; a.sO += b.sO; a.sP += b.sP; stk.pop_back(); }
      else break;
    }
  }
  bool diff = false;
  for (const auto& blk : stk) {
    double rat = blk.sP > 0.0 ? blk.sO / blk.sP : 0.0;
    for (int i = blk.l; i <= blk.r; ++i) {
      int u = sid_ord[i];
      pavO[u] = blk.sP > 0.0 ? rat * (double)P[u] : (double)O[u];
      if (fabs(pavO[u] - (double)O[u]) > 1e-6 * max(1.0, (double)O[u])) diff = true;
    }
  }
  has_pav_diff = diff && (sc > dag_pair_lb + max(1LL, B / 25));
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
  if (has_dag && cost_matters) build_pav_from_sid();
}

struct U64Map {
  int sz = 0, st = 0, cnt = 0;
  vector<u64> hk; vector<int> hv, hts;
  void init(int cap) { sz = 1; while (sz < cap) sz <<= 1; hk.assign(sz, 0); hv.assign(sz, 0); hts.assign(sz, 0); st = 1; cnt = 0; }
  void clear() { ++st; cnt = 0; }
  void grow() {
    vector<u64> ok = std::move(hk); vector<int> ov = std::move(hv), ot = std::move(hts);
    int osz = sz, ost = st; sz <<= 1; int msk = sz - 1;
    hk.assign(sz, 0); hv.assign(sz, 0); hts.assign(sz, 0); st = 1;
    for (int i = 0; i < osz; ++i) if (ot[i] == ost) {
      int p = (int)(((ok[i] ^ (ok[i] >> 30)) * 0xbf58476d1ce4e5b9ULL) & msk);
      while (hts[p] == 1) p = (p + 1) & msk;
      hts[p] = 1; hk[p] = ok[i]; hv[p] = ov[i];
    }
  }
  int get_or_put(u64 key, int nval) {
    if (cnt * 2 + 4 >= sz) grow();
    int msk = sz - 1, p = (int)(((key ^ (key >> 30)) * 0xbf58476d1ce4e5b9ULL) & msk);
    while (hts[p] == st) { if (hk[p] == key) return hv[p]; p = (p + 1) & msk; }
    hts[p] = st; hk[p] = key; hv[p] = nval; ++cnt; return -1;
  }
};

// Unified Ideal-Grouped Frontier DP / Beam (u64 exact fast path for ma<=64, Bits ideal-grouped path for ma>64)
// Supports AP50(mc) duals, exact telescoping Stranded-Node potential, Hall lookahead, PAV-Sidney cost, and backward isomorphism.
NOINL bool frontier_beam(double alpha, double beta, double mu, int BW, bool hp,
                         int* opi, i64& og, i64& oe, i64& oc, double tcap,
                         bool* uo = nullptr, double mc_w = 0.0, bool use_ap = false, bool bwd = false) {
  if (uo) *uo = false;
  struct FlipGuard {
    bool active;
    explicit FlipGuard(bool b) : active(b) { if (active) flip_problem(); }
    void undo() { if (active) { flip_problem(); active = false; } }
    ~FlipGuard() { undo(); }
  } fg(bwd);
  vector<vector<int>> act(N + 2); int ma = 0;
  for (int k = 1; k <= N; ++k) {
    for (int i = 0; i < N; ++i) { int u = smith_ord[i]; if (L[u] <= k && R[u] >= k) act[k].push_back(u); }
    ma = max(ma, (int)act[k].size());
  }
  bool wide = (ma > 64);
  build_reduced_w(alpha, beta, mc_w, use_ap, tcap);
  bool use_strand = hp && build_strand_masks(alpha, beta);
  bool need_us = wide || use_strand;
  bool uhp = hp && cost_matters && (B >= dag_pair_lb); i64 mi = B - dag_pair_lb;
  bool use_pav = hp && cost_matters && has_pav_diff;
  static Bits must_cum[MAXN + 2], ac_m[MAXN + 2]; static bool must_has[MAXN + 2];
  Bits all_m; all_m.reset();
  if (need_us) {
    for (int k = 1; k <= N + 1; ++k) { must_cum[k].reset(); ac_m[k].reset(); must_has[k] = false; }
    for (int u = 0; u < N; ++u) { all_m.set(u); must_has[R[u]] = true; for (int k = R[u]; k <= N; ++k) must_cum[k].set(u); for (int k = L[u]; k <= R[u]; ++k) ac_m[k].set(u); }
  }
  struct FId { u64 m, h; double bs; int off, cnt; };
  struct FEn { double sc; i64 inv; int16_t ls; int nx, pr; };
  Bits zbits; zbits.reset();
  vector<FId> ci = {{0ULL, 0ULL, 0.0, 0, 1}}, ni;
  vector<Bits> ci_us, ni_us; if (need_us) ci_us.push_back(zbits);
  vector<FEn> ce = {{0.0, 0, (int16_t)N, -1, -1}}, ne;
  vector<vector<int16_t>> pnd(N + 2); vector<vector<int>> ppr(N + 2);
  U64Map m1, m2; m1.init(max(512, BW * 4)); m2.init(max(1024, BW * 8));
  static int px[MAXN], c_bp[MAXN], act_idx[MAXN]; static i64 pOg[MAXN + 1], pPg[MAXN + 1], bO[MAXN], bP[MAXN], dci[MAXN], c_bi[MAXN];
  static double dci_sc[MAXN], c_bv[MAXN], es_sc[64];
  int kp = wide ? 4 : (BW >= 2500 ? 6 : 8), max_br = wide ? (use_strand ? 10 : 12) : 64;
  bool cap = wide;
  vector<pair<double, int>> cands, ord, el; cands.reserve(N);
  for (int k = 1; k <= N; ++k) {
    if ((k & 7) == 0 && elapsed_sec() > tcap) return false;
    int ak = (int)act[k].size(), an = (int)act[k + 1].size(); if (!ak) return false;
    u64 fm = (!wide && ak == 64) ? ~0ULL : (!wide ? ((1ULL << ak) - 1ULL) : 0ULL);
    u64 fm1 = 0, fm2 = 0, fm3 = 0, am[64]; int nb[64];
    if (!wide) {
      for (int u : act[k]) px[u] = -1;
      for (int j = 0; j < an; ++j) px[act[k + 1][j]] = j;
      for (int i = 0; i < ak; ++i) {
        int u = act[k][i]; nb[i] = px[u];
        if (R[u] == k) fm1 |= 1ULL << i;
        if (R[u] == k + 1) fm2 |= 1ULL << i;
        if (R[u] <= k + 2) fm3 |= 1ULL << i;
        u64 a = 0; for (int j = 0; j < ak; ++j) if (anc[u].test(act[k][j])) a |= 1ULL << j;
        am[i] = a;
      }
    } else {
      for (int i = 0; i < ak; ++i) act_idx[act[k][i]] = i;
    }
    if (cost_matters) {
      pOg[0] = pPg[0] = 0;
      for (int i = 0; i < N; ++i) { int u = smith_ord[i]; pOg[i + 1] = pOg[i] + (L[u] > k ? O[u] : 0); pPg[i + 1] = pPg[i] + (L[u] > k ? P[u] : 0); }
      for (int i = 0; i < ak; ++i) { int r = smith_rk[act[k][i]]; bO[i] = pOg[r]; bP[i] = pPg[r]; }
    }
    pnd[k - 1].resize(ce.size()); ppr[k - 1].resize(ce.size());
    for (size_t i = 0; i < ce.size(); ++i) { pnd[k - 1][i] = ce[i].ls; ppr[k - 1][i] = ce[i].pr; }
    ni.clear(); ne.clear(); if (need_us) ni_us.clear(); m1.clear(); m2.clear();
    int dmax = min(wide ? 12 : 3, N - k);
    for (size_t idi = 0; idi < ci.size(); ++idi) {
      const auto& id = ci[idi];
      int ec = id.cnt; if (!ec) continue;
      Bits rem, cmb;
      if (need_us) for (int wi = 0; wi < NW; ++wi) rem.w[wi] = all_m.w[wi] & ~ci_us[idi].w[wi];
      u64 m = id.m, un = 0, cm = 0, bm = 0;
      bool dead = false;
      if (!wide) {
        un = fm ^ m; u64 f1 = fm1 & un; if (f1 & (f1 - 1)) continue;
        cm = f1 ? f1 : un;
        if (!f1 && k < N) { u64 f2 = fm2 & un; int c2 = __builtin_popcountll(f2); if (c2 > 2) continue; if (c2 == 2) cm &= f2; }
        if (!f1 && k + 1 < N) { u64 f3 = fm3 & un; int c3 = __builtin_popcountll(f3); if (c3 > 3) continue; if (c3 == 3) cm &= f3; }
        if (!cm) continue;
        for (u64 x = m; x; x &= x - 1) { int i = __builtin_ctzll(x); if (nb[i] >= 0) bm |= 1ULL << nb[i]; }
      } else {
        for (int wi = 0; wi < NW; ++wi) cmb.w[wi] = ac_m[k].w[wi] & rem.w[wi];
        for (int d = 0; d <= dmax; ++d) if (d == 0 || must_has[k + d]) {
          int c = 0; for (int wi = 0; wi < NW; ++wi) c += __builtin_popcountll(must_cum[k + d].w[wi] & rem.w[wi]);
          if (c > d + 1) { dead = true; break; }
          if (c == d + 1) { for (int wi = 0; wi < NW; ++wi) cmb.w[wi] &= must_cum[k + d].w[wi]; break; }
        }
        if (dead) continue;
      }
      if (cost_matters) {
        i64 cO = 0, cP = 0;
        if (!wide) {
          for (u64 x = un; x; x &= x - 1) { int i = __builtin_ctzll(x), u = act[k][i]; dci[i] = O[u] * (bP[i] + cP) - P[u] * (bO[i] + cO) - forced_ex[u]; cO += O[u]; cP += P[u]; }
        } else {
          for (int i = 0; i < ak; ++i) { int u = act[k][i]; if (rem.test(u)) { dci[i] = O[u] * (bP[i] + cP) - P[u] * (bO[i] + cO) - forced_ex[u]; cO += O[u]; cP += P[u]; } }
        }
        if (use_pav) {
          i64 rO = 0, rP = 0; double rPO = 0.0;
          for (int i = 0; i < N; ++i) {
            int u = sid_ord[i];
            if (rem.test(u)) {
              dci_sc[u] = 0.55 * (double)(O[u] * rP - P[u] * rO) + 0.45 * (pavO[u] * (double)rP - (double)P[u] * rPO);
              rO += O[u]; rP += P[u]; rPO += pavO[u];
            }
          }
        }
      }
      const FEn* ep = &ce[id.off];
      for (int t = 0; t < ec; ++t) {
        double sc = ep[t].sc;
        if (use_strand && ep[t].ls < N) {
          for (int w : s_gout_ls[ep[t].ls]) if (rem.test(w) && !s_gin[w].hit(rem, NW)) sc -= spen_in[w];
        }
        es_sc[t] = sc;
      }
      auto eval_pk = [&](int pk, double& bv, i64& bi, int& bp) -> bool {
        int u = act[k][pk]; i64 du = cost_matters ? dci[pk] : 0;
        double cp = cost_matters ? mu * (use_pav ? dci_sc[u] : (double)du) : 0.0;
        double u_dh = 0.0;
        if (use_strand) {
          if (spen_in[u] > 0.0f && !s_gin[u].hit(rem, NW)) u_dh += spen_in[u];
          if (spen_out[u] > 0.0f && !s_gout[u].hit(rem, NW)) u_dh += spen_out[u];
          rem.clr(u);
          for (int w : s_gin_ls[u]) if (rem.test(w) && !s_gout[w].hit(rem, NW)) u_dh -= spen_out[w];
          rem.set(u);
        }
        double ex = (k == N ? rw_gl[u][N] : 0.0) - cp + u_dh;
        const float* drw = drwT[u];
        bv = -1e30; bi = 0; bp = -1;
        for (int t = 0; t < ec; ++t) {
          if (uhp && ep[t].inv + du > mi) continue;
          double v = es_sc[t] + (double)drw[ep[t].ls] + ex;
          if (v > bv) { bv = v; bi = ep[t].inv + du; bp = id.off + t; }
        }
        return bp >= 0;
      };
      auto push_pk = [&](int pk, double bv, i64 bi, int bp) {
        int u = act[k][pk];
        u64 nm = !wide ? (bm | (nb[pk] >= 0 ? (1ULL << nb[pk]) : 0ULL)) : 0ULL;
        u64 nh = id.h ^ zob[u], key = !wide ? nm : nh;
        int ii = m1.get_or_put(key, (int)ni.size());
        if (ii < 0) {
          ii = (int)ni.size(); ni.push_back({nm, nh, bv, -1, 0});
          if (need_us) { Bits nus = ci_us[idi]; nus.set(u); ni_us.push_back(nus); }
        }
        int ei = m2.get_or_put(((u64)ii << 10) | (u64)u, (int)ne.size());
        if (ei < 0) { ei = (int)ne.size(); ne.push_back({bv, bi, (int16_t)u, ni[ii].off, bp}); ni[ii].off = ei; ++ni[ii].cnt; }
        else if (bv > ne[ei].sc) { ne[ei].sc = bv; ne[ei].inv = bi; ne[ei].pr = bp; }
        if (bv > ni[ii].bs) ni[ii].bs = bv;
      };
      if (!wide) {
        for (u64 x = cm; x; x &= x - 1) {
          int pk = __builtin_ctzll(x); if ((m & am[pk]) != am[pk]) continue;
          double bv; i64 bi; int bp;
          if (eval_pk(pk, bv, bi, bp)) push_pk(pk, bv, bi, bp);
        }
      } else {
        cands.clear();
        const Bits& us = ci_us[idi];
        for (int wi = 0; wi < NW; ++wi) for (u64 x = cmb.w[wi]; x; x &= x - 1) {
          int u = (wi << 6) | __builtin_ctzll(x);
          bool rdy = true; for (int w : tin[u]) if (!us.test(w)) { rdy = false; break; }
          if (!rdy) continue;
          int pk = act_idx[u]; double bv; i64 bi; int bp;
          if (eval_pk(pk, bv, bi, bp)) { c_bv[pk] = bv; c_bi[pk] = bi; c_bp[pk] = bp; cands.emplace_back(-bv, pk); }
        }
        int tk = min(max_br, (int)cands.size());
        if (tk < (int)cands.size()) nth_element(cands.begin(), cands.begin() + tk, cands.end());
        for (int z = 0; z < tk; ++z) { int pk = cands[z].second; push_pk(pk, c_bv[pk], c_bi[pk], c_bp[pk]); }
      }
    }
    if (ni.empty()) return false;
    bool over = ((int)ni.size() > BW);
    if (over) cap = true;
    int keep_n = over ? BW : (int)ni.size();
    ord.clear();
    if (over) {
      for (int i = 0; i < (int)ni.size(); ++i) ord.emplace_back(-ni[i].bs, i);
      nth_element(ord.begin(), ord.begin() + BW, ord.end());
    }
    ci.clear(); ce.clear(); ci.reserve(keep_n);
    if (need_us) { ci_us.clear(); ci_us.reserve(keep_n); }
    for (int ti = 0; ti < keep_n; ++ti) {
      int idx = over ? ord[ti].second : ti;
      const auto& si = ni[idx];
      int off0 = (int)ce.size();
      if (!over && !wide) {
        for (int e = si.off; e >= 0; e = ne[e].nx) ce.push_back(ne[e]);
      } else {
        el.clear();
        for (int e = si.off; e >= 0; e = ne[e].nx) el.emplace_back(-ne[e].sc, e);
        int tk = min((int)el.size(), kp);
        if ((int)el.size() > tk) nth_element(el.begin(), el.begin() + tk, el.end());
        for (int j = 0; j < tk; ++j) ce.push_back(ne[el[j].second]);
      }
      ci.push_back({si.m, si.h, si.bs, off0, (int)ce.size() - off0});
      if (need_us) ci_us.push_back(ni_us[idx]);
    }
  }
  if (ce.empty()) return false;
  if (uo) *uo = !cap;
  ord.clear(); for (int i = 0; i < (int)ce.size(); ++i) ord.emplace_back(-ce[i].sc, i);
  sort(ord.begin(), ord.end());
  bool exm = !hp && !cap;
  int nc = min((int)ord.size(), exm ? 8 : 24);
  vector<array<int, MAXN + 2>> paths(nc);
  for (int ti = 0; ti < nc; ++ti) {
    int i = ord[ti].second, p = ce[i].pr;
    paths[ti][0] = paths[ti][N + 1] = N; paths[ti][N] = ce[i].ls;
    for (int k = N - 1; k >= 1; --k) { paths[ti][k] = pnd[k][p]; p = ppr[k][p]; }
    if (bwd) reverse(paths[ti].begin() + 1, paths[ti].begin() + N + 1);
  }
  fg.undo();
  bool got = false; long double bp = -1.0L; i64 bc = 1LL << 62;
  for (int ti = 0; ti < nc; ++ti) {
    i64 g, e, c; bool ok; eval_orig(paths[ti].data(), g, e, c, ok); if (!ok) continue;
    if (c <= B) try_best(paths[ti].data(), g, e, c);
    if ((exm && !ti) || (!exm && (c <= B ? (!got || bp < 0 || compute_pts(g, e, c) > bp) : (!got && c < bc)))) {
      if (c <= B) bp = compute_pts(g, e, c); else bc = c;
      got = true; memcpy(opi, paths[ti].data(), sizeof(int) * (N + 2)); og = g; oe = e; oc = c;
    }
  }
  return got;
}

NOINL bool frontier_dp(double alpha, double beta, double mu, int* opi, i64& og, i64& oe, i64& oc, double tcap) {
  bool ex = false;
  return frontier_beam(alpha, beta, mu, N <= 18 ? 30000 : 4096, false, opi, og, oe, oc, tcap, &ex, 0.0, false, false) && ex;
}

using DpFn = bool (*)(double, double, double, int*, i64&, i64&, i64&, double);
NOINL bool solve_parametric_dp(DpFn dp_fn, double tcap) {
  int pi[MAXN + 2]; i64 g = 0, e = 0, c = 0; bool any = false;
  if (dp_fn(0.0, 0.0, invB, pi, g, e, c, tcap)) { try_best_chk(pi); any = true; }
  double alpha = 1.0 / max(1.0, (double)(Q_s + (has_best ? best_G : 50000LL * (N - 1))));
  double alo = 0.0, ahi = 1e9;
  for (int it = 0; it < 9 && elapsed_sec() < tcap; ++it) {
    if (!dp_fn(alpha, 2.0e-6, invB, pi, g, e, c, tcap)) break;
    any = true;
    if (c <= B) {
      try_best_chk(pi);
      if (Q_s + g > 0) {
        double na = 1.0 / (double)(Q_s + g);
        if (fabs(na - alpha) <= alpha * 1e-9) { proved_exact = true; break; }
        if (alpha * (double)(Q_s + g) < 1.0) alo = max(alo, alpha); else ahi = min(ahi, alpha);
        if (na > alo && na < ahi) alpha = na;
        else if (alo > 0.0 && ahi < 1e8) { alpha = sqrt(alo * ahi); if (ahi <= alo * (1.0 + 1e-6)) break; }
        else alpha = na;
        continue;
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
    alpha = (na > alo && na < ahi) ? na : ((alo > 0.0 && ahi < 1e8) ? sqrt(alo * ahi) : na);
  }
  return any;
}

// Hungarian AP cycle cover + Karp-Steele patching (supports fixed entry/exit anchors, meet_cost, quadratic rank, extra penalties)
NOINL bool build_ap_path(const vector<int>& nd, double alpha, double mu_mc, double quad_rk, double win_pen,
                   bool resp_forb, vector<int>& out_path, double tcap,
                   int entry_u = -1, int exit_u = -1,
                   vector<pair<int, int>>* ap_edges = nullptr) {
  int k = (int)nd.size(); if (!k) { out_path.clear(); return true; }
  if (k == 1) { out_path = nd; return true; }
  int sz = k + 1;
  double maxw = 1e-6;
  vector<double> mat((size_t)sz * sz, 0.0);
  if (entry_u >= 0 && entry_u < N) for (int i = 0; i < k; ++i) {
    double w = e_val(entry_u, nd[i], alpha);
    mat[(size_t)k * sz + i] = -w; maxw = max(maxw, fabs(w));
  }
  if (exit_u >= 0 && exit_u < N) for (int i = 0; i < k; ++i) {
    double w = e_val(nd[i], exit_u, alpha);
    mat[(size_t)i * sz + k] = -w; maxw = max(maxw, fabs(w));
  }
  double invN = 1.0 / max(1, N);
  for (int i = 0; i < k; ++i) {
    int u = nd[i];
    for (int j = 0; j < k; ++j) if (i != j) {
      int v = nd[j];
      if (resp_forb && forbid_adj[u][v]) continue;
      double w = e_val(u, v, alpha) - mu_mc * meet_cost[u][v];
      if (quad_rk > 0.0) { double dr = (double)(smith_rk[u] - smith_rk[v]) * invN; w -= quad_rk * dr * dr; }
      if (win_pen > 0.0) { double d = (0.5 * (L[u] + R[u]) - 0.5 * (L[v] + R[v]) + 1.0) * invN; w -= (d > 0 ? win_pen * d : 0.2 * win_pen * (-d)); }
      mat[(size_t)i * sz + j] = -w; maxw = max(maxw, fabs(w));
    }
  }
  double FORB = maxw * 40.0;
  for (int i = 0; i < k; ++i) {
    mat[(size_t)i * sz + i] = 1e18;
    if (resp_forb) for (int j = 0; j < k; ++j) if (i != j && forbid_adj[nd[i]][nd[j]]) mat[(size_t)i * sz + j] = FORB;
  }
  mat[(size_t)k * sz + k] = 1e18;
  vector<int> nxt;
  if (!hungarian_rect(sz, sz, mat, nxt, tcap)) return false;
  if (ap_edges) {
    ap_edges->clear();
    for (int i = 0; i < k; ++i) if (nxt[i] < k && (!resp_forb || !forbid_adj[nd[i]][nd[nxt[i]]])) ap_edges->emplace_back(nd[i], nd[nxt[i]]);
  }
  vector<int> cid(sz, -1); vector<vector<int>> cycs;
  for (int i = 0; i < sz; ++i) if (cid[i] < 0) { vector<int> c; for (int x = i; cid[x] < 0; x = nxt[x]) { cid[x] = 1; c.push_back(x); } cycs.push_back(std::move(c)); }
  for (int ac = (int)cycs.size(); ac > 1 && elapsed_sec() < tcap; --ac) {
    int sm = -1, bo = -1, bis = -1, bio = -1; double bi = 1e30;
    for (int i = 0; i < (int)cycs.size(); ++i) if (!cycs[i].empty() && (sm < 0 || cycs[i].size() < cycs[sm].size())) sm = i;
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
    const auto& co = cycs[bo]; int lo = (int)co.size(); vector<int> mg; mg.reserve(lo + ls);
    for (int t = 0; t <= bio; ++t) mg.push_back(co[t]);
    for (int t = 1; t <= ls; ++t) mg.push_back(cs[(bis + t) % ls]);
    for (int t = bio + 1; t < lo; ++t) mg.push_back(co[t]);
    cycs[bo] = std::move(mg); cycs[sm].clear();
  }
  out_path.clear(); out_path.reserve(k);
  for (int pass = 0; pass < 2; ++pass) for (const auto& c : cycs) if (!c.empty()) {
    int dp = -1; for (int i = 0; i < (int)c.size(); ++i) if (c[i] == k) dp = i;
    if ((dp >= 0) != (pass == 0)) continue;
    for (int t = (dp >= 0 ? 1 : 0); t < (int)c.size(); ++t) { int v = c[((dp >= 0 ? dp : 0) + t) % c.size()]; if (v < k) out_path.push_back(nd[v]); }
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

bool supernode_smart(State& st, const vector<pair<int, int>>& segs, double alpha, bool pc, int BW = 0, double tcap = 1e9);
bool hungarian_gap_insert(State& st, const vector<pair<int, int>>& blks, double alpha, double mu, bool pc, double mix, double tcap);

NOINL bool build_multi_fragment(int* opi, double alpha, double mc_w, const vector<pair<int, int>>* seed_edges,
                          double jitter, Rng& rng, double tcap, vector<pair<int, int>>* out_segs = nullptr,
                          bool use_regret = false, double win_w = 0.0, bool soft_seed = false) {
  static int head[MAXN], tail[MAXN], clen[MAXN], cL[MAXN], cR[MAXN], cid[MAXN], nxt_nd[MAXN], cpos[MAXN];
  static Bits cAnc[MAXN], cDesc[MAXN];
  Bits alive_b; alive_b.reset(); vector<int> act(N);
  for (int i = 0; i < N; ++i) {
    head[i] = tail[i] = cid[i] = act[i] = i; clen[i] = 1; cL[i] = L[i]; cR[i] = R[i]; nxt_nd[i] = -1;
    cAnc[i] = anc[i]; cDesc[i] = desc_[i]; alive_b.set(i);
  }
  bool need_edf = !no_win;
  auto chain_edf = [&](vector<int>* ord, int skip_cv, int mod_cu, int nL, int nR, int nlen, const Bits& nAnc, const Bits& nDesc) -> bool {
    int nc = (int)act.size() - (skip_cv >= 0 ? 1 : 0);
    static int rem_in[MAXN], av[MAXN]; int ac = 0;
    for (int c : act) if (c != skip_cv) {
      int ri = (c == mod_cu) ? nAnc.pop(NW) : (cAnc[c].pop(NW) - (skip_cv >= 0 && cAnc[c].test(mod_cu) && cAnc[c].test(skip_cv) ? 1 : 0));
      rem_in[c] = ri; if (!ri) av[ac++] = c;
    }
    if (ord) { ord->clear(); ord->reserve(nc); }
    int pos = 1;
    for (int s = 0; s < nc; ++s) {
      int bi = -1, br = N + 1;
      for (int i = 0; i < ac; ++i) {
        int c = av[i], lc = (c == mod_cu ? nL : cL[c]);
        if (lc <= pos) { int rc = (c == mod_cu ? nR : cR[c]); if (rc < br) { br = rc; bi = i; } }
      }
      if (bi < 0 || br < pos) return false;
      int pk = av[bi]; av[bi] = av[--ac];
      if (ord) ord->push_back(pk);
      pos += (pk == mod_cu) ? nlen : clen[pk];
      const Bits& db = (pk == mod_cu) ? nDesc : cDesc[pk];
      for (int wi = 0; wi < NW; ++wi) for (u64 m = db.w[wi] & alive_b.w[wi]; m; m &= m - 1) {
        int w = (wi << 6) | __builtin_ctzll(m);
        if (w != mod_cu && w != skip_cv && !--rem_in[w]) av[ac++] = w;
      }
      if (pk != mod_cu && mod_cu >= 0 && nAnc.test(pk) && !--rem_in[mod_cu]) av[ac++] = mod_cu;
    }
    return true;
  };
  vector<int> cur_ord, tmp_ord;
  auto sync_ord = [&]() { for (int i = 0; i < (int)cur_ord.size(); ++i) cpos[cur_ord[i]] = i; };
  if (need_edf) { Bits dm; dm.reset(); if (!chain_edf(&cur_ord, -1, -1, 0, 0, 0, dm, dm)) return false; sync_ord(); }

  static double b1o[MAXN], b2o[MAXN], b1i[MAXN], b2i[MAXN];
  auto raw = [&](int u, int v) { return e_val(u, v, alpha) - mc_w * meet_cost[u][v]; };
  if (use_regret) {
    fill(b1o, b1o + N, -1e30); fill(b2o, b2o + N, -1e30); fill(b1i, b1i + N, -1e30); fill(b2i, b2i + N, -1e30);
    for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v) if (u != v && !forbid_adj[u][v]) {
      double w = raw(u, v);
      if (w > b1o[u]) { b2o[u] = b1o[u]; b1o[u] = w; } else if (w > b2o[u]) b2o[u] = w;
      if (w > b1i[v]) { b2i[v] = b1i[v]; b1i[v] = w; } else if (w > b2i[v]) b2i[v] = w;
    }
  }
  double invN = 1.0 / max(1, N);
  auto edge_sc = [&](int u, int v) {
    double w = raw(u, v);
    if (use_regret) w += 2.0 * ((w >= b1o[u] - 1e-12 && b2o[u] > -1e29 ? w - b2o[u] : 0.0) + (w >= b1i[v] - 1e-12 && b2i[v] > -1e29 ? w - b2i[v] : 0.0));
    if (win_w > 0.0) { double d = (0.5 * (L[u] + R[u] - L[v] - R[v]) + 1.0) * invN; w -= win_w * (d > 0 ? d : -0.25 * d); }
    return w + (jitter > 0 ? rng.r01() * jitter : 0.0);
  };
  vector<pair<double, int>> edges, row; edges.reserve(N * 24); row.reserve(N);
  if (seed_edges) { double sb = soft_seed ? max(1e-3, top_edge_gain * 2.0) : 1e6; for (auto [u, v] : *seed_edges) if (!forbid_adj[u][v]) edges.emplace_back(-(sb + edge_sc(u, v)), (u << 10) | v); }
  for (int u = 0; u < N; ++u) {
    row.clear(); for (int v = 0; v < N; ++v) if (u != v && !forbid_adj[u][v]) row.emplace_back(-edge_sc(u, v), v);
    int tk = min(20, (int)row.size());
    if (tk) { nth_element(row.begin(), row.begin() + tk, row.end()); for (int i = 0; i < tk; ++i) edges.emplace_back(row[i].first, (u << 10) | row[i].second); }
  }
  sort(edges.begin(), edges.end());
  for (size_t ei = 0; ei < edges.size() && act.size() > 1; ++ei) {
    if ((ei & 63) == 0 && elapsed_sec() > tcap) break;
    int u = edges[ei].second >> 10, v = edges[ei].second & 1023, cu = cid[u], cv = cid[v];
    if (cu == cv || !alive_b.test(cu) || !alive_b.test(cv) || tail[cu] != u || head[cv] != v) continue;
    if (cAnc[cu].test(cv) || (cDesc[cu].test(cv) && cDesc[cu].hit(cAnc[cv], NW))) continue;
    int nL = max(cL[cu], cL[cv] - clen[cu]), nR = min(cR[cu], cR[cv] - clen[cu]), nlen = clen[cu] + clen[cv];
    if (nL > nR) continue;
    Bits nAnc = cAnc[cu], nDesc = cDesc[cu]; nAnc.orw(cAnc[cv], NW); nAnc.clr(cu); nAnc.clr(cv); nDesc.orw(cDesc[cv], NW); nDesc.clr(cu); nDesc.clr(cv);
    if (need_edf) {
      if (cpos[cu] + 1 == cpos[cv]) cur_ord.erase(cur_ord.begin() + cpos[cv]);
      else if (elapsed_sec() > tcap || !chain_edf(&tmp_ord, cv, cu, nL, nR, nlen, nAnc, nDesc)) continue;
      else cur_ord.swap(tmp_ord);
    }
    nxt_nd[u] = v; tail[cu] = tail[cv]; clen[cu] = nlen; cL[cu] = nL; cR[cu] = nR;
    for (int x = head[cv]; x >= 0; x = nxt_nd[x]) cid[x] = cu;
    cAnc[cu] = nAnc; cDesc[cu] = nDesc; alive_b.clr(cv); act.erase(find(act.begin(), act.end(), cv));
    for (int cw : act) if (cw != cu) {
      if (cDesc[cw].test(cu) || cDesc[cw].test(cv)) { cDesc[cw].set(cu); cDesc[cw].orw(nDesc, NW); cDesc[cw].clr(cv); }
      if (cAnc[cw].test(cu) || cAnc[cw].test(cv)) { cAnc[cw].set(cu); cAnc[cw].orw(nAnc, NW); cAnc[cw].clr(cv); }
    }
    if (need_edf) sync_ord();
  }
  vector<int> ord;
  if (need_edf) ord = std::move(cur_ord);
  else { Bits dm; dm.reset(); if (!chain_edf(&ord, -1, -1, 0, 0, 0, dm, dm)) return false; }
  opi[0] = opi[N + 1] = N; if (out_segs) out_segs->clear();
  int p = 1;
  for (int c : ord) { int st = p; for (int x = head[c]; x >= 0; x = nxt_nd[x]) opi[p++] = x; if (out_segs) out_segs->emplace_back(st, p - 1); }
  return p == N + 1;
}

// Best-ratio greedy DAG-clamped budget repair for near-feasible constructors (1.00 < C/B <= 1.035)
NOINL void ratio_repair(int* pi) {
  State st; st.init(pi);
  if (st.cost <= B || (double)st.cost > (double)B * 1.035) return;
  double al = g_alpha(st.G);
  for (int it = 0; it < 35 && st.cost > B; ++it) {
    int ba = -1, bc_p = -1; i64 bg = 0, be = 0, bc = 0; double br = -1e30;
    for (int a = 1; a <= N; ++a) {
      int u = st.pi[a], lo = L[u], hi = R[u];
      for (int w : tin[u]) lo = max(lo, st.pos[w] + 1);
      for (int w : tout[u]) hi = min(hi, st.pos[w] - 1);
      for (int c = lo; c <= hi; ++c) if (c != a) {
        int sa = c > a ? a : c, sb = c > a ? a : a - 1, sc = c > a ? c : a;
        i64 dg, de, dc; ev_shift_r(st, sa, sb, sc, dg, de, dc);
        if (dc >= 0) continue;
        double rat = (al * (double)dg - 2.0e-6 * (double)de - invB * (double)dc) / (-(double)dc * invB);
        if (rat > br && st.can_shift_r(sa, sb, sc)) { br = rat; ba = a; bc_p = c; bg = dg; be = de; bc = dc; }
      }
    }
    if (ba < 0) break;
    if (bc_p > ba) st.app_shift_r(ba, ba, bc_p, bg, be, bc);
    else st.app_shift_r(bc_p, ba - 1, ba, bg, be, bc);
    al = g_alpha(st.G);
  }
  if (st.cost <= B) { memcpy(pi, st.pi, sizeof(int) * (N + 2)); try_best(st.pi, st.G, st.E, st.cost); }
}

// Unified Supernode Exact Bitmask DP (BW=0, W<=13) & Reduced-Cost Beam LNS (BW>0, W<=56)
NOINL bool supernode_lns(State& st, const vector<pair<int, int>>& segs, double alpha, double mu, bool pc, int BW, double tcap, bool& hit_ob, bool& was_id) {
  hit_ob = was_id = false;
  int W = (int)segs.size();
  if (W < 2 || W > (BW ? 56 : 13) || elapsed_sec() >= tcap) return false;
  int a = segs.front().first, b = segs.back().second, la = st.pi[a - 1], ra = st.pi[b + 1];
  bool is_unit = (b - a + 1 == W);
  int len[56], en[56], ex[56], sl[56], sr[56]; i64 sO[56], sP[56];
  static Bits sn[56], sa[56]; u64 loc_anc[56] = {}, loc_desc[56] = {};
  for (int i = 0; i < W; ++i) {
    int x = segs[i].first, y = segs[i].second; len[i] = y - x + 1;
    en[i] = st.pi[x]; ex[i] = st.pi[y]; sO[i] = st.pO[y] - st.pO[x - 1]; sP[i] = st.pP[y] - st.pP[x - 1];
    int l0 = a, r0 = b - len[i] + 1; sn[i].reset(); sa[i].reset();
    for (int t = 0; t < len[i]; ++t) { int u = st.pi[x + t]; l0 = max(l0, L[u] - t); r0 = min(r0, R[u] - t); sn[i].set(u); sa[i].orw(anc[u], NW); }
    sl[i] = l0; sr[i] = r0;
  }
  for (int i = 0; i < W; ++i) for (int j = 0; j < i; ++j) if (sn[j].hit(sa[i], NW)) { loc_anc[i] |= 1ULL << j; loc_desc[j] |= 1ULL << i; }
  if (is_unit) for (int i = 0; i < W; ++i) {
    sl[i] = max(sl[i], a + __builtin_popcountll(loc_anc[i]));
    sr[i] = min(sr[i], b - __builtin_popcountll(loc_desc[i]));
    if (sl[i] > sr[i]) return false;
  }
  static int cpi[MAXN + 2], best_c[MAXN + 2]; i64 bg = st.G, be = st.E, bc = st.cost; bool imp = false;
  auto try_seq = [&](const int* seq_o) {
    bool same = true; for (int t = 0; t < W; ++t) if (seq_o[t] != t) { same = false; break; }
    if (same) { was_id = true; return; }
    memcpy(cpi, st.pi, sizeof(int) * (N + 2)); int po = a;
    for (int t = 0; t < W; ++t) for (int k = segs[seq_o[t]].first; k <= segs[seq_o[t]].second; ++k) cpi[po++] = st.pi[k];
    i64 ng, ne, nc; bool ok; eval_orig(cpi, ng, ne, nc, ok);
    if (!ok) return;
    if (nc > B) hit_ob = true;
    bool acc = acc_cand(ng, ne, nc, bg, be, bc, pc);
    if (acc) { bg = ng; be = ne; bc = nc; imp = true; memcpy(best_c, cpi, sizeof(int) * (N + 2)); }
  };
  auto get_w = [&](int i, int j) -> double {
    if (pc) return 0.0;
    int u = i == W ? la : ex[i], v = j == W + 1 ? ra : en[j];
    return e_val(u, v, alpha);
  };
  if (!BW) {
    double ew[14][14], ewl[14], ewr[14];
    for (int i = 0; i < W; ++i) { ewl[i] = get_w(W, i); ewr[i] = get_w(i, W + 1); for (int j = 0; j < W; ++j) ew[i][j] = i == j ? -1e18 : get_w(i, j); }
    const int S = 1 << W; const double NINF = -1e30;
    static double dp[(1 << 13) * 13]; static uint8_t par[(1 << 13) * 13]; static int mL[1 << 13]; static i64 mO[1 << 13];
    fill(dp, dp + S * W, NINF); mL[0] = 0; mO[0] = 0;
    for (int m = 1; m < S; ++m) { int l = m & -m, i = __builtin_ctz(l); mL[m] = mL[m ^ l] + len[i]; mO[m] = mO[m ^ l] + sO[i]; }
    for (int i = 0; i < W; ++i) if (!loc_anc[i] && a >= sl[i] && a <= sr[i]) dp[(1 << i) * W + i] = ewl[i];
    for (int m = 1; m < S - 1; ++m) {
      int sp = a + mL[m], rem = (S - 1) ^ m; bool dead = false;
      for (int x = rem; x; x &= x - 1) if (sp > sr[__builtin_ctz(x)]) { dead = true; break; }
      if (dead) continue;
      const double* row = &dp[m * W]; int act[14], ac = 0;
      for (int x = m; x; x &= x - 1) { int l = __builtin_ctz(x); if (row[l] > NINF * 0.5) act[ac++] = l; }
      if (!ac) continue;
      i64 mo = mO[m];
      for (int x = rem; x; x &= x - 1) {
        int nx = __builtin_ctz(x); if (sp < sl[nx] || sp > sr[nx] || (m & (int)loc_anc[nx]) != (int)loc_anc[nx]) continue;
        double cp = -mu * (double)mo * (double)sP[nx], bv = NINF; int bl = -1;
        for (int t = 0; t < ac; ++t) { int l = act[t]; double v = row[l] + ew[l][nx]; if (v > bv) { bv = v; bl = l; } }
        if (bl >= 0) { int idx = (m | (1 << nx)) * W + nx; if (bv + cp > dp[idx]) { dp[idx] = bv + cp; par[idx] = (uint8_t)bl; } }
      }
    }
    int full = S - 1, last = -1; double bv = NINF;
    for (int i = 0; i < W; ++i) if (dp[full * W + i] > NINF * 0.5 && dp[full * W + i] + ewr[i] > bv) { bv = dp[full * W + i] + ewr[i]; last = i; }
    if (last < 0) return false;
    int ord[14];
    for (int t = W - 1, cur = full; t >= 0; --t) { ord[t] = last; int pr = par[cur * W + last]; cur ^= 1 << last; last = pr; }
    try_seq(ord);
  } else {
    u64 must_cum[58], avail_at[58];
    if (is_unit) for (int t = 0; t < W; ++t) {
      u64 mc = 0, av = 0;
      for (int i = 0; i < W; ++i) { if (sr[i] <= a + t) mc |= 1ULL << i; if (sl[i] <= a + t) av |= 1ULL << i; }
      must_cum[t] = mc; avail_at[t] = av;
    }
    int ord[56]; iota(ord, ord + W, 0);
    sort(ord, ord + W, [&](int i, int j) { i64 d = sO[i] * sP[j] - sO[j] * sP[i]; return d ? d < 0 : (sP[i] != sP[j] ? sP[i] > sP[j] : i < j); });
    i64 loc_s = 0, old_ic = 0, ro = 0;
    for (int t = 0; t < W; ++t) { loc_s += ro * sP[ord[t]]; ro += sO[ord[t]]; }
    ro = 0; for (int i = 0; i < W; ++i) { old_ic += ro * sP[i]; ro += sO[i]; }
    i64 max_inv = B - (st.cost - old_ic + loc_s); bool use_hp = !pc && cost_matters && max_inv >= 0;
    static double rw[57][58]; double r1[57], c1[58]; fill(r1, r1 + W + 1, -1e18); fill(c1, c1 + W + 2, -1e18);
    auto oke = [&](int i, int j) { return i == W ? (j < W && !loc_anc[j]) : (j == W + 1 ? !loc_desc[i] : (i != j && !((loc_anc[i] >> j) & 1ULL))); };
    for (int i = 0; i <= W; ++i) { for (int j = 0; j <= W + 1; ++j) if (oke(i, j)) r1[i] = max(r1[i], get_w(i, j)); if (r1[i] < -1e17) r1[i] = 0.0; }
    for (int j = 0; j <= W + 1; ++j) { for (int i = 0; i <= W; ++i) if (oke(i, j)) c1[j] = max(c1[j], get_w(i, j) - r1[i]); if (c1[j] < -1e17) c1[j] = 0.0; }
    for (int i = 0; i <= W; ++i) for (int j = 0; j <= W + 1; ++j) rw[i][j] = get_w(i, j) - r1[i] - c1[j];
    struct SBN { u64 m; i64 inv; double sc; int16_t sp, pr; int8_t ls; };
    BW = min(BW, 96); static int8_t pnd[58][96]; static int16_t ppr[58][96];
    vector<SBN> cur = {{0ULL, 0, 0.0, (int16_t)a, (int16_t)-1, (int8_t)-1}}, nxt;
    U64Map mp; mp.init(2048); u64 fm = (1ULL << W) - 1ULL; bool pb = false; i64 dci[56];
    vector<pair<double, int>> ext;
    for (int t = 0; t < W; ++t) {
      if ((t & 7) == 0 && elapsed_sec() >= tcap) return false;
      nxt.clear(); mp.clear();
      for (int bi = 0; bi < (int)cur.size(); ++bi) {
        const auto& s = cur[bi]; pnd[t][bi] = s.ls; ppr[t][bi] = s.pr;
        u64 m = s.m, un = fm ^ m, al = un; int sp = s.sp; bool dead = false;
        if (is_unit) {
          al &= avail_at[t];
          for (int d = 0; d <= 3 && t + d < W; ++d) { u64 fd = un & must_cum[t + d]; int c = __builtin_popcountll(fd); if (c > d + 1) { dead = true; break; } if (c == d + 1) { al &= fd; break; } }
        } else for (u64 x = un; x; x &= x - 1) if (sp > sr[__builtin_ctzll(x)]) { dead = true; break; }
        if (dead || !al) continue;
        if (cost_matters) { i64 cO = 0, cP = 0; for (int k = 0; k < W; ++k) { int i = ord[k]; if ((un >> i) & 1ULL) { dci[i] = sO[i] * cP - sP[i] * cO; cO += sO[i]; cP += sP[i]; } } }
        ext.clear();
        for (u64 x = al; x; x &= x - 1) {
          int u = __builtin_ctzll(x); if ((m & loc_anc[u]) != loc_anc[u] || sp < sl[u] || sp > sr[u]) continue;
          i64 du = cost_matters ? dci[u] : 0; if (use_hp && s.inv + du > max_inv) { pb = true; continue; }
          ext.emplace_back(-(s.sc + rw[s.ls < 0 ? W : (int)s.ls][u] + (t == W - 1 ? rw[u][W + 1] : 0.0) - mu * (double)du), u);
        }
        int tc = min(6, (int)ext.size()); if (tc < (int)ext.size()) nth_element(ext.begin(), ext.begin() + tc, ext.end());
        for (int z = 0; z < tc; ++z) {
          int u = ext[z].second; double nv = -ext[z].first; i64 ni = s.inv + (cost_matters ? dci[u] : 0); u64 nm = m | (1ULL << u);
          int idx = mp.get_or_put((nm << 6) | (u64)u, (int)nxt.size());
          if (idx < 0) nxt.push_back({nm, ni, nv, (int16_t)(sp + len[u]), (int16_t)bi, (int8_t)u});
          else if (nv > nxt[idx].sc) { nxt[idx].sc = nv; nxt[idx].inv = ni; nxt[idx].pr = (int16_t)bi; }
        }
      }
      if (nxt.empty()) { if (pb) hit_ob = true; return false; }
      if ((int)nxt.size() > BW) {
        ext.clear(); for (int i = 0; i < (int)nxt.size(); ++i) ext.emplace_back(-nxt[i].sc, i);
        nth_element(ext.begin(), ext.begin() + BW, ext.end()); cur.clear();
        for (int i = 0; i < BW; ++i) cur.push_back(nxt[ext[i].second]);
      } else cur.swap(nxt);
    }
    ext.clear(); for (int i = 0; i < (int)cur.size(); ++i) ext.emplace_back(-cur[i].sc, i);
    sort(ext.begin(), ext.end()); int sq[56];
    for (int ti = 0; ti < min((int)ext.size(), 8); ++ti) {
      int bi = ext[ti].second; int8_t ld = cur[bi].ls; int16_t pr = cur[bi].pr;
      for (int t = W - 1; t >= 0; --t) { sq[t] = (int)ld; ld = pnd[t][pr]; pr = ppr[t][pr]; }
      try_seq(sq);
    }
  }
  if (!imp) return false;
  memcpy(st.pi + a, best_c + a, sizeof(int) * (b - a + 1));
  st.G = bg; st.E = be; st.cost = bc; st.rebuild_range(a, b);
  if (bc <= B) try_best(st.pi, bg, be, bc);
  return true;
}

NOINL bool supernode_smart(State& st, const vector<pair<int, int>>& segs, double alpha, bool pc, int BW, double tcap) {
  bool ob = false, id = false;
  if (pc) return supernode_lns(st, segs, 0.0, invB, true, BW, tcap, ob, id);
  double mu0 = (st.cost >= (i64)((long double)B * 0.96L)) ? cur_mu() : invB;
  if (supernode_lns(st, segs, alpha, mu0, false, BW, tcap, ob, id)) return true;
  if (!BW && id && mu0 > invB * 1.15 && st.cost < (i64)((long double)B * 0.995L) && supernode_lns(st, segs, alpha, max(invB, mu0 * 0.35), false, 0, tcap, ob, id)) return true;
  if ((!BW && id) || !ob) return false;
  for (double m : {2.5, 8.0, 25.0, 90.0}) {
    if (elapsed_sec() >= tcap) break;
    if (supernode_lns(st, segs, alpha, mu0 * m, false, BW, tcap, ob, id)) return true;
    if ((!BW && id) || !ob) break;
  }
  return false;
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
    double s = pc ? 0.0 : (e_val(u, v, alpha));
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

NOINL int select_indep_blks(const State& st, const vector<pair<int, int>>& raw, int max_k, bool chk_gap, vector<pair<int, int>>& out, bool* fr) {
  memset(fr, 0, sizeof(bool) * (N + 2)); out.clear();
  Bits uad, un; uad.reset(); un.reset(); int rs = 0;
  for (auto [s, e] : raw) {
    if ((int)out.size() >= max_k) break;
    if (s < 1 || e > N || s > e || fr[s - 1] || fr[e + 1]) continue;
    int len = e - s + 1;
    if (chk_gap && (int)out.size() + 1 > N - (rs + len) + 1) continue;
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

NOINL bool hungarian_indep(State& st, const vector<int>& starts, double alpha, double mu, bool pc, double mix, double tcap) {
  vector<pair<int, int>> raw, blks; for (int s : starts) if (s >= 1 && s <= N) raw.emplace_back(s, s);
  static bool fr[MAXN + 2]; select_indep_blks(st, raw, N, false, blks, fr);
  int k = (int)blks.size(); if (k < 2) return false;
  static i64 fO[MAXN + 2], fP[MAXN + 2], bO[MAXN], bP[MAXN], uO[MAXN + 1], uP[MAXN + 1]; static int bL[MAXN], bR[MAXN];
  fO[0] = fP[N + 1] = uO[0] = uP[k] = 0;
  for (int p = 1; p <= N; ++p) fO[p] = fO[p - 1] + (fr[p] ? 0 : O[st.pi[p]]);
  for (int p = N; p >= 1; --p) fP[p] = fP[p + 1] + (fr[p] ? 0 : P[st.pi[p]]);
  for (int i = 0; i < k; ++i) {
    int s = blks[i].first, u = st.pi[s], le = L[u], re = R[u]; bO[i] = O[u]; bP[i] = P[u];
    for (int w : tin[u]) if (st.pos[w] < s) le = max(le, st.pos[w] + 1);
    for (int w : tout[u]) if (st.pos[w] > s) re = min(re, st.pos[w] - 1);
    bL[i] = le; bR[i] = re; uO[i + 1] = uO[i] + bO[i];
  }
  for (int i = k - 1; i >= 0; --i) uP[i] = uP[i + 1] + bP[i];
  vector<double> mat((size_t)k * k, 1e18);
  for (int i = 0; i < k; ++i) {
    int u = st.pi[blks[i].first];
    for (int j = 0; j < k; ++j) {
      int sj = blks[j].first; if (sj < bL[i] || sj > bR[i]) continue;
      double sc = pc ? 0.0 : (e_val(st.pi[sj - 1], u, alpha) + e_val(u, st.pi[sj + 1], alpha));
      double ob = (double)fO[sj - 1] + mix * (double)(uO[j] - (i < j ? bO[i] : 0));
      double pa = (double)fP[sj + 1] + mix * (double)(uP[j + 1] - (i > j ? bP[i] : 0));
      mat[(size_t)i * k + j] = -(sc - mu * ((double)bP[i] * ob + (double)bO[i] * pa));
    }
  }
  vector<int> as; if (!hungarian_rect(k, k, mat, as, tcap)) return false;
  bool same = true; for (int i = 0; i < k; ++i) if (as[i] != i) same = false;
  if (same) return false;
  static int cpi[MAXN + 2];
  auto try_cpi = [&]() -> bool {
    i64 ng, ne, nc; bool ok; eval_orig(cpi, ng, ne, nc, ok);
    if (!ok || !acc_cand(ng, ne, nc, st.G, st.E, st.cost, pc)) return false;
    st.init(cpi); if (nc <= B) try_best(st.pi, ng, ne, nc); return true;
  };
  memcpy(cpi, st.pi, sizeof(int) * (N + 2));
  for (int i = 0; i < k; ++i) cpi[blks[as[i]].first] = st.pi[blks[i].first];
  if (try_cpi()) return true;
  vector<char> vis(k, 0); vector<vector<int>> cycs; vector<pair<double, int>> ord;
  for (int i = 0; i < k; ++i) if (!vis[i] && as[i] != i) {
    vector<int> c; double g = 0;
    for (int x = i; !vis[x]; x = as[x]) { vis[x] = 1; c.push_back(x); g += mat[(size_t)x * k + x] - mat[(size_t)x * k + as[x]]; }
    if (c.size() >= 2 && g > 1e-12) { ord.emplace_back(-g, (int)cycs.size()); cycs.push_back(std::move(c)); }
  }
  if (cycs.size() <= 1) return false;
  sort(ord.begin(), ord.end()); bool any = false;
  for (auto [ngn, ci] : ord) {
    (void)ngn; memcpy(cpi, st.pi, sizeof(int) * (N + 2));
    for (int x : cycs[ci]) cpi[blks[as[x]].first] = st.pi[blks[x].first];
    if (try_cpi()) any = true;
  }
  return any;
}

NOINL bool hungarian_gap_insert(State& st, const vector<pair<int, int>>& raw, double alpha, double mu, bool pc, double mix, double tcap) {
  static bool fr[MAXN + 2]; vector<pair<int, int>> blks;
  int rs = select_indep_blks(st, raw, 130, true, blks, fr), k = (int)blks.size(); if (k < 2) return false;
  if (has_pinned) for (int p = blks.front().first; p <= blks.back().second; ++p) if (is_pinned[st.pi[p]]) return false;
  static int seq[MAXN + 2], sx[MAXN + 1], og[MAXN], bL[MAXN], bR[MAXN], ag[MAXN + 2], ap[MAXN + 2], ins[MAXN + 2];
  static i64 bO[MAXN], bP[MAXN], sO[MAXN + 2], sP[MAXN + 2], uO[MAXN + 2], uP[MAXN + 2];
  int m = 0; for (int p = 1; p <= N; ++p) if (!fr[p]) { sx[st.pi[p]] = m; seq[m++] = st.pi[p]; }
  int ng = m + 1; if (k > ng) return false;
  fill(ag, ag + ng, -1);
  for (int p = 1, bi = 0, gi = 0; p <= N; ++p) { if (bi < k && p == blks[bi].first) { og[bi] = gi; ag[gi] = bi++; } if (!fr[p]) ++gi; }
  int glo = 0, ghi = m;
  if (has_pinned) {
    for (int g = og[0] - 1; g >= 0; --g) if (is_pinned[seq[g]]) { glo = g + 1; break; }
    for (int g = og[k - 1]; g < m; ++g) if (is_pinned[seq[g]]) { ghi = g; break; }
  }
  int nc = ghi - glo + 1; if (nc < k) return false;
  for (int i = 0; i < k; ++i) {
    auto [s, e] = blks[i]; bO[i] = st.pO[e] - st.pO[s - 1]; bP[i] = st.pP[e] - st.pP[s - 1];
    int lg = glo, rg = ghi;
    for (int p = s; p <= e; ++p) {
      for (int w : tin[st.pi[p]]) if (st.pos[w] < s) lg = max(lg, sx[w] + 1);
      for (int w : tout[st.pi[p]]) if (st.pos[w] > e) rg = min(rg, sx[w]);
    }
    bL[i] = lg; bR[i] = rg;
  }
  sO[0] = uO[0] = sP[m] = uP[m] = 0;
  for (int i = 0; i < m; ++i) { sO[i + 1] = sO[i] + O[seq[i]]; uO[i + 1] = uO[i] + (ag[i] >= 0 ? bO[ag[i]] : 0); }
  for (int i = m - 1; i >= 0; --i) { sP[i] = sP[i + 1] + P[seq[i]]; uP[i] = uP[i + 1] + (ag[i + 1] >= 0 ? bP[ag[i + 1]] : 0); }
  for (int g = 0, a = 0; g < ng; ++g) { ap[g] = g + 1 + a; if (ag[g] >= 0) a += blks[ag[g]].second - blks[ag[g]].first + 1; }
  vector<double> mat((size_t)k * nc, 1e18); int pd = min(rs, 10);
  for (int i = 0; i < k; ++i) {
    auto [s, e] = blks[i]; int bh = st.pi[s], bt = st.pi[e];
    for (int g = bL[i]; g <= bR[i]; ++g) {
      if (!no_constraints && g != og[i]) {
        bool okw = true;
        for (int t = 0; t <= e - s; ++t) { int u = st.pi[s + t]; if (ap[g] + t + pd < L[u] || ap[g] + t - pd > R[u]) { okw = false; break; } }
        if (!okw) continue;
      }
      int pl = g ? seq[g - 1] : N, pr = g < m ? seq[g] : N;
      double sc = pc ? 0.0 : (e_val(pl, bh, alpha) + e_val(bt, pr, alpha) - e_val(pl, pr, alpha));
      double ob = (double)sO[g] + mix * (double)(uO[g] - (og[i] < g ? bO[i] : 0));
      double pa = (double)sP[g] + mix * (double)(uP[g] - (og[i] > g ? bP[i] : 0));
      mat[(size_t)i * nc + (g - glo)] = -(sc - mu * ((double)bP[i] * ob + (double)bO[i] * pa));
    }
  }
  vector<int> as; if (!hungarian_rect(k, nc, mat, as, tcap)) return false;
  bool same = true; for (int i = 0; i < k; ++i) if (as[i] + glo != og[i]) same = false;
  if (same) return false;
  fill(ins, ins + ng, -1); for (int i = 0; i < k; ++i) ins[as[i] + glo] = i;
  static int cpi[MAXN + 2]; cpi[0] = cpi[N + 1] = N; int p = 1;
  for (int g = 0; g < ng; ++g) {
    if (ins[g] >= 0) for (int x = blks[ins[g]].first; x <= blks[ins[g]].second; ++x) cpi[p++] = st.pi[x];
    if (g < m) cpi[p++] = seq[g];
  }
  if (p != N + 1) return false;
  i64 fg, fe, fc; bool ok; eval_orig(cpi, fg, fe, fc, ok);
  if (!ok || !acc_cand(fg, fe, fc, st.G, st.E, st.cost, pc)) return false;
  st.init(cpi); if (fc <= B) try_best(st.pi, fg, fe, fc); return true;
}

vector<int> get_worst_cuts(const State& st, double alpha, int limit);
NOINL bool merge_dp_range(State& st, int a, int b, const char* inA, double alpha, double mu, bool& hob, bool& wid) {
  hob = wid = false; int len = b - a + 1; if (len < 3) return false;
  static int A[MAXN], Bv[MAXN], nb[MAXN], na[MAXN]; static i64 pO1[MAXN + 1], pO2[MAXN + 1];
  int p = 0, q = 0; for (int k = a; k <= b; ++k) (inA[k] ? A[p++] : Bv[q++]) = st.pi[k];
  if (!p || !q || (p + 1) * (q + 1) > 32768) return false;
  pO1[0] = pO2[0] = 0;
  for (int i = 0; i < p; ++i) { pO1[i + 1] = pO1[i] + O[A[i]]; nb[i] = 0; }
  for (int j = 0; j < q; ++j) { pO2[j + 1] = pO2[j] + O[Bv[j]]; na[j] = 0; }
  if (has_dag) for (int i = 0; i < p; ++i) for (int j = 0; j < q; ++j) {
    if (anc[A[i]].test(Bv[j])) nb[i] = j + 1; else if (anc[Bv[j]].test(A[i])) na[j] = max(na[j], i + 1);
  }
  int stq = q + 1, tot = (p + 1) * stq * 2; const double NINF = -1e30;
  static double dp[65536]; static uint8_t par[65536]; fill(dp, dp + tot, NINF);
  int la = st.pi[a - 1], ra = st.pi[b + 1];
  if (!nb[0] && L[A[0]] <= a && a <= R[A[0]]) dp[stq * 2] = e_val(la, A[0], alpha);
  if (!na[0] && L[Bv[0]] <= a && a <= R[Bv[0]]) dp[3] = e_val(la, Bv[0], alpha);
  for (int i = 0; i <= p; ++i) for (int j = 0; j <= q; ++j) {
    if ((!i && !j) || (i == p && j == q)) continue;
    int bs = (i * stq + j) * 2; double v0 = i ? dp[bs] : NINF, v1 = j ? dp[bs + 1] : NINF;
    bool o0 = v0 > NINF * 0.5, o1 = v1 > NINF * 0.5; if (!o0 && !o1) continue;
    int pos = a + i + j, u0 = i ? A[i - 1] : N, u1 = j ? Bv[j - 1] : N; i64 dc = pO1[i] + pO2[j];
    auto rel = [&](int w, int ni) {
      double bv = o0 ? v0 + e_val(u0, w, alpha) : NINF; uint8_t bt = 0;
      if (o1) { double v = v1 + e_val(u1, w, alpha); if (v > bv) { bv = v; bt = 1; } }
      double nv = bv - mu * (double)(P[w] * dc); if (nv > dp[ni]) { dp[ni] = nv; par[ni] = bt; }
    };
    if (i < p && j >= nb[i] && L[A[i]] <= pos && pos <= R[A[i]]) rel(A[i], ((i + 1) * stq + j) * 2);
    if (j < q && i >= na[j] && L[Bv[j]] <= pos && pos <= R[Bv[j]]) rel(Bv[j], (i * stq + j + 1) * 2 + 1);
  }
  int fb = (p * stq + q) * 2;
  double f0 = dp[fb] > NINF * 0.5 ? dp[fb] + e_val(A[p - 1], ra, alpha) : NINF;
  double f1 = dp[fb + 1] > NINF * 0.5 ? dp[fb + 1] + e_val(Bv[q - 1], ra, alpha) : NINF;
  if (f0 < NINF * 0.5 && f1 < NINF * 0.5) return false;
  int s = f1 > f0, ci = p, cj = q; static int cpi[MAXN + 2]; memcpy(cpi, st.pi, sizeof(int) * (N + 2)); bool same = true;
  for (int k = b; k >= a; --k) { uint8_t ps = par[(ci * stq + cj) * 2 + s]; int v = s ? Bv[--cj] : A[--ci]; if (v != st.pi[k]) same = false; cpi[k] = v; s = (int)ps; }
  if (same) { wid = true; return false; }
  i64 fg, fe, fc; bool ok; eval_orig(cpi, fg, fe, fc, ok);
  if (!ok) return false;
  if (fc > B) { hob = true; return false; }
  if (st.cost <= B && !better_val(fg, fe, fc, st.G, st.E, st.cost)) return false;
  memcpy(st.pi + a, cpi + a, sizeof(int) * len); st.G = fg; st.E = fe; st.cost = fc; st.rebuild_range(a, b); try_best(st.pi, fg, fe, fc);
  return true;
}

NOINL bool merge_dp_smart(State& st, int a, int b, const char* inA, double alpha, double tcap) {
  double mu0 = (st.cost >= (i64)((long double)B * 0.96L)) ? cur_mu() : invB;
  bool ob = false, id = false;
  if (merge_dp_range(st, a, b, inA, alpha, mu0, ob, id)) return true;
  if (id && mu0 > invB * 1.15 && st.cost < (i64)((long double)B * 0.995L) && merge_dp_range(st, a, b, inA, alpha, max(invB, mu0 * 0.35), ob, id)) return true;
  if (id || !ob) return false;
  for (double m : {2.5, 8.0, 25.0, 100.0}) {
    if (elapsed_sec() >= tcap) break;
    if (merge_dp_range(st, a, b, inA, alpha, mu0 * m, ob, id)) return true;
    if (id || !ob) break;
  }
  return false;
}

NOINL bool lns_merge_dp(State& st, double& alpha, double tcap, Rng& rng, bool thorough) {
  if (N < 6 || elapsed_sec() >= tcap) return false;
  bool any = false; static char inA[MAXN + 2];
  auto try_m = [&](int a, int b, int x1, int x2) -> bool {
    a = max(1, a); b = min(N, b);
    int len = b - a + 1, p = x2 - x1 + 1, q = len - p;
    if (len < 4 || p < 1 || q < 1 || (p + 1) * (q + 1) > 32000) return false;
    memset(inA + a, 0, sizeof(char) * len); for (int k = x1; k <= x2; ++k) inA[k] = 1;
    if (!merge_dp_smart(st, a, b, inA, alpha, tcap)) return false;
    any = true; alpha = g_alpha(st.G); return true;
  };
  int W_def = (no_constraints || avg_win >= 80) ? min(75, max(16, N / 4)) : min(48, max(12, avg_win / 2));
  for (int sw = 0; sw < (thorough ? 10 : 6) && elapsed_sec() < tcap; ++sw) {
    auto wc = get_worst_cuts(st, alpha, 16);
    bool sw_imp = false;
    for (int i = 0; i < min((int)wc.size(), sw ? 4 : (thorough ? 8 : 5)) && !sw_imp && elapsed_sec() < tcap; ++i) {
      int m = wc[i], a = max(1, m - W_def + 1), b = min(N, m + W_def), u = st.pi[m], v = st.pi[m + 1];
      for (int j = 0; j < min(3, cand_out_cnt[u]); ++j) { int p = st.pos[cand_out[u][j]]; if (p > m && p - m <= 125) b = max(b, min(N, p + 6)); }
      for (int j = 0; j < min(3, cand_in_cnt[v]); ++j) { int p = st.pos[cand_in[v][j]]; if (p <= m && m - p <= 125) a = min(a, max(1, p - 6)); }
      while ((m - a + 2) * (b - m + 1) > 32000) { if (m - a > b - m) ++a; else --b; }
      if (try_m(a, b, a, m)) { sw_imp = true; break; }
      for (int j = 0; j < min(2, cand_out_cnt[u]) && !sw_imp && elapsed_sec() < tcap; ++j) {
        int p = st.pos[cand_out[u][j]];
        if (p < m && m - p <= 85) { int qcap = 31000 / (m - p + 1) - 2, a2 = max(1, p - 12); sw_imp = try_m(a2, min(N, m + min(W_def, max(8, qcap - (p - a2)))), p, m - 1); }
      }
      for (int j = 0; j < min(2, cand_in_cnt[v]) && !sw_imp && elapsed_sec() < tcap; ++j) {
        int p = st.pos[cand_in[v][j]];
        if (p > m + 1 && p - m - 1 <= 85) { int qcap = 31000 / (p - m) - 2, b2 = min(N, p + 12); sw_imp = try_m(max(1, m - min(W_def, max(8, qcap - (b2 - p + 1))) + 1), b2, m + 1, p - 1); }
      }
    }
    if (!sw_imp) break;
  }
  if (has_dag && !dense_pins) for (int t = 0; t < (thorough ? 4 : 2) && elapsed_sec() < tcap; ++t) {
    int u = st.pi[rng.rr(1, N)], cur = u; vector<int> ch = {u};
    while ((int)ch.size() < 36 && !tin[cur].empty()) { cur = tin[cur][rng.ri((int)tin[cur].size())]; ch.push_back(cur); }
    cur = u; while ((int)ch.size() < 36 && !tout[cur].empty()) { cur = tout[cur][rng.ri((int)tout[cur].size())]; ch.push_back(cur); }
    int p = (int)ch.size(); if (p < 3) continue;
    int lo = N, hi = 1; for (int x : ch) { lo = min(lo, st.pos[x]); hi = max(hi, st.pos[x]); }
    int ms = min(N, p + 30000 / (p + 1)), a = max(1, lo - max(0, ms - (hi - lo + 1)) / 2), b = min(N, a + ms - 1); a = max(1, b - ms + 1);
    memset(inA + a, 0, sizeof(char) * (b - a + 1)); for (int x : ch) if (st.pos[x] >= a && st.pos[x] <= b) inA[st.pos[x]] = 1;
    if (merge_dp_smart(st, a, b, inA, alpha, tcap)) { any = true; alpha = g_alpha(st.G); }
  }
  if (elapsed_sec() < tcap) {
    int pc = min(24, max(6, N / 20)), ms = min(N, pc + 28000 / (pc + 1));
    int a = ms >= N ? 1 : rng.rr(1, N - ms + 1), b = min(N, a + ms - 1);
    vector<pair<double, int>> bad; bad.reserve(b - a + 1);
    for (int k = a; k <= b; ++k) bad.emplace_back(e_val(st.pi[k - 1], st.pi[k], alpha) + e_val(st.pi[k], st.pi[k + 1], alpha) + rng.r01() * max(1e-4, top_edge_gain * 0.5), k);
    int tk = min(pc, (int)bad.size() / 2);
    if (tk >= 2) {
      nth_element(bad.begin(), bad.begin() + tk, bad.end());
      memset(inA + a, 0, sizeof(char) * (b - a + 1)); for (int i = 0; i < tk; ++i) inA[bad[i].second] = 1;
      if (merge_dp_smart(st, a, b, inA, alpha, tcap)) { any = true; alpha = g_alpha(st.G); }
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
  vector<int> nd(st.pi + a, st.pi + b + 1), sp;
  if (!build_ap_path(nd, alpha, mu_mc, 0.0, 0.0, true, sp, tcap, st.pi[a - 1], st.pi[b + 1])) return false;
  static int cpi[MAXN + 2]; memcpy(cpi, st.pi, sizeof(int) * (N + 2));
  for (int i = 0; i < m; ++i) cpi[a + i] = sp[i];
  i64 ng, ne, nc; bool ok;
  if (!eval_orig(cpi, ng, ne, nc, ok)) return false;
  if (st.cost <= B && !better_val(ng, ne, nc, st.G, st.E, st.cost)) return false;
  st.init(cpi); try_best(st.pi, ng, ne, nc); return true;
}

NOINL bool dag_closure_move(State& st, int a, int c, bool pc) {
  if (a == c) return false;
  int lo = min(a, c), hi = max(a, c), u = st.pi[a], xc = 0, yc = 0;
  static int sub[MAXN + 2], xb[MAXN], yb[MAXN];
  if (c < a) {
    for (int k = c; k < a; ++k) (anc[u].test(st.pi[k]) ? xb[xc++] : yb[yc++]) = st.pi[k];
    xb[xc++] = u; if (!yc) return false;
    memcpy(sub, xb, sizeof(int) * xc); memcpy(sub + xc, yb, sizeof(int) * yc);
  } else {
    xb[xc++] = u;
    for (int k = a + 1; k <= c; ++k) (desc_[u].test(st.pi[k]) ? xb[xc++] : yb[yc++]) = st.pi[k];
    if (!yc) return false;
    memcpy(sub, yb, sizeof(int) * yc); memcpy(sub + yc, xb, sizeof(int) * xc);
  }
  int p = xc + yc;
  for (int i = 0; i < p; ++i) if (lo + i < L[sub[i]] || lo + i > R[sub[i]]) return false;
  i64 dg = 0, de = 0, oic = 0, nic = 0, ro = 0, rn = 0;
  ae(st.pi[lo - 1], sub[0], 1, dg, de); ae(sub[p - 1], st.pi[hi + 1], 1, dg, de);
  ae(st.pi[lo - 1], st.pi[lo], -1, dg, de); ae(st.pi[hi], st.pi[hi + 1], -1, dg, de);
  for (int i = 0; i < p; ++i) {
    int uo = st.pi[lo + i], un = sub[i];
    oic += ro * P[uo]; ro += O[uo]; nic += rn * P[un]; rn += O[un];
    if (i + 1 < p) { ae(un, sub[i + 1], 1, dg, de); ae(uo, st.pi[lo + i + 1], -1, dg, de); }
  }
  i64 ng = st.G + dg, ne = st.E + de, nc = st.cost + nic - oic;
  if (!acc_cand(ng, ne, nc, st.G, st.E, st.cost, pc)) return false;
  memcpy(st.pi + lo, sub, sizeof(int) * p); st.G = ng; st.E = ne; st.cost = nc; st.rebuild_range(lo, hi);
  if (nc <= B) try_best(st.pi, ng, ne, nc);
  return true;
}

// Get worst edge cut positions k in [1..N-1] sorted worst-first
NOINL vector<int> get_worst_cuts(const State& st, double alpha, int limit) {
  if (N < 2) return {};
  vector<pair<double, int>> v; v.reserve(N - 1);
  for (int k = 1; k < N; ++k) v.emplace_back(e_val(st.pi[k], st.pi[k + 1], alpha), k);
  int tk = min(limit, (int)v.size());
  nth_element(v.begin(), v.begin() + tk, v.end());
  sort(v.begin(), v.begin() + tk);
  vector<int> r; r.reserve(tk); for (int i = 0; i < tk; ++i) r.push_back(v[i].second);
  return r;
}

NOINL bool try_cand_blk(State& st, double& alpha, bool do_rev, int a, int b, int c) {
  if (c < 1 || c > N || (c >= a && c <= b)) return false;
  auto ok_mv = [&](i64 dg, i64 de, i64 dc) {
    if (st.cost + dc > B) return false;
    if (Q_s + st.G > 0 && alpha * (double)dg - 2.0e-6 * (double)de - invB * (double)dc <= 1e-13) return false;
    return better_val(st.G + dg, st.E + de, st.cost + dc, st.G, st.E, st.cost);
  };
  i64 dg, de, dc;
  int sa = c > b ? a : c, sb = c > b ? b : a - 1, sc = c > b ? c : b;
  if (c > b ? (c <= R[st.pi[b]]) : (c >= L[st.pi[a]])) {
    ev_shift_r(st, sa, sb, sc, dg, de, dc);
    if (ok_mv(dg, de, dc) && st.can_shift_r(sa, sb, sc)) {
      st.app_shift_r(sa, sb, sc, dg, de, dc); try_best(st.pi, st.G, st.E, st.cost);
      alpha = g_alpha(st.G); return true;
    }
  }
  if (do_rev && b > a && (c > b ? (c <= R[st.pi[a]]) : (c >= L[st.pi[b]]))) {
    ev_rev_shift(st, a, b, c, dg, de, dc);
    if (ok_mv(dg, de, dc) && st.can_rev_shift(a, b, c)) {
      st.app_rev_shift(a, b, c, dg, de, dc); try_best(st.pi, st.G, st.E, st.cost);
      alpha = g_alpha(st.G); return true;
    }
  }
  return false;
}

NOINL bool run_cand_3opt(State& st, double tcap, int K = 18) {
  if (N < 4) return false;
  bool any = false, do_rev = (sym_ratio > 0.35);
  double alpha = g_alpha(st.G);
  auto bad = get_worst_cuts(st, alpha, 16);
  auto try_blk = [&](int a, int b, int c) { return try_cand_blk(st, alpha, do_rev, a, b, c); };
  auto try_span = [&](int lo, int hi, bool use_bad) {
    int xh = st.pi[lo], xt = st.pi[hi];
    for (int j = 0; j < min(K, cand_in_cnt[xh]); ++j) { int q = st.pos[cand_in[xh][j]]; if (try_blk(lo, hi, q > hi ? q : q + 1)) return true; }
    for (int j = 0; j < min(K, cand_out_cnt[xt]); ++j) { int q = st.pos[cand_out[xt][j]]; if (try_blk(lo, hi, q < lo ? q : q - 1)) return true; }
    if (use_bad) {
      for (int bc : bad) if (try_blk(lo, hi, bc > hi ? bc : bc + 1)) return true;
      if (try_blk(lo, hi, 1) || try_blk(lo, hi, N)) return true;
    }
    return false;
  };
  for (int a = 1; a < N && elapsed_sec() < tcap; ++a) {
    int x = st.pi[a];
    for (int i = 0; i < min(K, cand_out_cnt[x]); ++i) {
      int p = st.pos[cand_out[x][i]]; bool hit = false;
      if (p > a + 1) hit = try_span(a + 1, p - 1, true);
      else if (p < a && i < min(K, 8)) {
        for (int bc : bad) if (!hit && bc >= p && bc < a) hit = try_blk(p, bc, a);
        if (!hit && p > 1) for (int j = 0; j < min(K, cand_out_cnt[st.pi[p - 1]]) && !hit; ++j) { int q = st.pos[cand_out[st.pi[p - 1]][j]] - 1; if (q >= p && q < a) hit = try_blk(p, q, a); }
        if (!hit && a < N) for (int j = 0; j < min(K, cand_in_cnt[st.pi[a + 1]]) && !hit; ++j) { int q = st.pos[cand_in[st.pi[a + 1]][j]]; if (q >= p && q < a) hit = try_blk(p, q, a); }
      }
      if (hit) { any = true; break; }
    }
  }
  for (int bi = 0; bi < min((int)bad.size(), 18) && elapsed_sec() < tcap; ++bi) {
    int a = bad[bi]; if (a < 1 || a >= N) continue;
    int x = st.pi[a];
    for (int i = 0; i < min(8, cand_out_cnt[x]); ++i) {
      int p = st.pos[cand_out[x][i]]; bool hit = false;
      if (p > a + 1) { for (int c = p; c <= N && !hit; ++c) hit = try_blk(a + 1, p - 1, c); for (int c = 1; c <= a && !hit; ++c) hit = try_blk(a + 1, p - 1, c); }
      else if (p < a) for (int q = p; q < a && !hit; ++q) hit = try_blk(p, q, a);
      if (hit) { any = true; break; }
    }
  }
  for (int b = 2; b <= N && elapsed_sec() < tcap; ++b) {
    int z = st.pi[b];
    for (int i = 0; i < min(K, cand_in_cnt[z]); ++i) {
      int p = st.pos[cand_in[z][i]];
      if (p < b - 1 && try_span(p + 1, b - 1, false)) { any = true; break; }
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
  bool any = false;
  double alpha = g_alpha(st.G);
  for (int a = 1; a <= N && elapsed_sec() < tcap; ++a) {
    int ua = st.pi[a]; if (is_pinned[ua]) continue;
    for (int ia = 0; ia < min(K, cand_in_cnt[ua]); ++ia) {
      int b = st.pos[cand_in[ua][ia]] + 1;
      if (b < 1 || b > N || b == a || b < L[ua] || b > R[ua]) continue;
      int ub = st.pi[b]; if (is_pinned[ub]) continue;
      for (int ib = 0; ib < min(K, cand_in_cnt[ub]); ++ib) {
        int c = st.pos[cand_in[ub][ib]] + 1;
        if (c < 1 || c > N || c == a || c == b || c < L[ub] || c > R[ub]) continue;
        int uc = st.pi[c]; if (a < L[uc] || a > R[uc] || is_pinned[uc]) continue;
        int q[3], nx[3]; i64 dg, de, dc;
        ev_cyc3(st, a, b, c, q, nx, dg, de, dc);
        if (st.cost + dc > B) continue;
        if (Q_s + st.G > 0 && alpha * (double)dg - 2.0e-6 * (double)de - invB * (double)dc <= 1e-13) continue;
        if (better_val(st.G + dg, st.E + de, st.cost + dc, st.G, st.E, st.cost) && can_cyc3(st, q, nx)) {
          st.pi[q[0]] = nx[0]; st.pi[q[1]] = nx[1]; st.pi[q[2]] = nx[2];
          st.G += dg; st.E += de; st.cost += dc; st.rebuild_range(q[0], q[2]);
          try_best(st.pi, st.G, st.E, st.cost);
          alpha = g_alpha(st.G);
          any = true; goto next_a;
        }
      }
    }
    next_a:;
  }
  return any;
}

// Fast VND with concavity pre-filter, paired budget swap, cand_3opt, cyc3, and adaptive cooldowns
NOINL bool run_vnd(State& st, bool pc, double tcap, bool full = false) {
  bool any = false;
  double alpha = g_alpha(st.G);
  auto upd = [&]() { if (st.cost <= B) { try_best(st.pi, st.G, st.E, st.cost); alpha = g_alpha(st.G); } };
  auto bet = [&](i64 dg, i64 de, i64 dc) -> bool {
    if (pc) return dc < 0;
    if (st.cost + dc > B) return false;
    if (st.cost > B) return true;
    if (Q_s + st.G > 0 && alpha * (double)dg - 2.0e-6 * (double)de - invB * (double)dc <= 1e-13) return false;
    return better_val(st.G + dg, st.E + de, st.cost + dc, st.G, st.E, st.cost);
  };
  for (int pass = 0; pass < 4 && elapsed_sec() < tcap; ++pass) {
    bool imp = false;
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
          if (sc > bsc && (c > a ? st.can_shift_r(a, a, c) : st.can_shift_r(c, a - 1, a))) { bsc = sc; bc_p = c; bg = dg; be = de; bc = dc; }
        };
        for (int i = 0; i < cand_in_cnt[u]; ++i) { int p = st.pos[cand_in[u][i]]; tst(p < a ? p + 1 : p); }
        for (int i = 0; i < cand_out_cnt[u]; ++i) { int p = st.pos[cand_out[u][i]]; tst(p > a ? p - 1 : p); }
        if (bc_p > 0) {
          if (bc_p > a) st.app_shift_r(a, a, bc_p, bg, be, bc); else st.app_shift_r(bc_p, a - 1, a, bg, be, bc);
          upd(); imp = any = true; continue;
        }
      }
      for (int len = (pc || full ? 1 : 2); len <= maxL && a + len - 1 <= N; ++len) {
        int b = a + len - 1, v = st.pi[b]; bool mv = false;
        auto try_c = [&](int c) -> bool {
          if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[v] : c < L[u])) return false;
          int sa = c > b ? a : c, sb = c > b ? b : a - 1, sc = c > b ? c : b;
          i64 dg, de, dc; ev_shift_r(st, sa, sb, sc, dg, de, dc);
          if (!bet(dg, de, dc) || !st.can_shift_r(sa, sb, sc)) return false;
          st.app_shift_r(sa, sb, sc, dg, de, dc); upd(); return true;
        };
        if (pc || full) {
          int step = (N > 250 && len > 5) ? 2 : 1, lim_r = min(N, R[v]), lim_l = max(1, L[u]);
          for (int k = a; k < b; ++k) lim_r = min(lim_r, R[st.pi[k]] + b - k);
          for (int k = b + 1; k <= lim_r; ++k) if (k - len < L[st.pi[k]]) { lim_r = k - 1; break; }
          for (int c = b + 1; c <= lim_r && !mv; c += step) mv = try_c(c);
          for (int k = a + 1; k <= b; ++k) lim_l = max(lim_l, L[st.pi[k]] - (k - a));
          for (int k = a - 1; k >= lim_l; --k) if (k + len > R[st.pi[k]]) { lim_l = k + 1; break; }
          for (int c = a - 1; c >= lim_l && !mv; c -= step) mv = try_c(c);
        } else {
          for (int i = 0; i < min(cand_in_cnt[u], 24) && !mv; ++i) { int p = st.pos[cand_in[u][i]]; mv = try_c(p > b ? p : p + 1); }
          for (int i = 0; i < min(cand_out_cnt[v], 24) && !mv; ++i) { int p = st.pos[cand_out[v][i]]; mv = try_c(p < a ? p : p - 1); }
        }
        if (mv) { imp = any = true; break; }
      }
    }
    for (int a = 1; a < N && elapsed_sec() < tcap; ++a) {
      int u = st.pi[a], lim = min(N, R[u]);
      for (int b = a + 1; b <= lim; ++b) if (L[st.pi[b]] <= a) {
        i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
        if (bet(dg, de, dc) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); upd(); imp = any = true; u = st.pi[a]; lim = min(N, R[u]); }
      }
    }
    if (!pc && (w_spread > 1e-12 || top_edge_gain > 1e-9) && (!dense_pins || full || cd_3opt <= 0) && elapsed_sec() < tcap) {
      bool hit = run_cand_3opt(st, tcap, dense_pins ? 10 : (full ? 20 : 14));
      if (hit) { imp = any = true; upd(); }
      cd_3opt = hit ? 0 : 2;
    } else if (cd_3opt > 0) --cd_3opt;
    if ((sym_ratio > 0.45 || pc || full || cd_two <= 0) && elapsed_sec() < tcap) {
      st.ensure_rev(); bool hit = false;
      for (int a = 1; a < N && elapsed_sec() < tcap; ++a) for (int b = a + 2; b <= N; ++b) {
        if (b > R[st.pi[a]]) break;
        i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
        if (bet(dg, de, dc) && st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); st.ensure_rev(); upd(); hit = imp = any = true; }
      }
      cd_two = hit ? 0 : 5;
    } else if (cd_two > 0) --cd_two;
    if (!pc && (w_spread > 1e-12 || top_edge_gain > 1e-9) && (dense_pins || intervals_tight || full || cd_cyc3 <= 0) && elapsed_sec() < tcap) {
      bool hit = run_cyc3_vnd(st, tcap, (dense_pins || intervals_tight) ? 16 : 10);
      if (hit) { imp = any = true; upd(); }
      cd_cyc3 = hit ? 0 : 5;
    } else if (cd_cyc3 > 0) --cd_cyc3;
    if (has_dag && (pc || full || cd_dag <= 0) && elapsed_sec() < tcap) {
      bool hit = false; int step = (N > 200) ? 3 : 1;
      for (int a = 1; a <= N && elapsed_sec() < tcap; ++a) {
        int u = st.pi[a];
        if (L[u] < a) for (int c = max(L[u], a - 120); c < a; c += step) if (dag_closure_move(st, a, c, pc)) { hit = imp = any = true; break; }
        u = st.pi[a];
        if (R[u] > a) for (int c = min(R[u], a + 120); c > a; c -= step) if (dag_closure_move(st, a, c, pc)) { hit = imp = any = true; break; }
      }
      cd_dag = hit ? 0 : 4;
    } else if (cd_dag > 0) --cd_dag;
    if (!imp) break;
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
    auto strips = get_antichain_strips(st);
    for (int t = 0; t < min((int)strips.size(), thorough ? 16 : 6) && elapsed_sec() < tcap; ++t) {
      auto [a, b] = strips[rng.ri((int)strips.size())];
      if (b - a + 1 < 8) continue;
      if (b - a + 1 > 100) { a = rng.rr(a, b - 60); b = a + 60; }
      if (band_ap_slice(st, a, b, alpha, cost_matters ? 0.3 : 0.0, tcap)) { any = true; alpha = g_alpha(st.G); }
    }
  }
  return any;
}

NOINL bool lns_gap_insert(State& st, bool pc, double& alpha, double tcap, Rng& rng, bool thorough) {
  bool any = false; double mu0 = st.cost >= (i64)((long double)B * 0.96L) ? cur_mu() : invB;
  auto tgi = [&](const vector<pair<int, int>>& bl, double mx) {
    if (bl.size() < 2) return;
    if (hungarian_gap_insert(st, bl, alpha, pc ? invB : mu0, pc, mx, tcap)
        || (!pc && st.cost >= (i64)((long double)B * 0.90L) && elapsed_sec() < tcap && hungarian_gap_insert(st, bl, alpha, max(invB * 4.0, mu0 * 3.5), false, mx, tcap))) { any = true; alpha = g_alpha(st.G); }
  };
  int lo = 1, hi = N;
  if (has_pinned) {
    int bl = 0; for (auto [s, e] : unpinned_spans) if (e - s + 1 > bl) { bl = e - s + 1; lo = s; hi = e; }
    if (bl < 10) return false;
  }
  int sn = hi - lo + 1, km = min(sn / 3, no_constraints ? (thorough ? 120 : 70) : min(40, max(6, avg_win / 2)));
  if (km < 2) return false;
  auto nw = [&](int k) { return e_val(st.pi[k - 1], st.pi[k], alpha) + e_val(st.pi[k], st.pi[k + 1], alpha); };
  vector<pair<int, int>> bl; vector<pair<double, int>> v;
  if (cost_matters && !pc) {
    for (int k = lo; k <= hi; ++k) v.emplace_back((double)O[st.pi[k]] * (double)totP + (double)P[st.pi[k]] * (double)totO, k);
    sort(v.begin(), v.end()); bl.clear();
    if (!rng.ri(2)) { for (int i = 0; i < min(sn, km * 2); ++i) bl.emplace_back(v[i].second, v[i].second); tgi(bl, 0.5); }
    else {
      int pl = max(4, sn / 3), tk = min(pl, rng.rr(10, 28)); vector<pair<double, int>> sb;
      for (int i = 0; i < pl; ++i) sb.emplace_back(nw(v[i].second), v[i].second);
      nth_element(sb.begin(), sb.begin() + tk, sb.end());
      for (int i = 0; i < tk; ++i) bl.emplace_back(sb[i].second, sb[i].second);
      tgi(bl, 1.0);
    }
  }
  if (!pc && elapsed_sec() < tcap) {
    v.clear(); for (int k = lo; k <= hi; ++k) v.emplace_back(nw(k) + rng.r01() * max(1e-4, top_edge_gain * 0.4), k);
    int tk = min(sn, km * 2); nth_element(v.begin(), v.begin() + tk, v.end()); bl.clear();
    for (int i = 0; i < tk; ++i) bl.emplace_back(v[i].second, v[i].second);
    tgi(bl, 1.0);
  }
  if (elapsed_sec() < tcap) {
    int b = !rng.ri(3) && sn >= 24 ? 2 : 1; bl.clear();
    for (int k = lo; k + b - 1 <= hi; k += b + 1) bl.emplace_back(k, k + b - 1);
    for (int i = (int)bl.size() - 1; i > 0; --i) swap(bl[i], bl[rng.ri(i + 1)]);
    if ((int)bl.size() > km) bl.resize(km);
    tgi(bl, rng.ri(2) ? 1.0 : 0.0);
  }
  return any;
}

NOINL bool lns_supernode(State& st, bool pc, double& alpha, double tcap, Rng& rng, bool thorough) {
  bool any = false;
  auto ts = [&](const vector<pair<int, int>>& sg, int bw = 0) {
    if (elapsed_sec() < tcap && supernode_smart(st, sg, alpha, pc, bw, tcap)) { any = true; alpha = g_alpha(st.G); }
  };
  if (N >= 3 && elapsed_sec() < tcap) {
    int W = min(N, thorough ? 12 : 10), step = max(2, W / 2); vector<pair<int, int>> sg;
    for (int a = 1; a <= N - W + 1 && elapsed_sec() < tcap; a += step) { sg.clear(); for (int k = a; k < a + W; ++k) sg.emplace_back(k, k); ts(sg); }
    if (N > W) { sg.clear(); for (int k = N - W + 1; k <= N; ++k) sg.emplace_back(k, k); ts(sg); }
  }
  if (N > 12 && elapsed_sec() < tcap) {
    ts(split_worst(st, 1, N, thorough ? 13 : 12, alpha, pc, rng, 0));
    ts(split_worst(st, 1, N, 12, alpha, pc, rng, 1));
    if (!pc && thorough) ts(split_worst(st, 1, N, min(N, 20), alpha, false, rng, 0), 48);
    auto wc = get_worst_cuts(st, alpha, 24);
    for (int t = 0; t < min((int)wc.size(), thorough ? 10 : 4) && elapsed_sec() < tcap; ++t) {
      int k0 = wc[t], x = st.pi[k0], y = st.pi[k0 + 1]; vector<int> pts = {k0};
      for (int i = 0; i < min(4, cand_out_cnt[x]); ++i) { int p = st.pos[cand_out[x][i]]; if (p > 1) pts.push_back(p - 1); }
      for (int i = 0; i < min(4, cand_in_cnt[y]); ++i) { int p = st.pos[cand_in[y][i]]; if (p < N) pts.push_back(p); }
      for (int ok : wc) { if ((int)pts.size() >= 12) break; if (abs(ok - k0) <= 180) pts.push_back(ok); }
      if ((int)pts.size() > 12) pts.resize(12);
      auto sg = split_from_cuts(1, N, std::move(pts));
      if ((int)sg.size() >= 3 && (int)sg.size() <= 13) ts(sg);
    }
    for (int t = 0; t < (thorough ? 16 : 8) && elapsed_sec() < tcap; ++t) {
      int sp = rng.rr(min(N, 18), N), a = rng.rr(1, N - sp + 1);
      ts(split_worst(st, a, a + sp - 1, thorough ? rng.rr(11, 13) : 11, alpha, pc, rng, t % 4));
    }
  }
  return any;
}

NOINL bool lns_subrange_beam(State& st, double& alpha, double tcap, Rng& rng, bool thorough) {
  if (N < 14 || elapsed_sec() >= tcap) return false;
  bool any = false;
  if (!no_constraints) {
    auto wc = get_worst_cuts(st, alpha, 20);
    int nb = min((int)wc.size(), thorough ? 6 : 3), tot = nb + (thorough ? 4 : 2);
    vector<pair<int, int>> sg; sg.reserve(48);
    for (int i = 0; i < tot && elapsed_sec() < tcap; ++i) {
      int W = min(N, rng.rr(22, thorough ? 44 : 34));
      int a = i < nb ? clamp(wc[i] - W / 2 + rng.rr(-4, 4), 1, N - W + 1) : rng.rr(1, N - W + 1);
      sg.clear(); for (int k = a; k < a + W; ++k) sg.emplace_back(k, k);
      if (supernode_smart(st, sg, alpha, false, 48, tcap)) { any = true; alpha = g_alpha(st.G); }
    }
  }
  if (N > 20 && elapsed_sec() < tcap) for (int i = 0; i < (thorough ? 2 : 1) && elapsed_sec() < tcap; ++i) {
    int sp = i ? rng.rr(min(N, 40), N) : N, a = i ? rng.rr(1, N - sp + 1) : 1;
    if (supernode_smart(st, split_worst(st, a, a + sp - 1, min(sp, rng.rr(18, 30)), alpha, false, rng, i), alpha, false, 56, tcap)) {
      any = true; alpha = g_alpha(st.G);
    }
  }
  return any;
}

NOINL bool lns_indep_hung(State& st, bool pc, double& alpha, double tcap, Rng& rng, bool thorough) {
  bool any = false; double mu0 = st.cost >= (i64)((long double)B * 0.96L) ? cur_mu() : invB;
  auto shuf = [&](vector<int>& v) { for (int i = (int)v.size() - 1; i > 0; --i) swap(v[i], v[rng.ri(i + 1)]); };
  auto try_h = [&](const vector<int>& ss, double mix) {
    if (pc) { if (hungarian_indep(st, ss, 0.0, invB, true, mix, tcap)) any = true; return; }
    if (hungarian_indep(st, ss, alpha, mu0, false, mix, tcap) || (st.cost >= (i64)((long double)B * 0.90L) && elapsed_sec() < tcap && hungarian_indep(st, ss, alpha, max(invB * 4.0, mu0 * 4.0), false, mix, tcap))) { any = true; alpha = g_alpha(st.G); }
  };
  for (int par = 1; par <= 2 && elapsed_sec() < tcap; ++par) {
    vector<int> ss; for (int k = par; k <= N; k += 2) ss.push_back(k);
    if (has_dag) shuf(ss);
    if (thorough || (int)ss.size() <= 160) try_h(ss, 1.0);
    else { int mid = (int)ss.size() / 2; try_h({ss.begin(), ss.begin() + mid}, 1.0); if (elapsed_sec() < tcap) try_h({ss.begin() + mid, ss.end()}, 1.0); }
  }
  for (int t = 0; t < (dense_pins || thorough ? 10 : 5) && elapsed_sec() < tcap; ++t) {
    int sp = t % 3 == 0 ? N : rng.rr(min(N, 25), min(N, max(45, avg_win * 2))), a = rng.rr(1, N - sp + 1), b = a + sp - 1;
    vector<int> ss; for (int k = a + rng.ri(2); k <= b; k += 2) ss.push_back(k);
    shuf(ss); if ((int)ss.size() > (thorough ? 140 : 85)) ss.resize(thorough ? 140 : 85);
    try_h(ss, t % 3 == 0 ? 1.0 : (t % 3 == 1 ? 0.5 : 0.0));
  }
  if (cost_matters && N >= 16 && elapsed_sec() < tcap) {
    int r0 = rng.rr(0, N - 1), bw = min(N, max(30, N / 4)); vector<int> ss;
    for (int k = 1; k <= N; ++k) if (abs(smith_rk[st.pi[k]] - r0) <= bw) ss.push_back(k);
    shuf(ss); if ((int)ss.size() > 120) ss.resize(120);
    try_h(ss, 1.0);
  }
  return any;
}

NOINL bool run_lns(State& st, bool pc, double tcap, Rng& rng, bool thorough) {
  bool any = false;
  double alpha = g_alpha(st.G);
  if (!pc && (w_spread > 1e-12 || top_edge_gain > 1e-9) && N >= 6 && elapsed_sec() < tcap) {
    if (lns_merge_dp(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.55), rng, thorough)) any = true;
    if (!no_constraints && N >= 14 && elapsed_sec() < tcap && lns_subrange_beam(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.45), rng, thorough)) any = true;
    if ((no_constraints || avg_win >= 60) && elapsed_sec() < tcap && lns_band_ap(st, alpha, min(tcap, elapsed_sec() + (tcap - elapsed_sec()) * 0.45), rng, thorough)) any = true;
    if (no_constraints && N >= 20 && elapsed_sec() < tcap && lns_subrange_beam(st, alpha, tcap, rng, thorough)) any = true;
  }
  if (!dense_pins && N >= 10 && elapsed_sec() < tcap && (no_constraints || avg_win >= 20) && lns_gap_insert(st, pc, alpha, tcap, rng, thorough)) any = true;
  if (lns_supernode(st, pc, alpha, tcap, rng, thorough)) any = true;
  if (N >= 4 && elapsed_sec() < tcap && lns_indep_hung(st, pc, alpha, tcap, rng, thorough)) any = true;
  return any;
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

NOINL void run_sa(State& st, double t_end, Rng& rng, double t0s = 1.0, double t1s = 1.0, bool pc = false) {
  double ts = elapsed_sec(), dur = t_end - ts; if (dur <= 0.002 || N <= 2) return;
  auto pci = [&](int u) { return st.pos[cand_in[u][rng.pick_cand(cand_in_cnt[u])]]; };
  auto pco = [&](int u) { return st.pos[cand_out[u][rng.pick_cand(cand_out_cnt[u])]]; };
  double T0, T1;
  if (pc) { T0 = max(1.0, 0.02 * (double)B / max(1, N)); T1 = 1e-4; }
  else {
    double bt = max(top_edge_gain * 0.55, w_spread * 0.7), f0 = fast_obj(st.G, st.E, st.cost); vector<double> ng;
    for (int t = 0; t < 350 && ng.size() < 180; ++t) {
      int a = rng.rr(1, N), u = st.pi[a], c;
      if (cand_in_cnt[u] && (t & 1)) { c = pci(u); if (c < a) ++c; }
      else if (cand_out_cnt[u]) { c = pco(u); if (c > a) --c; }
      else c = rng.rr(L[u], R[u]);
      if (c == a || c < L[u] || c > R[u]) continue;
      int sa = c > a ? a : c, sb = c > a ? a : a - 1, sc = c > a ? c : a; i64 dg, de, dc;
      ev_shift_r(st, sa, sb, sc, dg, de, dc);
      double df = fast_obj(st.G + dg, st.E + de, st.cost + dc) - f0;
      if (df < -1e-9 && df > -0.2) ng.push_back(-df);
    }
    if (ng.size() >= 16) { size_t q = ng.size() / 2; nth_element(ng.begin(), ng.begin() + q, ng.end()); bt = ng[q] * 0.55; }
    bt = clamp(bt, 8e-5, 0.04); T0 = bt * t0s; T1 = min(T0 * 0.4, max(1.5e-7, bt * 0.002 * t1s));
  }
  double lam = mu_lam, rho = st.cost > B ? max(50.0, mu_lam * 4.0) : max(18.0, mu_lam * 2.0), clg = 0.0, ciq = 0.0;
  auto slg = [&]() { i64 qg = Q_s + st.G; clg = qg > 0 ? log((double)qg) : -30.0; ciq = qg > 0 ? 1.0 / (double)qg : 0.0; };
  slg();
  auto ep = [&](i64 g, i64 e, i64 c) -> double {
    if (pc) return -(double)c;
    double x = (double)(g - st.G) * ciq, lf = (ciq > 0.0 && fabs(x) < 0.04) ? (clg + x * (1.0 - x * (0.5 - x / 3.0))) : (Q_s + g > 0 ? log((double)(Q_s + g)) : -30.0);
    double t = lam + rho * ((double)(c - B) * invB);
    return lf - invB * (double)c - 2.0e-6 * (double)e - (t > 0.0 ? 0.5 * t * t / rho : 0.0);
  };
  double cf = ep(st.G, st.E, st.cost), T = T0, lr = log(T1 / T0), gs = 0.0; int gc = 0;
  i64 bc = st.cost; static int ba[MAXN + 2]; if (pc) memcpy(ba, st.pi, sizeof(int) * (N + 2));
  auto acc = [&](i64 dg, i64 de, i64 dc) -> bool { double nf = ep(st.G + dg, st.E + de, st.cost + dc); return nf >= cf || rng.rlog() * T < nf - cf; };
  auto done = [&]() {
    if (pc) { cf = -(double)st.cost; if (st.cost < bc) { bc = st.cost; memcpy(ba, st.pi, sizeof(int) * (N + 2)); } }
    else { slg(); cf = ep(st.G, st.E, st.cost); }
    if (st.cost <= B) try_best(st.pi, st.G, st.E, st.cost);
  };
  auto tsh = [&](int a, int b, int c) {
    if (c < 1 || c > N || (c >= a && c <= b) || (c > b ? c > R[st.pi[b]] : c < L[st.pi[a]])) return;
    int sa = c > b ? a : c, sb = c > b ? b : a - 1, sc = c > b ? c : b; i64 dg, de, dc;
    ev_shift_r(st, sa, sb, sc, dg, de, dc);
    if (acc(dg, de, dc) && st.can_shift_r(sa, sb, sc)) { st.app_shift_r(sa, sb, sc, dg, de, dc); done(); }
  };
  int c1 = 360, c2 = 620, c3 = 860, wt = c3 + (sym_ratio > 0.65 ? 160 : (sym_ratio > 0.35 ? 65 : 20));
  bool uc = !pc && (w_spread > 1e-12 || top_edge_gain > 1e-9);
  i64 lg = st.G; int nu = (int)unpinned_pos.size();
  auto pu = [&]() { return (pinned_cnt > 0 && nu > 0) ? unpinned_pos[rng.ri(nu)] : rng.rr(1, N); };
  vector<int> bad = uc ? get_worst_cuts(st, g_alpha(st.G), 44) : vector<int>{};
  for (u64 it = 0; ; ++it) {
    if (pc && st.cost <= B) break;
    if (!pc && (it & 63) == 0) { gs += (double)(st.cost - B) * invB; ++gc; }
    if ((it & 4095) == 0) {
      double nw = elapsed_sec(); if (nw >= t_end) break;
      double pr = (nw - ts) / dur; T = T0 * exp(lr * pr);
      if (!pc && gc > 0) {
        double gb = gs / gc; gs = 0.0; gc = 0; lam = clamp(lam + 0.35 * rho * gb, 0.0, 500.0);
        if (gb > 0.0 || (pr > 0.88 && st.cost > B)) rho = min(1e7, rho * (pr > 0.88 ? 2.8 : 1.7));
        else if (gb < -0.015) rho = max(8.0, rho * 0.82);
        cf = ep(st.G, st.E, st.cost);
      }
      if (uc && (it & 16383) == 0) bad = get_worst_cuts(st, g_alpha(st.G), 44);
      if (!pc && (it & 65535) == 0 && llabs(st.G - lg) > max(5000LL, (Q_s + lg) / 25)) { lg = st.G; rebuild_candidates(g_alpha(st.G)); }
    }
    int mv = rng.ri(wt);
    if (mv < c1) {
      int a = pu(), u = st.pi[a], c;
      if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) {
        if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) { c = pci(u); if (c < a) ++c; }
        else { c = pco(u); if (c > a) --c; }
      } else { int rad = rng.ri(2) ? N : min(N, max(8, avg_win / 2)); c = rng.rr(max(L[u], a - rad), min(R[u], a + rad)); }
      tsh(a, a, c);
    } else if (mv < c2) {
      int a, b, c = -1, rr = rng.ri(100), bs = (int)bad.size();
      if (uc && bs && rr < 28) {
        int k1 = bad[rng.ri(min(bs, 18))], x = st.pi[k1]; if (!cand_out_cnt[x]) continue;
        int p = pco(x);
        if (p > k1 + 1) { a = k1 + 1; b = p - 1; }
        else if (p < k1) { int q = bs >= 2 && !rng.ri(2) ? bad[rng.ri(bs)] : rng.rr(p, k1 - 1); a = p; b = (q >= p && q < k1) ? q : rng.rr(p, k1 - 1); c = k1; }
        else continue;
      } else if (bs >= 3 && rr < 60) {
        int lm = rng.ri(100) < 70 ? min(bs, 18) : bs, k1 = bad[rng.ri(lm)], k2 = bad[rng.ri(lm)];
        if (k1 == k2) continue;
        if (k1 > k2) swap(k1, k2);
        a = k1 + 1; b = k2;
      } else {
        int r = rng.ri(100), len = rng.rr(2, max(2, min(N - 1, r < 45 ? 5 : (r < 78 ? 20 : max(2, N / 3)))));
        a = rng.rr(1, N - len + 1); b = a + len - 1;
      }
      int u = st.pi[a], v = st.pi[b];
      if (c < 1) {
        if (uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[v])) {
          if ((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[v]) { int p = pci(u); c = p > b ? p : p + 1; }
          else { int p = pco(v); c = p < a ? p : p - 1; }
        } else c = (bs && !rng.ri(2)) ? bad[rng.ri(bs)] : rng.rr(L[u], R[v]);
      }
      tsh(a, b, c);
    } else if (mv < c3) {
      int a = pu(), u = st.pi[a], b = (!rng.ri(5) && a < N) ? a + 1 : ((uc && rng.ri(100) < 72 && (cand_in_cnt[u] || cand_out_cnt[u])) ? (((!rng.ri(2) && cand_in_cnt[u]) || !cand_out_cnt[u]) ? pci(u) + 1 : pco(u) - 1) : rng.rr(L[u], R[u]));
      if (b < 1 || b > N || b == a) continue;
      if (a > b) swap(a, b);
      if (b > R[st.pi[a]] || a < L[st.pi[b]]) continue;
      i64 dg, de, dc; ev_swap1(st, a, b, dg, de, dc);
      if (acc(dg, de, dc) && st.can_swap1(a, b)) { st.app_swap1(a, b, dg, de, dc); done(); }
    } else {
      int a = pu(); if (a >= N) continue; int lm = min(N, R[st.pi[a]]); if (lm <= a) continue;
      int b = (uc && sym_ratio > 0.45 && rng.ri(100) < 70 && a > 1 && cand_out_cnt[st.pi[a - 1]]) ? pco(st.pi[a - 1]) : rng.rr(a + 1, rng.ri(2) ? min(lm, a + max(4, min(60, avg_win))) : lm);
      if (b <= a || b > lm || a < L[st.pi[b]]) continue;
      i64 dg, de, dc; ev_rev(st, a, b, dg, de, dc);
      if (acc(dg, de, dc) && st.can_rev(a, b)) { st.app_rev(a, b, dg, de, dc); done(); }
    }
  }
  if (pc) { if (st.cost > bc) st.init(ba); }
  else if (has_best && best_cost >= (i64)((long double)B * 0.94L)) mu_lam = clamp(0.5 * mu_lam + 0.5 * lam, 0.0, 200.0);
  else mu_lam *= 0.5;
}

NOINL void repair_budget(State& st, double tcap, Rng& rng) {
  if (st.cost <= B) return;
  run_vnd(st, true, min(tcap, elapsed_sec() + 0.14), true); if (st.cost <= B) return;
  run_lns(st, true, min(tcap, elapsed_sec() + 0.14), rng, true); if (st.cost <= B) return;
  run_sa(st, tcap, rng, 1.0, 1.0, true);
  if (st.cost <= B) { try_best(st.pi, st.G, st.E, st.cost); return; }
  if (elapsed_sec() < tcap) run_vnd(st, true, tcap, true);
}

NOINL void perturb(State& st, Rng& rng, int str) {
  if (N < 8 || str <= 0) return;
  int app = 0, nu = (int)unpinned_pos.size(); i64 limc = (i64)(B * 1.04);
  for (int t = 0; t < str * 14 && app < str; ++t) {
    i64 dg, de, dc;
    if (!dense_pins && !rng.ri(2)) {
      int len = rng.rr(1, min(max(1, N / 6), 30)), a = rng.rr(1, N - len + 1), b = a + len - 1, c = rng.rr(L[st.pi[a]], R[st.pi[b]]);
      if (c >= a && c <= b) continue;
      int sa = c > b ? a : c, sb = c > b ? b : a - 1, sc = c > b ? c : b;
      if (st.can_shift_r(sa, sb, sc)) { ev_shift_r(st, sa, sb, sc, dg, de, dc); if (st.cost + dc <= limc) { st.app_shift_r(sa, sb, sc, dg, de, dc); if (st.cost <= B) try_best(st.pi, st.G, st.E, st.cost); ++app; } }
    } else {
      int a = (pinned_cnt > 0 && nu > 0) ? unpinned_pos[rng.ri(nu)] : rng.rr(1, N - 1);
      if (a >= N || is_pinned[st.pi[a]] || R[st.pi[a]] <= a) continue;
      int b = rng.rr(a + 1, min(N, R[st.pi[a]])); if (is_pinned[st.pi[b]]) continue;
      if (st.can_swap1(a, b)) { ev_swap1(st, a, b, dg, de, dc); if (st.cost + dc <= limc) { st.app_swap1(a, b, dg, de, dc); if (st.cost <= B) try_best(st.pi, st.G, st.E, st.cost); ++app; } }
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
  return (pr < N ? e_val(pr, u, c.av) : 0.0) - c.cw * 0.002 * (double)sidney_rk[u] / N + (R[u] - k < 5 ? 1e-4 / max(1, R[u] - k + 1) : 0.0);
}
double edf_ap_guide(int u, int pr, int, void* p) {
  const auto& c = *(const EdfAp*)p;
  return ((pr < N && c.nap[pr] == u) ? 10.0 : 0.0) + (pr < N ? e_val(pr, u, c.av) : 0.0) - 0.0004 * (cost_matters ? (double)sidney_rk[u] : 0.5 * (L[u] + R[u])) / N;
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

NOINL void phase_ap_bands(vector<CS>& inits, double alpha_ap, double ap_cap) {
  auto grp_smith = [&](const vector<int>& arr) {
    vector<vector<int>> g;
    for (size_t i = 0; i < arr.size(); ) {
      size_t j = i + 1; while (j < arr.size() && O[arr[i]] * P[arr[j]] == O[arr[j]] * P[arr[i]]) ++j;
      g.emplace_back(arr.begin() + i, arr.begin() + j); i = j;
    }
    return g;
  };
  vector<int> smv(smith_ord, smith_ord + N);
  auto sg = grp_smith(smv);
  if (sg.size() >= 2 && sg.size() <= 32) run_groups_ap(inits, sg, alpha_ap, ap_cap, 31, 0.0);
  vector<pair<double, int>> sens; sens.reserve(N);
  for (int i = 0; i < N; ++i) sens.emplace_back((double)O[i] * (double)totP + (double)P[i] * (double)totO, i);
  sort(sens.begin(), sens.end());
  if (sens[0].first < 0.05 * sens[N / 2].first && elapsed_sec() < ap_cap) {
    int kf = 0; while (kf < N / 2 && sens[kf].first < 0.05 * sens[N / 2].first) ++kf;
    if (kf >= 4 && kf <= N - 4) {
      vector<char> is_f(N, 0); vector<int> fnd, bnd;
      for (int i = 0; i < kf; ++i) { is_f[sens[i].second] = 1; fnd.push_back(sens[i].second); }
      for (int i = 0; i < N; ++i) if (!is_f[smith_ord[i]]) bnd.push_back(smith_ord[i]);
      auto bgrps = grp_smith(bnd);
      if (bgrps.size() > 12) { bgrps.clear(); for (int bi = 0; bi < 4; ++bi) bgrps.emplace_back(bnd.begin() + bi * bnd.size() / 4, bnd.begin() + (bi + 1) * bnd.size() / 4); }
      int nb = (int)bgrps.size(); vector<i64> preO(nb + 1, 0), sufP(nb + 1, 0);
      for (int c = 0; c < nb; ++c) { i64 o = 0, p = 0; for (int v : bgrps[c]) { o += O[v]; p += P[v]; } preO[c + 1] = preO[c] + o; sufP[c] = p; }
      for (int c = nb - 1; c >= 0; --c) sufP[c] += sufP[c + 1];
      auto aug = bgrps;
      for (int em = 0; em < 3; ++em) {
        auto aug2 = bgrps;
        for (int u : fnd) {
          int bc = 0; double bs = -1e30;
          for (int c = 0; c < nb; ++c) {
            double mi = -1e30, mo = -1e30;
            for (int v : aug[c]) if (v != u) { mi = max(mi, e_val(v, u, alpha_ap)); mo = max(mo, e_val(u, v, alpha_ap)); }
            double sc = mi + mo - invB * (double)(P[u] * preO[c] + O[u] * sufP[c + 1]);
            if (sc > bs) { bs = sc; bc = c; }
          }
          aug2[bc].push_back(u);
        }
        aug = std::move(aug2);
        if (em == 0 || em == 2) run_groups_ap(inits, aug, alpha_ap, ap_cap, em ? 130 : 30, 0.0);
      }
    }
  }
  for (int K : {2, 3, 4, 5, 6, 8, 12, 16, 24}) if (K * 3 <= N && elapsed_sec() < ap_cap) {
    vector<vector<int>> bg; for (int bi = 0; bi < K; ++bi) bg.emplace_back(smith_ord + bi * N / K, smith_ord + (bi + 1) * N / K);
    run_groups_ap(inits, bg, alpha_ap, ap_cap, 32 + K, 0.25);
    if (K <= 3 && elapsed_sec() < ap_cap) run_groups_ap(inits, bg, alpha_ap, ap_cap, 160 + K, 1.8);
    if (K <= 8 && K != 5) {
      int sh = N / (2 * K); vector<vector<int>> sbg; sbg.emplace_back(smith_ord, smith_ord + sh);
      for (int bi = 0; bi < K - 1; ++bi) sbg.emplace_back(smith_ord + sh + bi * N / K, smith_ord + sh + (bi + 1) * N / K);
      sbg.emplace_back(smith_ord + sh + (K - 1) * N / K, smith_ord + N);
      run_groups_ap(inits, sbg, alpha_ap, ap_cap, 132 + K, 0.25);
    }
    if (K == 8) for (int fi = 0; fi < 3 && elapsed_sec() < ap_cap; ++fi) {
      double cap_dc = (fi == 0 ? 0.005 : (fi == 1 ? 0.02 : 0.06)) * (double)B; vector<vector<int>> cbg;
      for (int i = 0; i < N; ) {
        vector<int> grp; i64 gO = 0, gP = 0, rc = 0;
        while (i < N) { int u = smith_ord[i]; i64 ar = O[u] * gP - P[u] * gO; if (!grp.empty() && (double)(rc + ar) > cap_dc) break; rc += ar; gO += O[u]; gP += P[u]; grp.push_back(u); ++i; }
        cbg.push_back(std::move(grp));
      }
      if (cbg.size() >= 2 && cbg.size() <= 40) run_groups_ap(inits, cbg, alpha_ap, ap_cap, 170 + fi, 0.4);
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
  if (has_dag && (no_win || avg_win > N / 2)) {
    int ml = *max_element(dag_lvl, dag_lvl + N);
    if (ml >= 1 && ml <= 30) {
      vector<vector<int>> lg(ml + 1); for (int i = 0; i < N; ++i) lg[dag_lvl[i]].push_back(i);
      run_groups_ap(inits, lg, alpha_ap, ap_cap, 56, cost_matters ? 0.2 : 0.0);
    }
  }
}

NOINL void phase_ap(vector<CS>& inits, double& alpha_ap, double ap_cap,
                    vector<pair<int, int>>& ap_seed_pure, vector<pair<int, int>>& ap_seed_win) {
  vector<int> all(N); iota(all.begin(), all.end(), 0);
  double a_lo = alpha_ap;
  i64 g0 = run_ap_one(inits, all, a_lo, 0.0, 0.0, 0.0, 20, ap_cap, &ap_seed_pure);
  if (g0 >= 0 && a_lo * (double)(Q_s + g0) < 0.94 && elapsed_sec() < ap_cap) {
    double lo = a_lo, hi = min(a_lo * 25.0, g_alpha(g0));
    long double best_p = has_best ? best_pts : -1.0L;
    for (int it = 0; it < 5 && hi > lo * 1.05 && elapsed_sec() < ap_cap; ++it) {
      double mid = sqrt(lo * hi);
      vector<pair<int, int>> tmp_e;
      i64 gm = run_ap_one(inits, all, mid, 0.0, 0.0, 0.0, 29, ap_cap, &tmp_e);
      if (gm < 0) break;
      if (mid * (double)(Q_s + gm) < 1.0) lo = mid; else hi = mid;
      if (has_best && best_pts > best_p) { best_p = best_pts; if (!tmp_e.empty()) ap_seed_pure = std::move(tmp_e); }
    }
    alpha_ap = sqrt(lo * hi);
  }
  if (cost_matters && no_constraints) {
    double full_cap = min(ap_cap, elapsed_sec() + 0.14);
    double mcs[] = {0.5, 2.0, 8.0, 25.0};
    for (int i = 0; i < 4 && elapsed_sec() < full_cap; ++i) run_ap_one(inits, all, alpha_ap, mcs[i], 0.0, 0.0, 21 + i, full_cap, nullptr);
    double qks[] = {0.003, 0.015};
    for (int i = 0; i < 2 && elapsed_sec() < full_cap; ++i) run_ap_one(inits, all, alpha_ap, 0.0, qks[i], 0.0, 25 + i, full_cap, nullptr);
  } else if (!no_constraints && elapsed_sec() < ap_cap) {
    run_ap_one(inits, all, alpha_ap, cost_matters ? 1.0 : 0.0, 0.0, 0.0025, 28, ap_cap, &ap_seed_win);
    if (!cost_matters && elapsed_sec() < ap_cap) run_ap_one(inits, all, alpha_ap, 0.0, 0.0, 0.006, 27, ap_cap, nullptr);
  }
  if (no_constraints && cost_matters && N >= 20) phase_ap_bands(inits, alpha_ap, ap_cap);
  if (!no_constraints && elapsed_sec() < ap_cap) phase_ap_constrained(inits, alpha_ap, ap_cap);
}

bool partition_crossover(const int* pA, const int* pB, double alpha);
NOINL void phase_mf_beam_p0(vector<CS>& inits, double alpha_ap, bool edge_matters,
                            const vector<pair<int, int>>& ap_seed_pure, const vector<pair<int, int>>& ap_seed_win, Rng& rng) {
  static int tpi[MAXN + 2], bpi[MAXN + 2];
  double mf_cap = min(TL * 0.30, elapsed_sec() + 0.14);
  if (edge_matters && elapsed_sec() < mf_cap) {
    struct MfCfg { double mcw; int seed; double jit; bool reg; double ww; bool soft; };
    MfCfg cfgs[] = {
      {0.0, 0, 0.0, true, 0.0025, false},
      {cost_matters ? 0.5 : 0.0, 2, 0.0, true, 0.002, true},
      {cost_matters ? 0.5 : 0.0, 1, 0.0, true, 0.002, false},
      {0.8, 0, 0.0, false, 0.0, false},
      {0.0, 2, max(1e-4, top_edge_gain * 0.25), true, 0.002, true},
      {cost_matters ? 0.5 : 0.0, 0, max(1e-4, top_edge_gain * 0.35), true, 0.002, false},
    };
    for (int i = 0; i < 6 && elapsed_sec() < mf_cap; ++i) {
      const vector<pair<int, int>>* sd = (cfgs[i].seed == 1) ? &ap_seed_pure : ((cfgs[i].seed == 2) ? &ap_seed_win : nullptr);
      if (sd && sd->empty()) continue;
      if (cfgs[i].mcw > 0 && !cost_matters) continue;
      vector<pair<int, int>> segs;
      if (build_multi_fragment(tpi, alpha_ap, cfgs[i].mcw, sd, cfgs[i].jit, rng, mf_cap, &segs, cfgs[i].reg, no_constraints ? 0.0 : cfgs[i].ww, cfgs[i].soft)) {
        if ((int)segs.size() >= 2 && (int)segs.size() <= 48 && elapsed_sec() < mf_cap) {
          State ts; ts.init(tpi); supernode_smart(ts, segs, alpha_ap, false, (int)segs.size() <= 13 ? 0 : 48, mf_cap); memcpy(tpi, ts.pi, sizeof(int) * (N + 2));
        }
        add_cand(inits, tpi, 60 + i);
      }
    }
  }

  double bm_cap = min(TL * 0.56, elapsed_sec() + (max_active <= 64 ? min(0.95, TL * 0.25) : min(1.05, TL * 0.28)));
  if (!no_constraints && edge_matters && elapsed_sec() < bm_cap) {
    double ba = has_best ? g_alpha(best_G) : alpha_ap;
    i64 g = 0, e = 0, c = 0; bool unc = false;
    auto run_fb = [&](double al, double mu, int bw, bool hp, int tg, double mcw, bool uap, bool bwd, int* out_p = nullptr) {
      if (elapsed_sec() >= bm_cap) return false;
      bool u = false;
      if (!frontier_beam(al, 2.0e-6, mu, bw, hp, tpi, g, e, c, bm_cap, &u, mcw, uap, bwd)) return false;
      if (c > B && cost_matters) { ratio_repair(tpi); bool ok; eval_orig(tpi, g, e, c, ok); }
      add_cand(inits, tpi, tg); unc = u;
      if (out_p) memcpy(out_p, tpi, sizeof(int) * (N + 2));
      return true;
    };
    if (max_active <= 64) {
      int bw_f = clamp(450000 / max(1, N * max(8, max_active)), 220, 900);
      double mc0 = cost_matters ? 0.5 : 0.0, t0 = elapsed_sec();
      bool ok0 = run_fb(ba, cost_matters ? invB : 0.0, bw_f, true, 70, mc0, true, false, bpi);
      double dt0 = max(0.012, elapsed_sec() - t0);
      if (has_best) ba = g_alpha(best_G);
      int bw2 = bw_f;
      if (!unc && elapsed_sec() < bm_cap) {
        double rem = bm_cap - elapsed_sec();
        bw2 = clamp((int)(bw_f * (rem * 0.40 / dt0)), bw_f + 80, max_active <= 40 ? 18000 : 3200);
        ok0 = run_fb(ba, cost_matters ? invB : 0.0, bw2, true, 71, mc0, true, false, bpi) || ok0;
        if (has_best) ba = g_alpha(best_G);
      }
      if (ok0 && unc && c <= B && elapsed_sec() < bm_cap) {
        double ba2 = g_alpha(g); bool hp_ex = (B == dag_pair_lb);
        for (int it = 0; it < 3 && elapsed_sec() < bm_cap; ++it) {
          if (!run_fb(ba2, invB, max(2500, bw2), hp_ex, 73 + it, 0.0, false, false) || !unc || c > B) break;
          double na = g_alpha(g);
          if (fabs(na - ba2) <= ba2 * 1e-7) { proved_exact = true; break; }
          ba2 = na;
        }
      }
      if (!proved_exact && elapsed_sec() < bm_cap) {
        int bwb = clamp(bw2, 350, 2200);
        if (run_fb(ba, cost_matters ? invB : 0.0, bwb, true, 72, mc0, true, true) && ok0)
          partition_crossover(bpi, tpi, ba);
        if (cost_matters && elapsed_sec() < bm_cap) {
          run_fb(ba, invB * 3.0, min(1000, bw_f * 2), true, 76, 1.0, true, false);
          if (has_best && best_cost >= (i64)((long double)B * 0.96L) && elapsed_sec() < bm_cap)
            run_fb(ba, invB * 10.0, min(900, bw_f * 2), true, 77, 1.0, true, false);
        }
      }
    } else {
      int bw1 = has_pav_diff ? 280 : (max_active <= 120 ? 520 : 340);
      double mu1 = cost_matters ? (has_pav_diff ? invB * 3.0 : invB) : 0.0;
      double mc1 = cost_matters ? (has_pav_diff ? 0.0 : 0.75) : 0.0, t0 = elapsed_sec();
      bool ok0 = run_fb(ba, mu1, bw1, true, 70, mc1, !has_pav_diff, false, bpi);
      double dt0 = max(0.015, elapsed_sec() - t0); i64 lc = c;
      if (has_best) ba = g_alpha(best_G);
      if (elapsed_sec() < bm_cap) {
        double rem = bm_cap - elapsed_sec();
        int bw2 = clamp((int)(bw1 * (rem * 0.44 / dt0)), bw1 + 60, has_pav_diff ? 700 : 1200);
        double mu2 = has_pav_diff ? (lc > B ? mu1 * 1.6 : max(invB, mu1 * 0.65)) : mu1;
        double mc2 = cost_matters ? (has_pav_diff ? 0.0 : 1.0) : 0.0;
        ok0 = run_fb(ba, mu2, bw2, true, 71, mc2, !has_pav_diff, false, bpi) || ok0;
        if (has_best) ba = g_alpha(best_G);
        if (elapsed_sec() < bm_cap) {
          int bwb = min(bw2, has_pav_diff ? 500 : 850);
          if (run_fb(ba, mu2, bwb, true, 72, mc2, !has_pav_diff, true) && ok0)
            partition_crossover(bpi, tpi, ba);
        }
        if (cost_matters && !has_pav_diff && has_best && best_cost >= (i64)((long double)B * 0.96L) && elapsed_sec() < bm_cap)
          run_fb(ba, invB * 3.5, min(650, bw2), true, 76, 1.0, true, false);
      }
    }
  }
  if (inits.empty()) {
    CS s; s.pi[0] = s.pi[N + 1] = N; for (int i = 0; i < N; ++i) s.pi[i + 1] = topo[i];
    eval_orig(s.pi.data(), s.g, s.e, s.c, s.ok); inits.push_back(std::move(s));
  }
  sort_inits(inits);

  if (!has_best) {
    propagate(true, min(TL * 0.52, elapsed_sec() + 0.15)); compute_cost_lb();
    if (has_dag) compute_sidney(min(TL * 0.56, elapsed_sec() + 0.12));
    double p0 = min(TL * 0.62, elapsed_sec() + 0.22);
    if (elapsed_sec() < p0 && build_edf(tpi, true, edf_sidney_f, nullptr, 128, p0)) add_cand(inits, tpi, 80);
    if (elapsed_sec() < p0 && build_edf(tpi, true, edf_smith_f, nullptr, 128, p0)) add_cand(inits, tpi, 81);
    if (elapsed_sec() < p0 && build_edf(tpi, false, edf_sidney_b, nullptr, 128, p0)) add_cand(inits, tpi, 82);
    sort_inits(inits);
    for (int r = 0; !has_best && elapsed_sec() < TL * 0.90; ++r) {
      int idx = min(r, (int)inits.size() - 1); State st; st.init(inits[idx].pi.data());
      if (!inits[idx].ok) soft_feas_sa(st, min(TL * 0.94, elapsed_sec() + 0.6), rng);
      else {
        repair_budget(st, min(TL * 0.90, elapsed_sec() + 0.45), rng);
        if (st.cost <= B && try_best_chk(st.pi)) break;
        if (r >= 2 && !has_best) soft_feas_sa(st, min(TL * 0.94, elapsed_sec() + 0.6), rng);
      }
      if (r >= 6 && !has_best && elapsed_sec() < TL * 0.88 && build_edf(tpi, true, edf_sidney_jit, &rng, 32, min(TL * 0.90, elapsed_sec() + 0.08))) { add_cand(inits, tpi, 85 + r); sort_inits(inits); }
    }
  }
  if (has_best && cost_matters) {
    double bs = 0.0, f0 = fast_obj(best_G, best_E, 0);
    for (const auto& cs : inits) if (!cs.feas && cs.ok && cs.c > best_cost) {
      double dcb = (double)(cs.c - best_cost) * invB, df = fast_obj(cs.g, cs.e, 0) - f0;
      if (dcb > 1e-4 && df > 0.0) bs = max(bs, df / dcb);
    }
    mu_lam = clamp(bs - 1.0, 0.0, 40.0);
    if (best_cost >= (i64)((long double)B * 0.995L)) mu_lam = max(mu_lam, 3.0);
  }
}

// Exact O(N) Partition Crossover (2-state Lagrangian DP over common prefix-set cuts!)
NOINL bool partition_crossover(const int* pA, const int* pB, double alpha) {
  static int cts[MAXN + 2], hd[MAXN][2], tl[MAXN][2], tpi[MAXN + 2];
  static i64 bg[MAXN][2], be[MAXN][2], bc[MAXN][2]; static int8_t par[MAXN][2], ch[MAXN];
  int m = 0, nd = 0; cts[0] = 0; u64 xa = 0, xb = 0, sa = 0, sb = 0;
  for (int k = 1; k <= N; ++k) {
    xa ^= zob[pA[k]]; xb ^= zob[pB[k]]; sa += zob2[pA[k]]; sb += zob2[pB[k]];
    if (xa == xb && sa == sb) cts[++m] = k;
  }
  if (m < 2) return false;
  i64 ctx0 = L0;
  for (int i = 0; i < m; ++i) {
    int lo = cts[i] + 1, hi = cts[i + 1];
    for (int k = lo; k <= hi; ++k) if (pA[k] != pB[k]) { ++nd; break; }
    for (int c = 0; c < 2; ++c) {
      const int* q = c ? pB : pA; i64 ctx = ctx0, cst = 0, gn = 0, rk = 0;
      for (int k = lo; k <= hi; ++k) { int u = q[k]; cst += P[u] * ctx + Pout[u] * O[u]; ctx += O[u]; if (k < hi) { gn += S_mat[u][q[k + 1]]; rk += R_mat[u][q[k + 1]]; } }
      bg[i][c] = gn; be[i][c] = rk; bc[i][c] = cst; hd[i][c] = q[lo]; tl[i][c] = q[hi];
    }
    for (int k = lo; k <= hi; ++k) ctx0 += O[pA[k]];
  }
  if (nd < 2) return false;
  tpi[0] = tpi[N + 1] = N; bool any = false; long double bp = has_best ? best_pts : -1.0L;
  auto rdp = [&](double mu, i64& oc, bool& okf) -> bool {
    double dp[2];
    for (int c = 0; c < 2; ++c) dp[c] = alpha * (double)bg[0][c] - 2.0e-6 * (double)be[0][c] - mu * (double)bc[0][c];
    for (int i = 1; i < m; ++i) {
      double ndp[2];
      for (int c = 0; c < 2; ++c) {
        double v0 = dp[0] + e_val(tl[i - 1][0], hd[i][c], alpha), v1 = dp[1] + e_val(tl[i - 1][1], hd[i][c], alpha);
        par[i][c] = v1 > v0; ndp[c] = max(v0, v1) + alpha * (double)bg[i][c] - 2.0e-6 * (double)be[i][c] - mu * (double)bc[i][c];
      }
      dp[0] = ndp[0]; dp[1] = ndp[1];
    }
    int cc = dp[1] > dp[0], mk = 0;
    for (int i = m - 1; i >= 0; --i) { ch[i] = (int8_t)cc; mk |= 1 << cc; if (i) cc = par[i][cc]; }
    if (mk != 3) { oc = 0; okf = false; return false; }
    for (int i = 0; i < m; ++i) memcpy(tpi + cts[i] + 1, (ch[i] ? pB : pA) + cts[i] + 1, sizeof(int) * (cts[i + 1] - cts[i]));
    i64 og, oe; bool ok; eval_orig(tpi, og, oe, oc, ok); okf = ok && oc <= B;
    if (okf) { try_best(tpi, og, oe, oc); long double pts = compute_pts(og, oe, oc); if (pts > bp) { bp = pts; any = true; } }
    return ok;
  };
  i64 oc = 0; bool okf = false;
  if (rdp(invB, oc, okf) && !okf && oc > B) {
    double lo = invB, hi = invB * 2.5;
    for (int s = 0; s < 10 && !okf; ++s) { rdp(hi, oc, okf); if (!okf) { lo = hi; hi *= 3.0; } }
    if (okf) for (int s = 0; s < 6; ++s) { double mid = sqrt(lo * hi); rdp(mid, oc, okf); (okf ? hi : lo) = mid; }
  }
  return any;
}

NOINL void phase_ils(vector<CS>& inits, double alpha_ap, bool em, Rng& rng) {
  if (em) rebuild_candidates(has_best ? g_alpha(best_G) : alpha_ap);
  int bt = (!inits.empty() && inits[0].feas) ? inits[0].tag : 0;
  vector<array<int, MAXN + 2>> stv;
  if (has_best) stv.push_back(best_pi);
  for (const auto& cs : inits) {
    if (!cs.feas && has_best) continue;
    bool ok = true;
    for (const auto& s : stv) { int d = 0; for (int k = 1; k <= N; ++k) d += (s[k] != cs.pi[k]); if (d < max(4, N / 10)) { ok = false; break; } }
    if (ok) { stv.push_back(cs.pi); if (stv.size() >= 4) break; }
  }
  if (stv.empty()) stv.push_back(inits[0].pi);
  vector<pair<long double, array<int, MAXN + 2>>> el;
  auto reg = [&](const State& st) {
    if (st.cost > B) return;
    double al = g_alpha(st.G); for (const auto& e : el) partition_crossover(st.pi, e.second.data(), al);
    long double pts = compute_pts(st.G, st.E, st.cost);
    int md = max(6, N / 15), cl = -1, bd = N + 1, wr = -1;
    for (int i = 0; i < (int)el.size(); ++i) {
      int d = 0; for (int k = 1; k <= N; ++k) d += (el[i].second[k] != st.pi[k]);
      if (d < bd) { bd = d; cl = i; }
      if (wr < 0 || el[i].first < el[wr].first) wr = i;
    }
    auto mk = [&]() { array<int, MAXN + 2> a; a[0] = a[N + 1] = N; memcpy(&a[1], &st.pi[1], sizeof(int) * N); return make_pair(pts, a); };
    if (bd < md) { if (cl >= 0 && pts > el[cl].first + 1e-12L) el[cl] = mk(); }
    else if ((int)el.size() < 6) el.push_back(mk());
    else if (wr >= 0 && pts > el[wr].first + 1e-12L) el[wr] = mk();
  };
  double pe = min(TL * 0.54, elapsed_sec() + 0.24);
  for (size_t i = 0; i < stv.size() && elapsed_sec() < pe; ++i) {
    double sl = min(pe, elapsed_sec() + (i ? 0.045 : 0.12)); State st; st.init(stv[i].data());
    if (st.cost <= B) { run_vnd(st, false, elapsed_sec() + (sl - elapsed_sec()) * 0.55, false); run_lns(st, false, sl, rng, false); reg(st); }
  }
  if (has_best && em) rebuild_candidates(g_alpha(best_G));
  bool apw = ((bt >= 20 && bt < 60) || (bt >= 120 && bt < 180)) && no_constraints && (!cost_matters || (has_best && best_cost >= (i64)((long double)B * 0.85L)));
  bool rzb = (dag_pair_lb >= (i64)((long double)B * 0.997L)) || (pinned_cnt > N / 2);
  if (has_best && ((!apw && !dense_pins && !rzb) || sym_ratio > 0.65) && elapsed_sec() < TL * 0.72) {
    double bu = min(0.42, (TL - elapsed_sec()) * 0.28);
    if (bu > 0.04) {
      State st; st.init(best_pi.data()); run_sa(st, elapsed_sec() + bu, rng, 0.55, 0.30);
      if (st.cost <= B && elapsed_sec() < TL - 0.05) { run_vnd(st, false, min(TL - 0.04, elapsed_sec() + 0.08), false); reg(st); }
      if (em) rebuild_candidates(g_alpha(best_G));
    }
  }
  double sf = (apw || rzb) ? 0.06 : (dense_pins ? 0.16 : 0.22), sr = (apw || rzb) ? 0.12 : (dense_pins ? 0.28 : 0.45), le = TL - 0.01;
  State cur; cur.init(has_best ? best_pi.data() : inits[0].pi.data());
  i64 lg = best_G; long double lp = best_pts; int sg = 0, rd = 0;
  double tt[] = {0.30, 0.70, 1.35}; int tp[] = {0, 3, 7};
  while (elapsed_sec() < le) {
    ++rd; double lf = le - elapsed_sec(); if (lf < 0.012) break;
    double sl = min(0.24, lf), se = elapsed_sec() + sl;
    if (sg >= 2 && rd % 3 == 2 && el.size() >= 2) {
      vector<int> gd; for (int i = 0; i < (int)el.size(); ++i) if (!has_best || el[i].first >= best_pts * 0.985L) gd.push_back(i);
      if (gd.size() >= 2) cur.init(el[gd[rng.ri((int)gd.size())]].second.data());
      else if (has_best) cur.init(best_pi.data());
    } else if (has_best) cur.init(best_pi.data());
    int ti = (rd - 1) % 3, ps = tp[ti] + (sg >= 3 ? min(10, sg) : 0);
    if (ps > 0 && rd > 1) perturb(cur, rng, min(ps, max(4, min(20, N / 8))));
    double es = (sg >= 3 && rd % 3 == 0) ? max(sr, 0.42) : sr;
    long double psa = best_pts;
    if (es > 0.04) run_sa(cur, elapsed_sec() + sl * es, rng, tt[ti], 0.25);
    bool si = has_best && best_pts > psa + 1e-12L; long double pvl = best_pts;
    if (cur.cost <= B && elapsed_sec() < se) { run_vnd(cur, false, elapsed_sec() + (se - elapsed_sec()) * 0.50, sg >= 2 || rd == 1); run_lns(cur, false, se, rng, true); reg(cur); }
    else if (has_best && elapsed_sec() < se) { cur.init(best_pi.data()); run_lns(cur, false, se, rng, true); reg(cur); }
    bool vi = has_best && best_pts > pvl + 1e-12L;
    if (si || (es >= 0.12 && vi && ps > 0)) sr = min(0.65, sr * 1.25 + 0.06);
    else if (es > 0.04) sr = max(sf, sr * 0.78);
    if (vi && !si && !ps) sr = max(sf, sr * 0.88);
    if (has_best && best_pts > lp + 1e-12L) {
      lp = best_pts; sg = 0;
      if (em && llabs(best_G - lg) > max(2000LL, (Q_s + lg) / 50)) { lg = best_G; rebuild_candidates(g_alpha(best_G)); }
    } else {
      ++sg;
      if (has_best && elapsed_sec() < le) {
        cur.init(best_pi.data()); run_vnd(cur, false, min(le, elapsed_sec() + 0.05), sg % 2 == 0); run_lns(cur, false, min(le, elapsed_sec() + 0.06), rng, true);
        if (best_pts > lp + 1e-12L) { lp = best_pts; sg = 0; }
      }
      if (sg >= 8) sg = 0;
    }
  }
  static int tpi[MAXN + 2];
  if (no_constraints && has_best) { memcpy(tpi, best_pi.data(), sizeof(int) * (N + 2)); best_cyclic_rot(tpi); try_best_chk(tpi); }
  if (has_best) { i64 g, e, c; bool ok; if (!eval_orig(best_pi.data(), g, e, c, ok)) { has_best = false; for (const auto& cs : inits) if (try_best_chk(cs.pi.data())) break; } }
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
  for (int i = 0; i < N; ++i) { zob[i] = rng.u64n(); zob2[i] = rng.u64n(); }

  iota(smith_ord, smith_ord + N, 0); sort(smith_ord, smith_ord + N, smith_less);
  { i64 ctx = L0; smith_cost = 0; for (int i = 0; i < N; ++i) { int u = smith_ord[i]; smith_rk[u] = i; smith_cost += P[u] * ctx + Pout[u] * O[u]; ctx += O[u]; } }
  cost_matters = (double)totO * (double)totP * 0.1 * invB > 0.03;

  propagate(false, min(TL * 0.08, 0.25));
  compute_cost_lb();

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
      double a = e_val(i, j, init_alpha), b = e_val(j, i, init_alpha);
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
  memset(meet_cost, 0, sizeof(meet_cost));

  if (N <= 18 || max_active <= 14) {
    solve_parametric_dp(frontier_dp, min(TL * 0.50, 1.5));
    if (has_best && proved_exact) { print_sol(best_pi.data()); return 0; }
  }

  if (has_dag) compute_sidney(min(TL * 0.20, elapsed_sec() + 0.35));
  else for (int i = 0; i < N; ++i) sidney_rk[i] = smith_rk[i];
  if (edge_matters) compute_meet_cost();

  vector<CS> inits; int tpi[MAXN + 2]; double edf_cap = min(TL * 0.22, elapsed_sec() + 0.30);
  struct EdfC { bool f; EdfFn fn; int mc; bool dag; };
  EdfC ecs[] = {{true, edf_r_smith, 0, false}, {false, edf_l_smith, 0, false}, {true, edf_smith_f, 64, false}, {false, edf_smith_b, 64, false}, {true, edf_sidney_f, 64, true}, {false, edf_sidney_b, 64, true}};
  memcpy(sid_ord, has_dag ? topo.data() : smith_ord, sizeof(int) * N);
  bool got_sid = false;
  for (int i = 0; i < 6; ++i) if ((!ecs[i].dag || has_dag) && (i < 2 || elapsed_sec() < edf_cap) && build_edf(tpi, ecs[i].f, ecs[i].fn, nullptr, ecs[i].mc, edf_cap)) {
    add_cand(inits, tpi, i + 1);
    if (i == 4 || (!got_sid && i == 0)) { memcpy(sid_ord, tpi + 1, sizeof(int) * N); if (i == 4) got_sid = true; }
  }
  if (has_dag && cost_matters) build_pav_from_sid();
  i64 max_g_est = 0;
  for (int i = 0; i < N; ++i) { i32 mx = 0; for (int j = 0; j < N; ++j) if (!forbid_adj[i][j]) mx = max(mx, S_mat[i][j]); max_g_est += mx; }
  double alpha_ap = g_alpha(max_g_est);
  if (edge_matters) {
    rebuild_candidates(alpha_ap);
    double cws[] = {0.0, 0.25, 1.0, 4.0, 16.0};
    for (int wi = 0; wi < (cost_matters ? 5 : 2) && elapsed_sec() < TL * 0.22; ++wi) {
      EdfGrd ctx{alpha_ap, cws[wi]};
      if (build_edf(tpi, true, edf_greedy, &ctx, 32, TL * 0.25)) add_cand(inits, tpi, 10 + wi);
    }
  }

  if (!edge_matters && has_best && best_cost <= dag_pair_lb) { print_sol(best_pi.data()); return 0; }
  double ap_cap = min(TL * 0.30, elapsed_sec() + 0.50);
  vector<pair<int, int>> ap_seed_pure, ap_seed_win;
  if (edge_matters && elapsed_sec() < ap_cap) phase_ap(inits, alpha_ap, ap_cap, ap_seed_pure, ap_seed_win);
  phase_mf_beam_p0(inits, alpha_ap, edge_matters, ap_seed_pure, ap_seed_win, rng);
  if (has_best && proved_exact) { print_sol(best_pi.data()); return 0; }
  phase_ils(inits, alpha_ap, edge_matters, rng);
  print_sol(has_best ? best_pi.data() : inits[0].pi.data());
  return 0;
}
