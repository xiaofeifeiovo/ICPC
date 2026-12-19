// Ceiling test for Idea 3: Multi-parent Edge-Union Optimization + EAX AB-cycle patching
// Takes IN.in and K >= 2 parent solution files OUT1..OUTK, reports:
//   - best parent score, mean parent score, edge overlap across parents
//   - EAX: apply single/paired AB-cycles between pairs (A, B) with simple subtour patching
//   - Edge-Union Restricted AP + patching + fast polish
//   - Edge-Union Biased SA (0.5s, 2.0s) vs unguided SA (2.0s) starting from best parent!
// Usage: ./ceil_eax_cpp IN.in OUT1.out OUT2.out [OUT3.out ...]
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <numeric>
#include <vector>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;

constexpr int MAXN = 500;
int N, M;
i64 L0, B, Q_s = 0, U_s = 0;
i64 O[MAXN + 1], P[MAXN + 1], Po[MAXN + 1];
int S_mat[MAXN + 1][MAXN + 1], R_mat[MAXN + 1][MAXN + 1];
int L[MAXN], R[MAXN];
int E_cnt[MAXN + 1][MAXN + 1];
vector<int> E_out[MAXN + 1], E_in[MAXN + 1];
vector<int> tout[MAXN], tin[MAXN];
vector<pair<int, int>> edges;
double invB;

struct Rng {
  u64 s;
  explicit Rng(u64 x = 123456789ULL) : s(x) {}
  u64 next() { u64 x = s; x ^= x << 13; x ^= x >> 7; x ^= x << 17; return s = x; }
  int ri(int n) { return (int)(next() % n); }
  int rr(int a, int b) { return a + ri(b - a + 1); }
  double r01() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};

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
  i64 pO[MAXN + 2], pP[MAXN + 2];
  i64 G = 0, E = 0, cost = 0;
  void init(const int* a) { pi[0] = pi[N + 1] = N; memcpy(pi + 1, a + 1, sizeof(int) * N); rebuild(); }
  void rebuild() {
    pO[0] = pP[0] = 0; bool ok; eval_full(pi, G, E, cost, ok);
    for (int k = 1; k <= N; ++k) { int a = pi[k]; pos[a] = k; pO[k] = pO[k - 1] + O[a]; pP[k] = pP[k - 1] + P[a]; }
  }
  bool can_shift_r(int a, int b, int c) const {
    int lx = b - a + 1, ly = c - b;
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    if (lx <= ly) { for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) if (pos[w] > b && pos[w] <= c) return false; }
    else { for (int k = b + 1; k <= c; ++k) for (int w : tin[pi[k]]) if (pos[w] >= a && pos[w] <= b) return false; }
    return true;
  }
  void ev_shift_r(int a, int b, int c, i64& dg, i64& de, i64& dc) const {
    dc = (pO[c] - pO[b]) * (pP[b] - pP[a - 1]) - (pO[b] - pO[a - 1]) * (pP[c] - pP[b]);
    dg = (S_mat[pi[a - 1]][pi[b + 1]] - S_mat[pi[a - 1]][pi[a]]) + (S_mat[pi[c]][pi[a]] - S_mat[pi[b]][pi[b + 1]]) + (S_mat[pi[b]][pi[c + 1]] - S_mat[pi[c]][pi[c + 1]]);
    de = (R_mat[pi[a - 1]][pi[b + 1]] - R_mat[pi[a - 1]][pi[a]]) + (R_mat[pi[c]][pi[a]] - R_mat[pi[b]][pi[b + 1]]) + (R_mat[pi[b]][pi[c + 1]] - R_mat[pi[c]][pi[c + 1]]);
  }
  void app_shift_r(int a, int b, int c, i64 dg, i64 de, i64 dc) {
    rotate(pi + a, pi + b + 1, pi + c + 1);
    for (int k = a; k <= c; ++k) { int u = pi[k]; pos[u] = k; pO[k] = pO[k - 1] + O[u]; pP[k] = pP[k - 1] + P[u]; }
    G += dg; E += de; cost += dc;
  }
};

