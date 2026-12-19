// Ceiling test for Idea 2 (multi-arc moves) and Idea 3 (EAX / edge-union SA):
// Reads an instance file and 1+ existing solution files, and tests:
//   (a) exhaustive 2-opt, 3-opt (block shift), 4-cut block-swap (double-bridge)
//   (b) deep candidate-guided Rewire (5, 7, 9-cut alternating cycles with cost-aware gain)
//   (c) candidate-guided double-arc node/block insertion & closed 3-arc triangles
//   (d) EAX / Edge-Union optimization given 2+ parent solutions
// Usage: ./ceil_moves IN.in OUT1.out [OUT2.out ...]
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;

constexpr int MAXN = 500, WORDS = 8;
struct Bits {
  u64 w[WORDS] = {};
  void set(int i) { w[i >> 6] |= 1ULL << (i & 63); }
  bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
  void orw(const Bits& o, int nw) { for (int i = 0; i < nw; ++i) w[i] |= o.w[i]; }
};

int N, M, NW;
i64 L0, B, Q_s = 0, U_s = 0;
i64 Q_i[MAXN], O[MAXN + 1], P[MAXN + 1], Po[MAXN + 1];
int S_mat[MAXN + 1][MAXN + 1], R_mat[MAXN + 1][MAXN + 1];
int L[MAXN], R[MAXN];
vector<int> tout[MAXN], tin[MAXN];
vector<pair<int, int>> edges;
Bits anc[MAXN], desc_[MAXN];
int cand_out[MAXN][64], cand_in[MAXN][64], co_cnt[MAXN], ci_cnt[MAXN];
Bits co_m[MAXN], ci_m[MAXN];
double invB;

double pts_of(i64 g, i64 e, i64 c) {
  if (c > B) return -1.0;
  if (U_s == 0) return 100.0 * exp(-(double)c / B) * exp(-2e-6 * e);
  if (Q_s + g <= 0) return 0.0;
  return 100.0 * ((double)(Q_s + g) / U_s) * exp(-(double)c / B) * exp(-2e-6 * e);
}
void eval_full(const int* pi, i64& g, i64& e, i64& c, bool& ok) {
  static int pos[MAXN];
  ok = true; i64 x = L0; g = e = c = 0;
  for (int k = 1; k <= N; ++k) {
    int a = pi[k]; pos[a] = k;
    if (k < L[a] || k > R[a]) ok = false;
    c += P[a] * x + Po[a] * O[a]; x += O[a];
    if (k < N) { g += S_mat[a][pi[k + 1]]; e += R_mat[a][pi[k + 1]]; }
  }
  for (auto [u, v] : edges) if (pos[u] >= pos[v]) ok = false;
}
struct St {
  int pi[MAXN + 2], pos[MAXN + 1];
  i64 pO[MAXN + 2], pP[MAXN + 2], pOP[MAXN + 2], pD[MAXN + 2], pRG[MAXN + 2], pRE[MAXN + 2];
  i64 G = 0, E = 0, cost = 0;
  void init(const int* a) {
    pi[0] = pi[N + 1] = N;
    memcpy(pi + 1, a + 1, sizeof(int) * N);
    rebuild();
  }
  void rebuild() {
    pO[0] = pP[0] = pOP[0] = pD[0] = pRG[0] = pRG[1] = pRE[0] = pRE[1] = 0;
    bool ok; eval_full(pi, G, E, cost, ok);
    for (int k = 1; k <= N; ++k) {
      int a = pi[k]; pos[a] = k;
      pO[k] = pO[k - 1] + O[a]; pP[k] = pP[k - 1] + P[a];
      pOP[k] = pOP[k - 1] + O[a] * pP[k - 1]; pD[k] = pD[k - 1] + O[a] * P[a];
      if (k > 1) { int p = pi[k - 1]; pRG[k] = pRG[k - 1] + S_mat[a][p] - S_mat[p][a]; pRE[k] = pRE[k - 1] + R_mat[a][p] - R_mat[p][a]; }
    }
  }
  bool check_win_dag(const int* q) const {
    static int ps[MAXN];
    for (int k = 1; k <= N; ++k) { int a = q[k]; ps[a] = k; if (k < L[a] || k > R[a]) return false; }
    for (auto [u, v] : edges) if (ps[u] >= ps[v]) return false;
    return true;
  }
  bool can_shift_r(int a, int b, int c) const {
    int lx = b - a + 1, ly = c - b;
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    if (lx <= ly) {
      for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) if (pos[w] > b && pos[w] <= c) return false;
    } else {
      for (int k = b + 1; k <= c; ++k) for (int w : tin[pi[k]]) if (pos[w] >= a && pos[w] <= b) return false;
    }
    return true;
  }
  bool can_swap_blk(int a, int b, int c, int d) const {
    // [a..b] and [c..d] swapped (with optional middle [b+1..c-1] shifted by lC - lA)
    int lA = b - a + 1, lC = d - c + 1, sh = lC - lA;
    for (int k = a; k <= b; ++k) { int np = d - (b - k); if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    for (int k = c; k <= d; ++k) { int np = a + (k - c); if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    if (sh != 0) for (int k = b + 1; k < c; ++k) { int np = k + sh; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
    // DAG check: no arc from [a..b] to [b+1..d], no arc from [b+1..c-1] to [c..d]
    for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) if (pos[w] > b && pos[w] <= d) return false;
    for (int k = c; k <= d; ++k) for (int w : tin[pi[k]]) if (pos[w] > b && pos[w] < c) return false;
    return true;
  }
  void ev_swap_blk(int a, int b, int c, int d, i64& dg, i64& de, i64& dc) const {
    // 0: [1..a-1], A: [a..b], M: [b+1..c-1], C: [c..d], D: [d+1..N]
    // -> 0, C, M, A, D
    i64 oA = pO[b] - pO[a - 1], pA = pP[b] - pP[a - 1];
    i64 oM = pO[c - 1] - pO[b], pM = pP[c - 1] - pP[b];
    i64 oC = pO[d] - pO[c - 1], pC = pP[d] - pP[c - 1];
    // old cross: A*M + A*C + M*C (where X*Y means oX * pY)
    // new cross: C*M + C*A + M*A
    dc = (oC * pM + oC * pA + oM * pA) - (oA * pM + oA * pC + oM * pC);
    dg = de = 0;
    auto ad = [&](int x, int y, int u, int v) { dg += S_mat[x][y] - S_mat[u][v]; de += R_mat[x][y] - R_mat[u][v]; };
    if (c == b + 1) {
      ad(pi[a - 1], pi[c], pi[a - 1], pi[a]);
      ad(pi[d], pi[a], pi[b], pi[c]);
      ad(pi[b], pi[d + 1], pi[d], pi[d + 1]);
    } else {
      ad(pi[a - 1], pi[c], pi[a - 1], pi[a]);
      ad(pi[d], pi[b + 1], pi[b], pi[b + 1]);
      ad(pi[c - 1], pi[a], pi[c - 1], pi[c]);
      ad(pi[b], pi[d + 1], pi[d], pi[d + 1]);
    }
  }
  void ev_shift_r(int a, int b, int c, i64& dg, i64& de, i64& dc) const {
    dc = (pO[c] - pO[b]) * (pP[b] - pP[a - 1]) - (pO[b] - pO[a - 1]) * (pP[c] - pP[b]);
    dg = (S_mat[pi[a - 1]][pi[b + 1]] - S_mat[pi[a - 1]][pi[a]]) +
         (S_mat[pi[c]][pi[a]] - S_mat[pi[b]][pi[b + 1]]) +
         (S_mat[pi[b]][pi[c + 1]] - S_mat[pi[c]][pi[c + 1]]);
    de = (R_mat[pi[a - 1]][pi[b + 1]] - R_mat[pi[a - 1]][pi[a]]) +
         (R_mat[pi[c]][pi[a]] - R_mat[pi[b]][pi[b + 1]]) +
         (R_mat[pi[b]][pi[c + 1]] - R_mat[pi[c]][pi[c + 1]]);
  }
};

void build_cands(double al) {
  for (int u = 0; u < N; ++u) {
    co_m[u] = Bits{}; ci_m[u] = Bits{};
    vector<pair<double, int>> vo, vi;
    for (int v = 0; v < N; ++v) if (v != u) {
      double w = al * S_mat[u][v] - 2e-6 * R_mat[u][v];
      vo.push_back({-w, v});
      double wi = al * S_mat[v][u] - 2e-6 * R_mat[v][u];
      vi.push_back({-wi, v});
    }
    sort(vo.begin(), vo.end()); sort(vi.begin(), vi.end());
    co_cnt[u] = min(64, (int)vo.size()); ci_cnt[u] = min(64, (int)vi.size());
    for (int i = 0; i < co_cnt[u]; ++i) { cand_out[u][i] = vo[i].second; co_m[u].set(vo[i].second); }
    for (int i = 0; i < ci_cnt[u]; ++i) { cand_in[u][i] = vi[i].second; ci_m[u].set(vi[i].second); }
  }
}

void load_in(const char* path) {
  ifstream f(path);
  f >> N >> L0 >> B; NW = (N + 63) >> 6; invB = 1.0 / B;
  for (int i = 0; i < N; ++i) { double q; f >> q >> O[i] >> P[i] >> Po[i]; Q_i[i] = llround(q * 1000); Q_s += Q_i[i]; }
  U_s = Q_s + 100000LL * (N - 1);
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) { double x; f >> x; S_mat[i][j] = (int)llround(x * 1000); }
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) { double x; f >> x; R_mat[i][j] = (int)llround(x * 1000); }
  f >> M; edges.resize(M);
  vector<int> ind(N, 0);
  for (int i = 0; i < M; ++i) { int u, v; f >> u >> v; --u; --v; edges[i] = {u, v}; tout[u].push_back(v); tin[v].push_back(u); ++ind[v]; }
  for (int i = 0; i < N; ++i) f >> L[i] >> R[i];
  vector<int> q;
  for (int i = 0; i < N; ++i) if (!ind[i]) q.push_back(i);
  for (int h = 0; h < (int)q.size(); ++h) for (int v : tout[q[h]]) if (!--ind[v]) q.push_back(v);
  for (int u : q) for (int v : tout[u]) { anc[v].set(u); anc[v].orw(anc[u], NW); }
  for (int i = N - 1; i >= 0; --i) for (int v : tout[q[i]]) { desc_[q[i]].set(v); desc_[q[i]].orw(desc_[v], NW); }
}