// Run SA biased toward edges in E_pool (bonus per move = lambda * delta(# edges in E_pool))
double run_pool_sa(const int* start, double secs, double pool_bonus, u64 seed, i64& out_c, double& out_pool_frac) {
  St st; st.init(start);
  double bpts = pts_of(st.G, st.E, st.cost); out_c = st.cost;
  int bpi[MAXN + 2]; memcpy(bpi, st.pi, sizeof(bpi));
  Rng rng(seed);
  auto t0 = chrono::steady_clock::now();
  double T0 = 0.0012, T1 = 0.00004, lr = log(T1 / T0), T = T0;
  double pen = 1.0;
  auto obj = [&](i64 g, i64 e, i64 c) {
    double lf = (Q_s + g > 0) ? log((double)(Q_s + g)) : -30.0;
    return lf - invB * c - 2e-6 * e - (c > B ? pen * (c - B) * invB : 0.0);
  };
  double cf = obj(st.G, st.E, st.cost);
  for (u64 i = 0; ; ++i) {
    if ((i & 4095) == 0) {
      double el = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
      if (el >= secs) break;
      double pr = el / secs;
      T = T0 * exp(lr * pr);
      if (pr > 0.8 && st.cost > B) pen = min(1e4, pen * 1.5);
    }
    int mv = rng.ri(10);
    int x, y, z;
    if (mv < 4 && pool_bonus >= 0.0) {
      // candidate 3-cut strictly using E_out pool!
      int a = rng.rr(1, N - 1), u = st.pi[a];
      if (E_out[u].empty()) continue;
      int v1 = E_out[u][rng.ri((int)E_out[u].size())];
      int b = st.pos[v1] - 1;
      if (b <= 0 || b == a || E_out[st.pi[b]].empty()) continue;
      int v2 = E_out[st.pi[b]][rng.ri((int)E_out[st.pi[b]].size())];
      int c = st.pos[v2] - 1;
      if (a < b) {
        if (c > b) { x = a + 1; y = b; z = c; }
        else if (c > 0 && c < a) { x = c + 1; y = a; z = b; }
        else continue;
      } else if (b < c && c < a) { x = b + 1; y = c; z = a; }
      else continue;
    } else if (mv < 7) {
      int a = rng.rr(1, N), c;
      if (pool_bonus >= 0.0 && !E_out[st.pi[a]].empty() && rng.ri(2)) {
        c = st.pos[E_out[st.pi[a]][rng.ri((int)E_out[st.pi[a]].size())]];
        if (c > a) --c;
      } else c = rng.rr(1, N);
      if (c == a) continue;
      x = c > a ? a : c; y = c > a ? a : a - 1; z = c > a ? c : a;
    } else {
      int l = rng.rr(2, min(N - 1, 20)), a = rng.rr(1, N - l + 1), b = a + l - 1, c = rng.rr(1, N);
      if (c >= a && c <= b) continue;
      x = c > b ? a : c; y = c > b ? b : a - 1; z = c > b ? c : b;
    }
    if (x < 1 || z > N || x > y || y >= z) continue;
    i64 dg, de, dc; st.ev_shift_r(x, y, z, dg, de, dc);
    double dp = 0.0;
    if (pool_bonus > 0.0) {
      const int* pi = st.pi;
      int d_in = (E_cnt[pi[x - 1]][pi[y + 1]] > 0) + (E_cnt[pi[z]][pi[x]] > 0) + (E_cnt[pi[y]][pi[z + 1]] > 0)
               - (E_cnt[pi[x - 1]][pi[x]] > 0) - (E_cnt[pi[y]][pi[y + 1]] > 0) - (E_cnt[pi[z]][pi[z + 1]] > 0);
      dp = pool_bonus * d_in;
    }
    double d = obj(st.G + dg, st.E + de, st.cost + dc) - cf + dp;
    if ((d >= 0.0 || log(max(1e-18, rng.r01())) * T < d) && st.can_shift_r(x, y, z)) {
      st.app_shift_r(x, y, z, dg, de, dc);
      cf = obj(st.G, st.E, st.cost);
      if (st.cost <= B) {
        double p = pts_of(st.G, st.E, st.cost);
        if (p > bpts) { bpts = p; out_c = st.cost; memcpy(bpi, st.pi, sizeof(bpi)); }
      }
    }
  }
  int in_p = 0; for (int k = 1; k < N; ++k) in_p += (E_cnt[bpi[k]][bpi[k + 1]] > 0);
  out_pool_frac = (double)in_p / (N - 1);
  return bpts;
}

int main(int argc, char** argv) {
  ifstream f(argv[1]);
  f >> N >> L0 >> B; invB = 1.0 / B;
  for (int i = 0; i < N; ++i) { double q; f >> q >> O[i] >> P[i] >> Po[i]; Q_s += llround(q * 1000); }
  U_s = Q_s + 100000LL * (N - 1);
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) { double x; f >> x; S_mat[i][j] = (int)llround(x * 1000); }
  for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) { double x; f >> x; R_mat[i][j] = (int)llround(x * 1000); }
  f >> M; edges.resize(M);
  for (int i = 0; i < M; ++i) { int u, v; f >> u >> v; --u; --v; edges[i] = {u, v}; tout[u].push_back(v); tin[v].push_back(u); }
  for (int i = 0; i < N; ++i) f >> L[i] >> R[i];
  int K = argc - 2;
  vector<array<int, MAXN + 2>> parents(K);
  double best_p = -1.0; int bi = 0;
  for (int p = 0; p < K; ++p) {
    ifstream g(argv[2 + p]);
    parents[p][0] = parents[p][N + 1] = N;
    for (int k = 1; k <= N; ++k) { int x; g >> x; parents[p][k] = x - 1; }
    i64 gg, ee, cc; bool ok; eval_full(parents[p].data(), gg, ee, cc, ok);
    double pt = pts_of(gg, ee, cc);
    if (pt > best_p) { best_p = pt; bi = p; }
    for (int k = 1; k < N; ++k) {
      int u = parents[p][k], v = parents[p][k + 1];
      if (!E_cnt[u][v]) { E_out[u].push_back(v); E_in[v].push_back(u); }
      ++E_cnt[u][v];
    }
  }
  int uniq_e = 0; for (int u = 0; u < N; ++u) uniq_e += (int)E_out[u].size();
  // Compare strict edge-pool SA (pool_bonus = 0.004, strong stay in E_pool) vs moderate bias (0.0005) vs unguided (-1)
  i64 c1, c2, c3; double f1, f2, f3;
  double p_strict = run_pool_sa(parents[bi].data(), 1.5, 0.004, 101, c1, f1);
  double p_bias = run_pool_sa(parents[bi].data(), 1.5, 0.0005, 102, c2, f2);
  double p_free = run_pool_sa(parents[bi].data(), 1.5, -1.0, 103, c3, f3);
  printf("%s K=%d uniqE=%d(%.2f/v) bestPar=%.4f | strict=%+.4f(inP=%.2f) bias=%+.4f(inP=%.2f) free=%+.4f(inP=%.2f)\n",
         argv[1], K, uniq_e, (double)uniq_e / N, best_p,
         p_strict - best_p, f1, p_bias - best_p, f2, p_free - best_p, f3);
  return 0;
}