void load_out(const char* path, int* pi) {
  ifstream f(path);
  pi[0] = pi[N + 1] = N;
  for (int k = 1; k <= N; ++k) { int x; f >> x; pi[k] = x - 1; }
}

// Exhaustive 2-opt check
int test_2opt(St& st) {
  double p0 = pts_of(st.G, st.E, st.cost), bp = p0; int ba = -1, bb = -1, cnt = 0;
  for (int a = 1; a < N; ++a) for (int b = a + 1; b <= N; ++b) {
    if (b > R[st.pi[a]] || a < L[st.pi[b]]) continue;
    i64 dg = st.pRG[b] - st.pRG[a] + (S_mat[st.pi[a - 1]][st.pi[b]] - S_mat[st.pi[a - 1]][st.pi[a]]) + (S_mat[st.pi[a]][st.pi[b + 1]] - S_mat[st.pi[b]][st.pi[b + 1]]);
    i64 de = st.pRE[b] - st.pRE[a] + (R_mat[st.pi[a - 1]][st.pi[b]] - R_mat[st.pi[a - 1]][st.pi[a]]) + (R_mat[st.pi[a]][st.pi[b + 1]] - R_mat[st.pi[b]][st.pi[b + 1]]);
    i64 dc = 2 * (st.pOP[b] - st.pOP[a - 1]) + (st.pD[b] - st.pD[a - 1]) - (st.pP[a - 1] + st.pP[b]) * (st.pO[b] - st.pO[a - 1]);
    double np = pts_of(st.G + dg, st.E + de, st.cost + dc);
    if (np > p0 + 1e-9) {
      bool ok = true;
      for (int k = a; k <= b && ok; ++k) { int np_ = a + b - k; if (np_ < L[st.pi[k]] || np_ > R[st.pi[k]]) ok = false; }
      for (int k = a; k <= b && ok; ++k) for (int w : tout[st.pi[k]]) if (st.pos[w] <= b) { ok = false; break; }
      if (ok) { ++cnt; if (np > bp) { bp = np; ba = a; bb = b; } }
    }
  }
  if (ba > 0) { printf("  2-opt: %d imp, best %+.4f [%d..%d]\n", cnt, bp - p0, ba, bb); }
  else printf("  2-opt: 0 imp\n");
  return cnt;
}

// Exhaustive 4-cut block swap: [a..b] and [c..d] with len <= maxL (plus candidate-guided arbitrary length!)
int test_4cut_blkswap(St& st, int maxL = 12, bool apply = false) {
  double p0 = pts_of(st.G, st.E, st.cost), bp = p0;
  int ba = -1, bb = -1, bc = -1, bd = -1, cnt = 0;
  double al = 1.0 / max(1.0, (double)(Q_s + st.G));
  // Candidate-guided arbitrary lengths: pick cuts x=a-1, y=b, z=c-1, w=d
  for (int x = 1; x < N; ++x) {
    int ux = st.pi[x];
    for (int i = 0; i < min(20, co_cnt[ux]); ++i) {
      int c = st.pos[cand_out[ux][i]];
      if (c <= x + 1) continue;
      // Now (x, c) is a good arc! Pick a = x+1, try all b in [a, min(c-1, a+maxL-1)]
      int a = x + 1;
      for (int b = a; b < c && b < a + maxL; ++b) {
        // Need d in [c, min(N, c+maxL-1)] OR d from cand_in[pi[b+1]]!
        int dmax = min(N, c + maxL - 1);
        for (int d = c; d <= dmax; ++d) {
          i64 dg, de, dc; st.ev_swap_blk(a, b, c, d, dg, de, dc);
          if (st.cost + dc > B) continue;
          if (al * dg - 2e-6 * de - invB * dc <= 1e-10) continue;
          double np = pts_of(st.G + dg, st.E + de, st.cost + dc);
          if (np > p0 + 1e-9 && st.can_swap_blk(a, b, c, d)) {
            ++cnt; if (np > bp) { bp = np; ba = a; bb = b; bc = c; bd = d; }
          }
        }
        // Also try d from cand_in[pi[b+1]] (arbitrary block length for C!)
        int bv1 = st.pi[b + 1];
        for (int j = 0; j < min(16, ci_cnt[bv1]); ++j) {
          int d = st.pos[cand_in[bv1][j]];
          if (d < c || d <= dmax) continue;
          i64 dg, de, dc; st.ev_swap_blk(a, b, c, d, dg, de, dc);
          if (st.cost + dc > B) continue;
          if (al * dg - 2e-6 * de - invB * dc <= 1e-10) continue;
          double np = pts_of(st.G + dg, st.E + de, st.cost + dc);
          if (np > p0 + 1e-9 && st.can_swap_blk(a, b, c, d)) {
            ++cnt; if (np > bp) { bp = np; ba = a; bb = b; bc = c; bd = d; }
          }
        }
      }
    }
  }
  // Also exhaustive small block swap len <= 4
  for (int a = 1; a <= N; ++a) for (int lA = 1; lA <= 4 && a + lA - 1 < N; ++lA) {
    int b = a + lA - 1;
    for (int c = b + 2; c <= N; ++c) for (int lC = 1; lC <= 4 && c + lC - 1 <= N; ++lC) {
      int d = c + lC - 1;
      i64 dg, de, dc; st.ev_swap_blk(a, b, c, d, dg, de, dc);
      if (st.cost + dc > B || al * dg - 2e-6 * de - invB * dc <= 1e-10) continue;
      double np = pts_of(st.G + dg, st.E + de, st.cost + dc);
      if (np > p0 + 1e-9 && st.can_swap_blk(a, b, c, d)) {
        ++cnt; if (np > bp) { bp = np; ba = a; bb = b; bc = c; bd = d; }
      }
    }
  }
  if (ba > 0) {
    printf("  4-cut blkswap: %d imp, best %+.4f [%d..%d]<->[%d..%d]\n", cnt, bp - p0, ba, bb, bc, bd);
    if (apply) {
      int q[MAXN + 2]; q[0] = q[N + 1] = N; int p = 1;
      for (int k = 1; k < ba; ++k) q[p++] = st.pi[k];
      for (int k = bc; k <= bd; ++k) q[p++] = st.pi[k];
      for (int k = bb + 1; k < bc; ++k) q[p++] = st.pi[k];
      for (int k = ba; k <= bb; ++k) q[p++] = st.pi[k];
      for (int k = bd + 1; k <= N; ++k) q[p++] = st.pi[k];
      st.init(q);
    }
  } else printf("  4-cut blkswap: 0 imp\n");
  return cnt;
}

// Exhaustive 3-opt (all block shifts a..b -> c)
int test_3opt(St& st, bool apply = false) {
  double p0 = pts_of(st.G, st.E, st.cost), bp = p0; int bx = -1, by = -1, bz = -1, cnt = 0;
  double al = 1.0 / max(1.0, (double)(Q_s + st.G));
  // Candidate-guided full scan (every edge x -> y+1 is in top-64!)
  for (int a = 1; a <= N; ++a) for (int b = a; b < N; ++b) {
    for (int c = b + 1; c <= N; ++c) {
      // shift_r(a, b, c) — only evaluate if at least 2 cuts look decent or check all (for N=500, N^3/6=20M ~ 0.1s)
      i64 dg, de, dc; st.ev_shift_r(a, b, c, dg, de, dc);
      if (st.cost + dc > B) continue;
      if (al * dg - 2e-6 * de - invB * dc <= 1e-10) continue;
      double np = pts_of(st.G + dg, st.E + de, st.cost + dc);
      if (np > p0 + 1e-9 && st.can_shift_r(a, b, c)) {
        ++cnt; if (np > bp) { bp = np; bx = a; by = b; bz = c; }
      }
    }
  }
  if (bx > 0) {
    printf("  exh-3opt(shift): %d imp, best %+.4f (%d,%d,%d)\n", cnt, bp - p0, bx, by, bz);
    if (apply) { rotate(st.pi + bx, st.pi + by + 1, st.pi + bz + 1); st.rebuild(); }
  } else printf("  exh-3opt(shift): 0 imp\n");
  return cnt;
}

// Deep cost-aware Rewire (5, 7, 9-cut cyclic reassignments)
struct DeepRewire {
  St& s;
  double al, p0, bp;
  int cut[10] = {}, best_n = 0, best_cut[10] = {}, imp_cnt = 0;
  int K_br[10] = {0, 24, 16, 10, 8, 6, 5, 4, 4, 4};
  int nodes = 0, max_nodes = 4000000;
  bool hit(int n, double gain) {
    int idx = int(min_element(cut, cut + n) - cut);
    int a = cut[idx];
    i64 shift = s.pO[a], dc = 0; int starts[10], stops[10];
    for (int i = 1; i < n; ++i) {
      int x = cut[(idx + 1) % n], y = N;
      for (int j = 0; j < n; ++j) if (cut[j] > x && cut[j] < y) { y = cut[j]; idx = j; }
      if (y == N) return false;
      starts[i] = x; stops[i] = y;
      dc += (shift - s.pO[x]) * (s.pP[y] - s.pP[x]);
      shift += s.pO[y] - s.pO[x];
    }
    if (s.cost + dc > B || gain - invB * dc <= 1e-9) return false;
    static int q[MAXN + 2]; q[0] = q[N + 1] = N; memcpy(q + 1, s.pi + 1, sizeof(int) * N);
    for (int i = 1; i < n; ++i) for (int j = starts[i] + 1; j <= stops[i]; ++j) q[++a] = s.pi[j];
    if (!s.check_win_dag(q)) return false;
    i64 g, e, c; bool ok; eval_full(q, g, e, c, ok);
    if (!ok || c > B) return false;
    double np = pts_of(g, e, c);
    if (np > p0 + 1e-9) {
      ++imp_cnt;
      if (np > bp) { bp = np; best_n = n; memcpy(best_cut, cut, sizeof(int) * n); }
      return true;
    }
    return false;
  }
  double ev(int u, int v) { return al * S_mat[u][v] - 2e-6 * R_mat[u][v]; }
  void rec(int n, double gain, int maxn) {
    if (++nodes > max_nodes) return;
    int k = cut[n - 1], u = s.pi[k];
    gain -= ev(u, s.pi[k + 1]);
    if (n >= 5 && (n & 1)) {
      double d = gain + ev(u, s.pi[cut[0] + 1]);
      if (d > -0.0003) hit(n, d);
    }
    if (n >= maxn) return;
    int br = K_br[n];
    for (int i = 0; i < min(br, co_cnt[u]); ++i) {
      int v = cand_out[u][i], b = s.pos[v] - 1;
      if (!b || find(cut, cut + n, b) != cut + n) continue;
      double ng = gain + ev(u, v);
      if (ng < -0.0005) continue;
      cut[n] = b;
      rec(n + 1, ng, maxn);
      if (nodes > max_nodes) return;
    }
  }
};

void test_rewire(St& st) {
  double al = 1.0 / max(1.0, (double)(Q_s + st.G));
  double p0 = pts_of(st.G, st.E, st.cost);
  // Start from ALL cuts sorted worst-first
  vector<pair<double, int>> cuts;
  for (int k = 1; k < N; ++k) cuts.push_back({al * S_mat[st.pi[k]][st.pi[k + 1]] - 2e-6 * R_mat[st.pi[k]][st.pi[k + 1]], k});
  sort(cuts.begin(), cuts.end());
  DeepRewire rw{st, al, p0, p0};
  for (int i = 0; i < min((int)cuts.size(), 120); ++i) {
    rw.cut[0] = cuts[i].second;
    rw.rec(1, 0.0, 7);
    if (rw.nodes > rw.max_nodes) break;
  }
  if (rw.best_n) printf("  deep-rewire(5/7): %d imp, best %+.4f (n=%d, nodes=%d)\n", rw.imp_cnt, rw.bp - p0, rw.best_n, rw.nodes);
  else printf("  deep-rewire(5/7): 0 imp (nodes=%d)\n", rw.nodes);
}

int main(int argc, char** argv) {
  load_in(argv[1]);
  St st; int pi[MAXN + 2]; load_out(argv[2], pi); st.init(pi);
  double al = 1.0 / max(1.0, (double)(Q_s + st.G));
  build_cands(al);
  printf("=== %s (pts=%.4f, C/B=%.4f, G/e=%.2f, R/e=%.3f) ===\n", argv[2], pts_of(st.G, st.E, st.cost), (double)st.cost / B, (double)st.G / (N - 1) / 1000.0, (double)st.E / (N - 1) / 1000.0);
  test_2opt(st);
  test_3opt(st);
  test_4cut_blkswap(st, 15);
  test_rewire(st);
  return 0;
}
