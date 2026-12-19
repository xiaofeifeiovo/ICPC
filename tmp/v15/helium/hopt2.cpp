// Independent optimizer v2 for Codeforces 2291A (tmp/v15/helium/hopt2.cpp)
// Distinct architectures from v14:
//   1. Exact Scattered-Subset Slot DP (O(k^2 * 2^k) over ANY k <= 12 arbitrary positions/nodes,
//      exact wrt cost, gain, risk, DAG, and windows via alpha-tangent linearization!)
//   2. Replica Exchange / Parallel Tempering (6 replicas spanning cold->hot temperatures +
//      optional soft-DAG tunneling replica + perturbed (w_cost, w_risk) replicas)
//   3. Fast table-log Metropolis + Taylor log(Q+G) SA with O(1) eval & auto-calibrated T
//   4. Feasible DAG-closure Drag moves + Ruin-and-Recreate LNS + Or-opt/Swap/2-opt polish
//   5. Pareto frontier mode (--mode frontier) & ablation modes (dp_only, pt_only, lns_only, hybrid)
//
// Compile: g++ -O2 -std=c++17 tmp/v15/helium/hopt2.cpp -o tmp/v15/helium/hopt2

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

using i64 = int64_t;
using u64 = uint64_t;
using ld = long double;

static constexpr int MAXN = 505;
static constexpr int MAXW = 8;

struct Rng {
    u64 s;
    explicit Rng(u64 seed = 0x9E3779B97F4A7C15ULL) : s(seed ? seed : 0xD1B54A32D192ED03ULL) {}
    inline u64 next() {
        u64 z = (s += 0x9E3779B97F4A7C15ULL);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31);
    }
    inline int ri(int n) { return (int)(next() % (u64)n); }
    inline int rr(int a, int b) { return a >= b ? a : a + ri(b - a + 1); }
    inline double rd() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
    inline int pick_cand(int cnt) {
        if (cnt <= 1) return 0;
        u64 x = next();
        int r = (int)(x & 1023);
        int lim = r < 520 ? std::min(cnt, 6) : (r < 850 ? std::min(cnt, 18) : cnt);
        return (int)((x >> 10) % (u64)lim);
    }
};

struct Bits {
    u64 w[MAXW] = {};
    inline void set(int i) { w[i >> 6] |= (1ULL << (i & 63)); }
    inline bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
    inline void merge(const Bits& o, int nw) { for (int k = 0; k < nw; ++k) w[k] |= o.w[k]; }
    inline int popcnt(int nw) const { int s = 0; for (int k = 0; k < nw; ++k) s += __builtin_popcountll(w[k]); return s; }
};

static double lgt[1025];
static inline bool metro(double d, double T, Rng& rng) {
    if (d >= 0.0) return true;
    if (d < -12.0 * T) return false;
    u64 x = rng.next();
    int q = (int)(x >> 54);
    double f = (x & 0xFFFFFFFFULL) * 2.3283064365386963e-10;
    double lg = q ? (lgt[q] + f * (lgt[q + 1] - lgt[q])) : std::log((f + 1e-12) / 1024.0);
    return lg * T < d;
}

static int N, M, NW;
static i64 L0, B, Q_s, U_s;
static double invB;
static i64 Q_i[MAXN], O[MAXN], P[MAXN], Po[MAXN];
static i64 S_mat[MAXN][MAXN], R_mat[MAXN][MAXN];
static int origL[MAXN], origR[MAXN], L[MAXN], R[MAXN];
static std::vector<std::pair<int, int>> orig_edges;
static std::vector<int> adj_out[MAXN], adj_in[MAXN];
static Bits tc_out[MAXN], tc_in[MAXN];
static std::vector<int> topo;
static int smith_ord[MAXN], smith_rk[MAXN];
static i64 smith_cost, rev_smith_cost;
static double sym_s = 0.0, corr_sr = 0.0;
static int max_chain = 1, avg_win = 1;
static std::vector<int> cand_out[MAXN], cand_in[MAXN];
static std::vector<std::pair<int, int>> top_edges;

static std::chrono::steady_clock::time_point T_START;
static inline double elapsed() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - T_START).count();
}

static bool has_best = false;
static int best_pi[MAXN + 2];
static i64 best_G = 0, best_E = 0, best_C = 0;
static ld best_pts = -1.0L;
static double best_time = 0.0;
static std::string best_src = "init";
static bool do_log = false;

static i64 parse_milli(const std::string& s) {
    bool neg = false; size_t i = 0;
    if (!s.empty() && s[0] == '-') { neg = true; i = 1; }
    i64 ip = 0, fp = 0, fd = 0; bool dot = false;
    for (; i < s.size(); ++i) {
        if (s[i] == '.') { dot = true; continue; }
        int d = s[i] - '0';
        if (d < 0 || d > 9) continue;
        if (!dot) ip = ip * 10 + d;
        else if (fd < 3) { fp = fp * 10 + d; ++fd; }
    }
    while (fd < 3) { fp *= 10; ++fd; }
    i64 v = ip * 1000 + fp;
    return neg ? -v : v;
}

static inline ld compute_pts(i64 g, i64 e, i64 c) {
    if (U_s == 0) return 100.0L * std::expl(-(ld)c / (ld)B) * std::expl(-2.0e-6L * (ld)e);
    if (Q_s + g <= 0) return 0.0L;
    return 100.0L * ((ld)(Q_s + g) / (ld)U_s) * std::expl(-(ld)c / (ld)B) * std::expl(-2.0e-6L * (ld)e);
}

static inline double obj_exact(i64 g, i64 e, i64 c, double wc = 1.0, double wr = 1.0) {
    if (U_s == 0) return -wc * invB * (double)c - wr * 2.0e-6 * (double)e;
    i64 qg = Q_s + g;
    return (qg > 0 ? std::log((double)qg) : -30.0) - wc * invB * (double)c - wr * 2.0e-6 * (double)e;
}

static bool eval_orig(const int* pi, i64& og, i64& oe, i64& oc, bool& ok_all) {
    static int seen[MAXN], pp[MAXN], stamp = 0; ++stamp;
    ok_all = true;
    for (int k = 1; k <= N; ++k) {
        int a = pi[k];
        if (a < 0 || a >= N || seen[a] == stamp) { ok_all = false; return false; }
        seen[a] = stamp; pp[a] = k;
        if (k < origL[a] || k > origR[a]) ok_all = false;
    }
    for (auto [u, v] : orig_edges) if (pp[u] >= pp[v]) { ok_all = false; break; }
    i64 ctx = L0, c = 0, g = 0, e = 0;
    for (int k = 1; k <= N; ++k) {
        int a = pi[k]; c += P[a] * ctx + Po[a] * O[a]; ctx += O[a];
        if (k < N) { g += S_mat[a][pi[k + 1]]; e += R_mat[a][pi[k + 1]]; }
    }
    og = g; oe = e; oc = c;
    if (c > B) ok_all = false;
    return ok_all;
}

static bool record_best(const int* pi, const char* src) {
    i64 g, e, c; bool ok;
    eval_orig(pi, g, e, c, ok);
    if (!ok) return false;
    ld pts = compute_pts(g, e, c);
    if (!has_best || pts > best_pts + 1e-13L) {
        has_best = true; best_pts = pts; best_G = g; best_E = e; best_C = c;
        best_time = elapsed(); best_src = src;
        best_pi[0] = best_pi[N + 1] = N;
        std::memcpy(best_pi + 1, pi + 1, sizeof(int) * N);
        if (do_log) {
            double q = U_s == 0 ? 1.0 : (double)(Q_s + g) / (double)U_s;
            std::cerr << std::fixed << "[t=" << std::setw(6) << std::setprecision(2) << best_time << "] "
                      << std::setw(12) << src << " pts=" << std::setprecision(6) << (double)pts
                      << " cb=" << std::setprecision(4) << (double)c / B
                      << " q=" << q << " r=" << (double)e / (1000.0 * std::max(1, N - 1)) << "\n";
        }
        return true;
    }
    return false;
}

static void propagate_and_stats() {
    NW = (N + 63) >> 6;
    for (int i = 0; i < N; ++i) { L[i] = origL[i]; R[i] = origR[i]; }
    std::vector<int> indeg(N, 0), q;
    for (int u = 0; u < N; ++u) for (int v : adj_out[u]) indeg[v]++;
    for (int i = 0; i < N; ++i) if (indeg[i] == 0) q.push_back(i);
    topo.clear();
    while (!q.empty()) {
        int u = q.back(); q.pop_back(); topo.push_back(u);
        for (int v : adj_out[u]) if (--indeg[v] == 0) q.push_back(v);
    }
    std::vector<int> dpl(N, 1);
    for (int u : topo) for (int v : adj_out[u]) dpl[v] = std::max(dpl[v], dpl[u] + 1);
    max_chain = *std::max_element(dpl.begin(), dpl.end());
    for (int i = 0; i < N; ++i) { tc_out[i] = Bits{}; tc_in[i] = Bits{}; }
    for (int idx = N - 1; idx >= 0; --idx) {
        int u = topo[idx];
        for (int v : adj_out[u]) { tc_out[u].set(v); tc_out[u].merge(tc_out[v], NW); }
    }
    for (int u : topo) for (int p : adj_in[u]) { tc_in[u].set(p); tc_in[u].merge(tc_in[p], NW); }
    for (int it = 0; it < 6; ++it) {
        bool ch = false;
        for (int u : topo) {
            int nl = tc_in[u].popcnt(NW) + 1;
            if (nl > L[u]) { L[u] = nl; ch = true; }
            for (int v : adj_out[u]) if (L[u] + 1 > L[v]) { L[v] = L[u] + 1; ch = true; }
        }
        for (int idx = N - 1; idx >= 0; --idx) {
            int u = topo[idx];
            int nr = N - tc_out[u].popcnt(NW);
            if (nr < R[u]) { R[u] = nr; ch = true; }
            for (int v : adj_out[u]) if (R[v] - 1 < R[u]) { R[u] = R[v] - 1; ch = true; }
        }
        if (!ch) break;
    }
    i64 sw = 0; for (int i = 0; i < N; ++i) sw += R[i] - L[i] + 1;
    avg_win = (int)(sw / N);

    std::iota(smith_ord, smith_ord + N, 0);
    std::sort(smith_ord, smith_ord + N, [](int a, int b) {
        i64 l = O[a] * P[b], r = O[b] * P[a];
        if (l != r) return l < r;
        if (P[a] != P[b]) return P[a] > P[b];
        return a < b;
    });
    i64 ctx = L0, rctx = L0; smith_cost = rev_smith_cost = 0;
    for (int i = 0; i < N; ++i) {
        int u = smith_ord[i], v = smith_ord[N - 1 - i]; smith_rk[u] = i;
        smith_cost += P[u] * ctx + Po[u] * O[u]; ctx += O[u];
        rev_smith_cost += P[v] * rctx + Po[v] * O[v]; rctx += O[v];
    }
    double ms = 0, mr = 0; int cnt = 0;
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) if (i != j) { ms += S_mat[i][j]; mr += R_mat[i][j]; ++cnt; }
    if (cnt > 0) {
        ms /= cnt; mr /= cnt;
        double vs = 0, vr = 0, csr = 0, csym = 0;
        for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) if (i != j) {
            double ds = S_mat[i][j] - ms, dr = R_mat[i][j] - mr, ds2 = S_mat[j][i] - ms;
            vs += ds * ds; vr += dr * dr; csr += ds * dr; csym += ds * ds2;
        }
        corr_sr = (vs > 0 && vr > 0) ? csr / std::sqrt(vs * vr) : 0.0;
        sym_s = (vs > 0) ? csym / vs : 0.0;
    }
}

static void build_candidates(double wc = 1.0, double wr = 1.0, int K = 52) {
    double al = 1.0 / std::max(1.0, (double)(Q_s + (has_best ? best_G : 60000LL * (N - 1))));
    top_edges.clear();
    std::vector<std::tuple<double, int, int>> ge;
    ge.reserve(N * 6);
    for (int d = 0; d < 2; ++d) {
        for (int u = 0; u < N; ++u) {
            std::vector<std::pair<double, int>> ev;
            ev.reserve(N);
            for (int v = 0; v < N; ++v) {
                int a = d ? v : u, b = d ? u : v;
                if (a == b || tc_in[a].test(b)) continue;
                bool mid = false;
                for (int w = 0; w < NW; ++w) if (tc_out[a].w[w] & tc_in[b].w[w]) { mid = true; break; }
                if (mid) continue;
                int lo = std::max(L[a], L[b] - 1), hi = std::min(R[a], R[b] - 1);
                if (lo > hi || lo > N - 1 || hi < 1) continue;
                double inv_ab = std::max(0.0, (double)(O[a] * P[b] - O[b] * P[a])) * invB;
                double sc = al * S_mat[a][b] - wr * 2.0e-6 * R_mat[a][b] - wc * 0.4 * inv_ab;
                ev.emplace_back(-sc, v);
            }
            int take = std::min(K, (int)ev.size());
            auto& dst = d ? cand_in[u] : cand_out[u];
            if (take > 0) {
                std::partial_sort(ev.begin(), ev.begin() + take, ev.end());
                dst.resize(take);
                for (int i = 0; i < take; ++i) dst[i] = ev[i].second;
                if (!d) for (int i = 0; i < std::min(5, take); ++i) ge.emplace_back(ev[i].first, u, ev[i].second);
            } else dst.clear();
        }
    }
    int take = std::min(1500, (int)ge.size());
    if (take > 0) {
        std::partial_sort(ge.begin(), ge.begin() + take, ge.end());
        for (int i = 0; i < take; ++i) top_edges.emplace_back(std::get<1>(ge[i]), std::get<2>(ge[i]));
    }
}

struct State {
    int pi[MAXN + 2], pos[MAXN + 1];
    i64 pO[MAXN + 2], pP[MAXN + 2];
    i64 G = 0, E = 0, C = 0;
    int dag_v = 0, win_v = 0;

    void init(const int* a) {
        pi[0] = pi[N + 1] = N;
        std::memcpy(pi + 1, a + 1, sizeof(int) * N);
        rebuild();
    }
    void rebuild() {
        pi[0] = pi[N + 1] = N; pO[0] = pP[0] = 0; G = E = 0; win_v = 0;
        i64 ctx = L0, c = 0;
        for (int k = 1; k <= N; ++k) {
            int a = pi[k]; pos[a] = k;
            pO[k] = pO[k - 1] + O[a]; pP[k] = pP[k - 1] + P[a];
            c += P[a] * ctx + Po[a] * O[a]; ctx += O[a];
            if (k < N) { G += S_mat[a][pi[k + 1]]; E += R_mat[a][pi[k + 1]]; }
            if (k < L[a]) win_v += L[a] - k;
            else if (k > R[a]) win_v += k - R[a];
        }
        C = c; dag_v = 0;
        for (auto [u, v] : orig_edges) if (pos[u] >= pos[v]) ++dag_v;
    }

    inline void ev_bshift(int x, int y, int z, i64& dg, i64& de, i64& dc) const {
        i64 oA = pO[y] - pO[x - 1], pA = pP[y] - pP[x - 1];
        i64 oB = pO[z] - pO[y], pB = pP[z] - pP[y];
        dc = oB * pA - oA * pB;
        int px = pi[x - 1], ax = pi[x], ay = pi[y], bx = pi[y + 1], bz = pi[z], nz = pi[z + 1];
        dg = (S_mat[px][bx] + S_mat[bz][ax] + S_mat[ay][nz]) - (S_mat[px][ax] + S_mat[ay][bx] + S_mat[bz][nz]);
        de = (R_mat[px][bx] + R_mat[bz][ax] + R_mat[ay][nz]) - (R_mat[px][ax] + R_mat[ay][bx] + R_mat[bz][nz]);
    }
    inline bool can_bshift(int x, int y, int z) const {
        int lenB = z - y, lenA = y - x + 1;
        for (int k = x; k <= y; ++k) { int np = k + lenB; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
        for (int k = y + 1; k <= z; ++k) { int np = k - lenA; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
        for (int k = x; k <= y; ++k) for (int v : adj_out[pi[k]]) { int pv = pos[v]; if (pv > y && pv <= z) return false; }
        return true;
    }
    inline int dag_delta_bshift(int x, int y, int z) const {
        // Only edges between A=[x..y] and B=[y+1..z] flip!
        // A->B becomes violated (+1); B->A becomes satisfied (-1).
        int d = 0;
        int lenA = y - x + 1, lenB = z - y;
        if (lenA <= lenB) {
            for (int k = x; k <= y; ++k) {
                int u = pi[k];
                for (int v : adj_out[u]) { int pv = pos[v]; if (pv > y && pv <= z) ++d; }
                for (int p : adj_in[u]) { int pp = pos[p]; if (pp > y && pp <= z) --d; }
            }
        } else {
            for (int k = y + 1; k <= z; ++k) {
                int u = pi[k];
                for (int p : adj_in[u]) { int pp = pos[p]; if (pp >= x && pp <= y) ++d; }
                for (int v : adj_out[u]) { int pv = pos[v]; if (pv >= x && pv <= y) --d; }
            }
        }
        return d;
    }
    inline int win_delta_bshift(int x, int y, int z) const {
        int d = 0, lenB = z - y, lenA = y - x + 1;
        for (int k = x; k <= y; ++k) {
            int a = pi[k], np = k + lenB;
            if (k < L[a]) d -= L[a] - k; else if (k > R[a]) d -= k - R[a];
            if (np < L[a]) d += L[a] - np; else if (np > R[a]) d += np - R[a];
        }
        for (int k = y + 1; k <= z; ++k) {
            int a = pi[k], np = k - lenA;
            if (k < L[a]) d -= L[a] - k; else if (k > R[a]) d -= k - R[a];
            if (np < L[a]) d += L[a] - np; else if (np > R[a]) d += np - R[a];
        }
        return d;
    }
    inline void app_bshift(int x, int y, int z, i64 dg, i64 de, i64 dc, int ddv = 0, int dwv = 0) {
        static int tmp[MAXN + 2];
        int lenA = y - x + 1, lenB = z - y;
        std::memcpy(tmp, pi + y + 1, sizeof(int) * lenB);
        std::memmove(pi + x + lenB, pi + x, sizeof(int) * lenA);
        std::memcpy(pi + x, tmp, sizeof(int) * lenB);
        for (int k = x; k <= z; ++k) {
            int a = pi[k]; pos[a] = k;
            pO[k] = pO[k - 1] + O[a]; pP[k] = pP[k - 1] + P[a];
        }
        G += dg; E += de; C += dc; dag_v += ddv; win_v += dwv;
    }

    inline void ev_swap(int a, int b, i64& dg, i64& de, i64& dc) const {
        int u = pi[a], v = pi[b];
        i64 oM = pO[b - 1] - pO[a], pM = pP[b - 1] - pP[a];
        dc = (O[v] - O[u]) * pM + (P[u] - P[v]) * oM + O[v] * P[u] - O[u] * P[v];
        if (b == a + 1) {
            dg = (S_mat[pi[a - 1]][v] + S_mat[v][u] + S_mat[u][pi[b + 1]]) - (S_mat[pi[a - 1]][u] + S_mat[u][v] + S_mat[v][pi[b + 1]]);
            de = (R_mat[pi[a - 1]][v] + R_mat[v][u] + R_mat[u][pi[b + 1]]) - (R_mat[pi[a - 1]][u] + R_mat[u][v] + R_mat[v][pi[b + 1]]);
        } else {
            dg = (S_mat[pi[a - 1]][v] + S_mat[v][pi[a + 1]] + S_mat[pi[b - 1]][u] + S_mat[u][pi[b + 1]])
               - (S_mat[pi[a - 1]][u] + S_mat[u][pi[a + 1]] + S_mat[pi[b - 1]][v] + S_mat[v][pi[b + 1]]);
            de = (R_mat[pi[a - 1]][v] + R_mat[v][pi[a + 1]] + R_mat[pi[b - 1]][u] + R_mat[u][pi[b + 1]])
               - (R_mat[pi[a - 1]][u] + R_mat[u][pi[a + 1]] + R_mat[pi[b - 1]][v] + R_mat[v][pi[b + 1]]);
        }
    }
    inline bool can_swap(int a, int b) const {
        int u = pi[a], v = pi[b];
        if (b > R[u] || a < L[v]) return false;
        for (int w : adj_out[u]) if (pos[w] <= b) return false;
        for (int w : adj_in[v]) if (pos[w] >= a) return false;
        return true;
    }
    inline int dag_delta_swap(int a, int b) const {
        int u = pi[a], v = pi[b], d = 0;
        for (int w : adj_out[u]) { int pw = pos[w]; if (pw > a && pw <= b) ++d; }
        for (int w : adj_in[u]) { int pw = pos[w]; if (pw > a && pw < b) --d; }
        for (int w : adj_in[v]) { int pw = pos[w]; if (pw >= a && pw < b) ++d; }
        for (int w : adj_out[v]) { int pw = pos[w]; if (pw > a && pw < b) --d; }
        return d;
    }
    inline int win_delta_swap(int a, int b) const {
        int u = pi[a], v = pi[b], d = 0;
        if (a < L[u]) d -= L[u] - a; else if (a > R[u]) d -= a - R[u];
        if (b < L[u]) d += L[u] - b; else if (b > R[u]) d += b - R[u];
        if (b < L[v]) d -= L[v] - b; else if (b > R[v]) d -= b - R[v];
        if (a < L[v]) d += L[v] - a; else if (a > R[v]) d += a - R[v];
        return d;
    }
    inline void app_swap(int a, int b, i64 dg, i64 de, i64 dc, int ddv = 0, int dwv = 0) {
        std::swap(pi[a], pi[b]);
        pos[pi[a]] = a; pos[pi[b]] = b;
        for (int k = a; k <= b; ++k) {
            int u = pi[k]; pO[k] = pO[k - 1] + O[u]; pP[k] = pP[k - 1] + P[u];
        }
        G += dg; E += de; C += dc; dag_v += ddv; win_v += dwv;
    }

    inline void ev_rev(int a, int b, i64& dg, i64& de, i64& dc) const {
        dg = S_mat[pi[a - 1]][pi[b]] + S_mat[pi[a]][pi[b + 1]] - S_mat[pi[a - 1]][pi[a]] - S_mat[pi[b]][pi[b + 1]];
        de = R_mat[pi[a - 1]][pi[b]] + R_mat[pi[a]][pi[b + 1]] - R_mat[pi[a - 1]][pi[a]] - R_mat[pi[b]][pi[b + 1]];
        i64 so = 0, sp = 0; dc = 0;
        for (int k = a; k < b; ++k) {
            dg += S_mat[pi[k + 1]][pi[k]] - S_mat[pi[k]][pi[k + 1]];
            de += R_mat[pi[k + 1]][pi[k]] - R_mat[pi[k]][pi[k + 1]];
        }
        for (int k = a; k <= b; ++k) {
            int u = pi[k]; dc += O[u] * sp - P[u] * so; so += O[u]; sp += P[u];
        }
    }
    inline bool can_rev(int a, int b) const {
        for (int k = a; k <= b; ++k) {
            int np = a + b - k, u = pi[k];
            if (np < L[u] || np > R[u]) return false;
            for (int w : adj_out[u]) if (pos[w] <= b) return false;
        }
        return true;
    }
    inline void app_rev(int a, int b, i64 dg, i64 de, i64 dc) {
        std::reverse(pi + a, pi + b + 1);
        for (int k = a; k <= b; ++k) {
            int u = pi[k]; pos[u] = k; pO[k] = pO[k - 1] + O[u]; pP[k] = pP[k - 1] + P[u];
        }
        G += dg; E += de; C += dc;
    }

    // Feasible DAG-closure drag move (never violates any DAG edge!)
    bool build_drag(int u, int p, int* out, int& lo, int& hi) const {
        int pu = pos[u];
        if (p == pu || p < 1 || p > N) return false;
        static int mk[MAXN], st = 0; ++st;
        if (p < pu) {
            mk[u] = st; int cnt = 1;
            for (int k = p; k < pu; ++k) if (tc_in[u].test(pi[k])) { mk[pi[k]] = st; ++cnt; }
            if (cnt == pu - p + 1) return false;
            lo = p; hi = pu; int idx = p;
            for (int k = p; k <= pu; ++k) if (mk[pi[k]] == st) { int a = pi[k]; if (idx < L[a] || idx > R[a]) return false; out[idx++] = a; }
            for (int k = p; k <= pu; ++k) if (mk[pi[k]] != st) { int a = pi[k]; if (idx < L[a] || idx > R[a]) return false; out[idx++] = a; }
            return true;
        } else {
            mk[u] = st; int cnt = 1;
            for (int k = pu + 1; k <= p; ++k) if (tc_out[u].test(pi[k])) { mk[pi[k]] = st; ++cnt; }
            if (cnt == p - pu + 1) return false;
            lo = pu; hi = p; int idx = pu;
            for (int k = pu; k <= p; ++k) if (mk[pi[k]] != st) { int a = pi[k]; if (idx < L[a] || idx > R[a]) return false; out[idx++] = a; }
            for (int k = pu; k <= p; ++k) if (mk[pi[k]] == st) { int a = pi[k]; if (idx < L[a] || idx > R[a]) return false; out[idx++] = a; }
            return true;
        }
    }
    void ev_sub(const int* np, int lo, int hi, i64& dg, i64& de, i64& dc) const {
        i64 og = 0, oe = 0, ng = 0, ne = 0;
        i64 ctx = L0 + pO[lo - 1], nctx = ctx, oc = 0, nc = 0;
        for (int k = lo; k <= hi; ++k) {
            int a = pi[k], b = np[k];
            oc += P[a] * ctx; ctx += O[a]; nc += P[b] * nctx; nctx += O[b];
            if (k < hi) { og += S_mat[a][pi[k + 1]]; oe += R_mat[a][pi[k + 1]]; ng += S_mat[b][np[k + 1]]; ne += R_mat[b][np[k + 1]]; }
        }
        og += S_mat[pi[lo - 1]][pi[lo]] + S_mat[pi[hi]][pi[hi + 1]];
        oe += R_mat[pi[lo - 1]][pi[lo]] + R_mat[pi[hi]][pi[hi + 1]];
        ng += S_mat[pi[lo - 1]][np[lo]] + S_mat[np[hi]][pi[hi + 1]];
        ne += R_mat[pi[lo - 1]][np[lo]] + R_mat[np[hi]][pi[hi + 1]];
        dg = ng - og; de = ne - oe; dc = nc - oc;
    }
    void app_sub(const int* np, int lo, int hi, i64 dg, i64 de, i64 dc) {
        std::memcpy(pi + lo, np + lo, sizeof(int) * (hi - lo + 1));
        for (int k = lo; k <= hi; ++k) { int a = pi[k]; pos[a] = k; pO[k] = pO[k - 1] + O[a]; pP[k] = pP[k - 1] + P[a]; }
        G += dg; E += de; C += dc;
    }
};

// ============================================================
// WEAPON 1: EXACT SCATTERED-SUBSET SLOT DP (O(k^2 * 2^k))
// Given ANY sorted list of k <= 12 slots s[0] < s[1] < ... < s[k-1],
// finds the GLOBALLY OPTIMAL assignment of nodes {pi[s[0]],...,pi[s[k-1]]}
// into those slots, exact wrt DAG, windows, cost, gain, and risk!
// ============================================================
static bool exact_slot_dp(State& st, const int* slots, int k, double alpha, double mu_cost, double wr = 1.0,
                          bool require_feas = true, const char* tag = "slot_dp") {
    if (k < 2 || k > 12) return false;
    int nodes[12];
    bool in_set[MAXN];
    for (int i = 0; i < k; ++i) nodes[i] = st.pi[slots[i]];
    std::memset(in_set, 0, sizeof(bool) * N);
    for (int i = 0; i < k; ++i) in_set[nodes[i]] = true;

    // Precompute internal DAG predecessor bitmask for each node i in [0..k-1]
    int pred_mask[12] = {};
    for (int i = 0; i < k; ++i)
        for (int j = 0; j < k; ++j)
            if (i != j && tc_in[nodes[i]].test(nodes[j])) pred_mask[i] |= (1 << j);

    // Precompute fixed-node external bounds [lo_i, hi_i] and slot feasibility ok[i][r]
    bool slot_ok[12][12];
    for (int i = 0; i < k; ++i) {
        int u = nodes[i];
        int lo = L[u], hi = R[u];
        for (int v = 0; v < N; ++v) if (!in_set[v]) {
            if (tc_in[u].test(v)) lo = std::max(lo, st.pos[v] + 1);
            if (tc_out[u].test(v)) hi = std::min(hi, st.pos[v] - 1);
        }
        for (int r = 0; r < k; ++r) slot_ok[i][r] = (slots[r] >= lo && slots[r] <= hi);
    }

    // Precompute base cost/gain/risk WITHOUT subset nodes' variable contributions
    // For fixed nodes after slot s[r]: sum_P_after[r]
    // For fixed nodes before slot s[r]: sum_O_before[r]
    i64 sum_O_bf[12], sum_P_af[12];
    for (int r = 0; r < k; ++r) {
        i64 ob = 0, pa = 0;
        for (int p = 1; p < slots[r]; ++p) if (!in_set[st.pi[p]]) ob += O[st.pi[p]];
        for (int p = slots[r] + 1; p <= N; ++p) if (!in_set[st.pi[p]]) pa += P[st.pi[p]];
        sum_O_bf[r] = ob;
        sum_P_af[r] = pa;
    }
    // Precompute linear score of putting node i in slot r (independent of mask/last)
    // Exact cost of (i at r) with fixed nodes + Po[i]*O[i]
    i64 fix_cost[12][12], fix_g[12][12], fix_e[12][12];
    double fix_val[12][12];
    bool adj_prev[12], adj_next[12];
    for (int r = 0; r < k; ++r) {
        adj_prev[r] = (r > 0 && slots[r] == slots[r - 1] + 1);
        adj_next[r] = (r + 1 < k && slots[r + 1] == slots[r] + 1);
    }
    for (int i = 0; i < k; ++i) {
        int u = nodes[i];
        for (int r = 0; r < k; ++r) {
            int p = slots[r];
            fix_cost[i][r] = P[u] * (L0 + sum_O_bf[r]) + O[u] * sum_P_af[r] + Po[u] * O[u];
            i64 g = 0, e = 0;
            if (!adj_prev[r] && p > 1) { g += S_mat[st.pi[p - 1]][u]; e += R_mat[st.pi[p - 1]][u]; }
            if (!adj_next[r] && p < N) { g += S_mat[u][st.pi[p + 1]]; e += R_mat[u][st.pi[p + 1]]; }
            fix_g[i][r] = g; fix_e[i][r] = e;
            fix_val[i][r] = alpha * g - wr * 2.0e-6 * e - mu_cost * (double)fix_cost[i][r];
        }
    }
    // Base cost/G/E of fixed-only pairs/edges
    i64 base_C = 0, base_G = 0, base_E = 0;
    {
        i64 ctx = L0;
        for (int p = 1; p <= N; ++p) {
            int a = st.pi[p];
            if (!in_set[a]) { base_C += P[a] * ctx + Po[a] * O[a]; ctx += O[a]; }
            if (p < N && !in_set[a] && !in_set[st.pi[p + 1]]) { base_G += S_mat[a][st.pi[p + 1]]; base_E += R_mat[a][st.pi[p + 1]]; }
        }
    }
    // Precompute pair adjacent value i -> j
    double pair_val[12][12];
    for (int i = 0; i < k; ++i) for (int j = 0; j < k; ++j)
        pair_val[i][j] = alpha * S_mat[nodes[i]][nodes[j]] - wr * 2.0e-6 * R_mat[nodes[i]][nodes[j]];

    // Precompute sumO[mask]
    int ALL = (1 << k);
    static i64 sumO[1 << 12];
    sumO[0] = 0;
    for (int m = 1; m < ALL; ++m) {
        int b = __builtin_ctz(m);
        sumO[m] = sumO[m ^ (1 << b)] + O[nodes[b]];
    }

    // DP tables: when slots[r] is NOT adjacent to slots[r-1], `last` doesn't matter!
    // Keep standard (mask, last) table — for k <= 12, 4096 * 12 = 49152 entries (~390 KB)
    static double dp[1 << 12][12];
    static i64 dpc[1 << 12][12], dpg[1 << 12][12], dpe[1 << 12][12];
    static int8_t par[1 << 12][12];
    const double NEG = -1e30;
    for (int m = 0; m < ALL; ++m) for (int i = 0; i < k; ++i) dp[m][i] = NEG;

    // r = 0
    for (int i = 0; i < k; ++i) {
        if (pred_mask[i] != 0 || !slot_ok[i][0]) continue;
        int m = (1 << i);
        dp[m][i] = fix_val[i][0];
        dpc[m][i] = base_C + fix_cost[i][0];
        dpg[m][i] = base_G + fix_g[i][0];
        dpe[m][i] = base_E + fix_e[i][0];
        par[m][i] = -1;
    }

    for (int m = 1; m < ALL - 1; ++m) {
        int r = __builtin_popcount(m);
        bool ap = adj_prev[r];
        i64 oM = sumO[m];
        // Precompute best predecessor if !ap
        int best_l = -1; double best_lv = NEG;
        if (!ap) {
            for (int l = 0; l < k; ++l) if (((m >> l) & 1) && dp[m][l] > best_lv) { best_lv = dp[m][l]; best_l = l; }
            if (best_l < 0) continue;
        }
        for (int i = 0; i < k; ++i) {
            if (((m >> i) & 1) || !slot_ok[i][r] || (m & pred_mask[i]) != pred_mask[i]) continue;
            int nm = m | (1 << i);
            i64 add_c = fix_cost[i][r] + P[nodes[i]] * oM;
            double add_v = fix_val[i][r] - mu_cost * (double)(P[nodes[i]] * oM);
            if (!ap) {
                double nv = best_lv + add_v;
                if (nv > dp[nm][i]) {
                    dp[nm][i] = nv;
                    dpc[nm][i] = dpc[m][best_l] + add_c;
                    dpg[nm][i] = dpg[m][best_l] + fix_g[i][r];
                    dpe[nm][i] = dpe[m][best_l] + fix_e[i][r];
                    par[nm][i] = (int8_t)best_l;
                }
            } else {
                for (int l = 0; l < k; ++l) {
                    if (!((m >> l) & 1) || dp[m][l] <= NEG * 0.5) continue;
                    double nv = dp[m][l] + add_v + pair_val[l][i];
                    if (nv > dp[nm][i]) {
                        dp[nm][i] = nv;
                        dpc[nm][i] = dpc[m][l] + add_c;
                        dpg[nm][i] = dpg[m][l] + fix_g[i][r] + S_mat[nodes[l]][nodes[i]];
                        dpe[nm][i] = dpe[m][l] + fix_e[i][r] + R_mat[nodes[l]][nodes[i]];
                        par[nm][i] = (int8_t)l;
                    }
                }
            }
        }
    }

    int full = ALL - 1;
    int best_last = -1; double best_obj = obj_exact(st.G, st.E, st.C);
    bool cur_feas = (st.C <= B);
    for (int i = 0; i < k; ++i) {
        if (dp[full][i] <= NEG * 0.5) continue;
        if (require_feas && cur_feas && dpc[full][i] > B) continue;
        double sc = obj_exact(dpg[full][i], dpe[full][i], dpc[full][i]);
        if (sc > best_obj + 1e-11) {
            best_obj = sc; best_last = i;
        }
    }
    if (best_last < 0) return false;

    int perm[12]; int cm = full, cl = best_last;
    for (int r = k - 1; r >= 0; --r) {
        perm[r] = nodes[cl];
        int pl = par[cm][cl];
        cm ^= (1 << cl); cl = pl;
    }
    bool changed = false;
    for (int r = 0; r < k; ++r) if (st.pi[slots[r]] != perm[r]) { changed = true; break; }
    if (!changed) return false;
    for (int r = 0; r < k; ++r) st.pi[slots[r]] = perm[r];
    st.rebuild();
    if (st.C <= B && st.dag_v == 0 && st.win_v == 0) record_best(st.pi, tag);
    return true;
}

// ============================================================
// WEAPON 2: FAST SA / REPLICA EXCHANGE (with optional soft-DAG replica)
// ============================================================
struct Replica {
    State st;
    double T;
    double wc, wr;
    bool soft_dag;
    double dag_pen, win_pen, bud_pen;
    double cur_e;
    int b_inf = 0, smp = 0;
    double lg = 0.0, iq = 0.0;
    i64 og = 0;

    void sync_lg() {
        i64 q = Q_s + st.G;
        lg = q > 0 ? std::log((double)q) : -30.0;
        iq = q > 0 ? 1.0 / (double)q : 0.0;
    }
    inline double eval_f(i64 g, i64 e, i64 c, int dv, int wv) const {
        double lf;
        if (U_s == 0) lf = 0.0;
        else {
            double x = (double)(g - st.G) * iq;
            lf = (iq > 0.0 && std::fabs(x) < 0.04) ? (lg + x * (1.0 - x * (0.5 - x / 3.0))) : (Q_s + g > 0 ? std::log((double)(Q_s + g)) : -30.0);
        }
        double sc = lf - wc * invB * (double)c - wr * 2.0e-6 * (double)e;
        if (c > B) sc -= bud_pen * (double)(c - B) * invB;
        if (soft_dag) sc -= dv * dag_pen + wv * win_pen;
        return sc;
    }
    void refresh() { sync_lg(); cur_e = eval_f(st.G, st.E, st.C, st.dag_v, st.win_v); }
};

static double calibrate_T(State& st, Rng& rng) {
    double f0 = obj_exact(st.G, st.E, st.C);
    std::vector<double> ng; ng.reserve(200);
    for (int t = 0; t < 400 && (int)ng.size() < 160; ++t) {
        int a = rng.rr(1, N), u = st.pi[a], c;
        if (!cand_in[u].empty() && (t & 1)) { c = st.pos[cand_in[u][rng.pick_cand((int)cand_in[u].size())]]; if (c < a) ++c; }
        else if (!cand_out[u].empty()) { c = st.pos[cand_out[u][rng.pick_cand((int)cand_out[u].size())]]; if (c > a) --c; }
        else c = rng.rr(L[u], R[u]);
        if (c == a || c < 1 || c > N) continue;
        int x = c > a ? a : c, y = c > a ? a : a - 1, z = c > a ? c : a;
        i64 dg, de, dc; st.ev_bshift(x, y, z, dg, de, dc);
        double df = obj_exact(st.G + dg, st.E + de, st.C + dc) - f0;
        if (df < -1e-9 && df > -0.25) ng.push_back(-df);
    }
    if (ng.size() >= 16) {
        size_t q = ng.size() / 2;
        std::nth_element(ng.begin(), ng.begin() + q, ng.end());
        return std::clamp(ng[q] * 0.55, 8e-5, 0.04);
    }
    return 0.002;
}

static void replica_step(Replica& rp, Rng& rng, double pr, const char* tag) {
    State& st = rp.st;
    static int dbuf[MAXN + 2];
    int mv = rng.ri(1000);
    if (mv < 360) {
        // Single-node shift
        int a = rng.rr(1, N), u = st.pi[a], c;
        if (rng.ri(100) < 72 && (!cand_in[u].empty() || !cand_out[u].empty())) {
            if ((rng.ri(2) == 0 && !cand_in[u].empty()) || cand_out[u].empty()) {
                c = st.pos[cand_in[u][rng.pick_cand((int)cand_in[u].size())]]; if (c < a) ++c;
            } else {
                c = st.pos[cand_out[u][rng.pick_cand((int)cand_out[u].size())]]; if (c > a) --c;
            }
        } else {
            int lo = rp.soft_dag ? std::max(1, L[u] - 3) : L[u];
            int hi = rp.soft_dag ? std::min(N, R[u] + 3) : R[u];
            c = rng.rr(lo, hi);
        }
        if (c < 1 || c > N || c == a) return;
        int x = c > a ? a : c, y = c > a ? a : a - 1, z = c > a ? c : a;
        if (!rp.soft_dag && !st.can_bshift(x, y, z)) return;
        i64 dg, de, dc; st.ev_bshift(x, y, z, dg, de, dc);
        int ddv = rp.soft_dag ? st.dag_delta_bshift(x, y, z) : 0;
        int dwv = rp.soft_dag ? st.win_delta_bshift(x, y, z) : 0;
        double nf = rp.eval_f(st.G + dg, st.E + de, st.C + dc, st.dag_v + ddv, st.win_v + dwv);
        if (metro(nf - rp.cur_e, rp.T, rng)) {
            st.app_bshift(x, y, z, dg, de, dc, ddv, dwv);
            rp.refresh();
            if (st.dag_v == 0 && st.win_v == 0 && st.C <= B) record_best(st.pi, tag);
        }
    } else if (mv < 740) {
        // Arbitrary block shift (no forced 2..32 cap!)
        int r = rng.ri(100);
        int len = rng.rr(2, std::max(2, std::min(N - 1, r < 45 ? 6 : (r < 80 ? 22 : N / 3))));
        int a = rng.rr(1, N - len + 1), b = a + len - 1;
        int u = st.pi[a], v = st.pi[b], c;
        if (rng.ri(100) < 68 && (!cand_in[u].empty() || !cand_out[v].empty())) {
            if ((rng.ri(2) == 0 && !cand_in[u].empty()) || cand_out[v].empty()) {
                int p = st.pos[cand_in[u][rng.pick_cand((int)cand_in[u].size())]]; c = p > b ? p : p + 1;
            } else {
                int p = st.pos[cand_out[v][rng.pick_cand((int)cand_out[v].size())]]; c = p < a ? p : p - 1;
            }
        } else c = rng.rr(1, N);
        if (c < 1 || c > N || (c >= a && c <= b)) return;
        int x = c > b ? a : c, y = c > b ? b : a - 1, z = c > b ? c : b;
        if (!rp.soft_dag && !st.can_bshift(x, y, z)) return;
        i64 dg, de, dc; st.ev_bshift(x, y, z, dg, de, dc);
        int ddv = rp.soft_dag ? st.dag_delta_bshift(x, y, z) : 0;
        int dwv = rp.soft_dag ? st.win_delta_bshift(x, y, z) : 0;
        double nf = rp.eval_f(st.G + dg, st.E + de, st.C + dc, st.dag_v + ddv, st.win_v + dwv);
        if (metro(nf - rp.cur_e, rp.T, rng)) {
            st.app_bshift(x, y, z, dg, de, dc, ddv, dwv);
            rp.refresh();
            if (st.dag_v == 0 && st.win_v == 0 && st.C <= B) record_best(st.pi, tag);
        }
    } else if (mv < 860) {
        // Pair swap (direct, fast!)
        int a = rng.rr(1, N), u = st.pi[a], b;
        if (rng.ri(100) < 65 && (!cand_in[u].empty() || !cand_out[u].empty())) {
            if ((rng.ri(2) == 0 && !cand_in[u].empty()) || cand_out[u].empty())
                b = st.pos[cand_in[u][rng.pick_cand((int)cand_in[u].size())]] + 1;
            else b = st.pos[cand_out[u][rng.pick_cand((int)cand_out[u].size())]] - 1;
        } else b = rng.rr(1, N);
        if (b < 1 || b > N || b == a) return;
        if (a > b) std::swap(a, b);
        if (!rp.soft_dag && !st.can_swap(a, b)) return;
        i64 dg, de, dc; st.ev_swap(a, b, dg, de, dc);
        int ddv = rp.soft_dag ? st.dag_delta_swap(a, b) : 0;
        int dwv = rp.soft_dag ? st.win_delta_swap(a, b) : 0;
        double nf = rp.eval_f(st.G + dg, st.E + de, st.C + dc, st.dag_v + ddv, st.win_v + dwv);
        if (metro(nf - rp.cur_e, rp.T, rng)) {
            st.app_swap(a, b, dg, de, dc, ddv, dwv);
            rp.refresh();
            if (st.dag_v == 0 && st.win_v == 0 && st.C <= B) record_best(st.pi, tag);
        }
    } else if (mv < 940 && !rp.soft_dag) {
        // Feasible DAG-closure DRAG move (pull u+ancestors / push u+descendants!)
        int u = rng.ri(N), pu = st.pos[u], p;
        if (!cand_in[u].empty() && rng.ri(2) == 0) {
            int pv = st.pos[cand_in[u][rng.pick_cand((int)cand_in[u].size())]]; p = pv < pu ? pv + 1 : pv;
        } else if (!cand_out[u].empty()) {
            int pv = st.pos[cand_out[u][rng.pick_cand((int)cand_out[u].size())]]; p = pv > pu ? pv - 1 : pv;
        } else p = rng.rr(L[u], R[u]);
        int lo, hi;
        if (!st.build_drag(u, p, dbuf, lo, hi)) return;
        i64 dg, de, dc; st.ev_sub(dbuf, lo, hi, dg, de, dc);
        double nf = rp.eval_f(st.G + dg, st.E + de, st.C + dc, 0, 0);
        if (metro(nf - rp.cur_e, rp.T, rng)) {
            st.app_sub(dbuf, lo, hi, dg, de, dc);
            rp.refresh();
            if (st.C <= B) record_best(st.pi, tag);
        }
    } else if (sym_s > 0.30 && !rp.soft_dag) {
        // 2-opt reversal (fast for symmetric instances like F1s!)
        int a = rng.rr(1, N - 1), maxl = std::min(N - a, std::max(10, avg_win / 2));
        int b = a + rng.rr(1, maxl);
        if (!st.can_rev(a, b)) return;
        i64 dg, de, dc; st.ev_rev(a, b, dg, de, dc);
        double nf = rp.eval_f(st.G + dg, st.E + de, st.C + dc, 0, 0);
        if (metro(nf - rp.cur_e, rp.T, rng)) {
            st.app_rev(a, b, dg, de, dc);
            rp.refresh();
            if (st.C <= B) record_best(st.pi, tag);
        }
    } else {
        // 3-cut cyclic block shift (two candidate edges!)
        int x = rng.rr(1, N - 1);
        if (cand_out[st.pi[x]].empty()) return;
        int y = st.pos[cand_out[st.pi[x]][rng.pick_cand((int)cand_out[st.pi[x]].size())]] - 1;
        if (y <= 0 || y == x || cand_out[st.pi[y]].empty()) return;
        int z = st.pos[cand_out[st.pi[y]][rng.pick_cand((int)cand_out[st.pi[y]].size())]] - 1;
        if (z < 1 || z >= N) return;
        int a, b, c;
        if (x < y) {
            if (z > y) { a = x + 1; b = y; c = z; }
            else if (z < x) { a = z + 1; b = x; c = y; }
            else return;
        } else if (y < z && z < x) { a = y + 1; b = z; c = x; }
        else return;
        if (a > b || c <= b || c > N) return;
        if (!rp.soft_dag && !st.can_bshift(a, b, c)) return;
        i64 dg, de, dc; st.ev_bshift(a, b, c, dg, de, dc);
        int ddv = rp.soft_dag ? st.dag_delta_bshift(a, b, c) : 0;
        int dwv = rp.soft_dag ? st.win_delta_bshift(a, b, c) : 0;
        double nf = rp.eval_f(st.G + dg, st.E + de, st.C + dc, st.dag_v + ddv, st.win_v + dwv);
        if (metro(nf - rp.cur_e, rp.T, rng)) {
            st.app_bshift(a, b, c, dg, de, dc, ddv, dwv);
            rp.refresh();
            if (st.dag_v == 0 && st.win_v == 0 && st.C <= B) record_best(st.pi, tag);
        }
    }
    (void)pr;
}

static void run_parallel_tempering(const int* init_pi, double tcap, Rng& rng, double wc = 1.0, double wr = 1.0, bool use_soft_replica = true) {
    double t0 = elapsed(), dur = tcap - t0;
    if (dur <= 0.1) return;
    State probe; probe.init(init_pi);
    double bt = calibrate_T(probe, rng);
    // 6 replicas spanning cold -> hot (last replica optionally soft-DAG with moderate penalty!)
    static constexpr int NR = 6;
    double mult[NR] = {0.06, 0.16, 0.40, 0.90, 2.00, 4.20};
    Replica rep[NR];
    for (int i = 0; i < NR; ++i) {
        rep[i].st.init(init_pi);
        rep[i].T = std::clamp(bt * mult[i], 1e-6, 0.04);
        rep[i].wc = wc; rep[i].wr = wr;
        rep[i].soft_dag = (use_soft_replica && i == NR - 1);
        rep[i].dag_pen = 0.025; rep[i].win_pen = 0.025;
        rep[i].bud_pen = 1.5;
        rep[i].refresh();
    }
    u64 step = 0;
    while (elapsed() < tcap) {
        double pr = (elapsed() - t0) / dur;
        // Run chunk on each replica
        for (int i = 0; i < NR; ++i) {
            int chunk = (i == 0 ? 500 : 350);
            for (int c = 0; c < chunk; ++c) {
                replica_step(rep[i], rng, pr, rep[i].soft_dag ? "pt_soft" : "pt");
                if ((c & 63) == 0) { ++rep[i].smp; if (rep[i].st.C > B) ++rep[i].b_inf; }
            }
            if (rep[i].smp >= 16) {
                double fr = (double)rep[i].b_inf / rep[i].smp;
                rep[i].smp = rep[i].b_inf = 0;
                if (fr > 0.30) rep[i].bud_pen = std::min(1e5, rep[i].bud_pen * 1.25);
                else if (fr < 0.06 && rep[i].st.C > B * 0.96) rep[i].bud_pen = std::max(0.25, rep[i].bud_pen * 0.85);
                rep[i].refresh();
            }
            if (rep[i].soft_dag) {
                // Tighten soft-DAG penalty gently near end of wave
                double wave = 0.5 + 0.5 * std::sin(pr * 12.0 * 3.14159265);
                rep[i].dag_pen = 0.012 + 0.08 * wave;
                rep[i].win_pen = 0.012 + 0.06 * wave;
                rep[i].refresh();
            }
        }
        // Replica exchange swaps between adjacent FEASIBLE replicas (and soft replica when feasible!)
        for (int i = (step & 1); i + 1 < NR; i += 2) {
            if (rep[i + 1].soft_dag && (rep[i + 1].st.dag_v > 0 || rep[i + 1].st.win_v > 0)) continue;
            // Energy under common true-like potential (use average bud_pen)
            double e_i = obj_exact(rep[i].st.G, rep[i].st.E, rep[i].st.C, wc, wr) - (rep[i].st.C > B ? rep[i].bud_pen * (rep[i].st.C - B) * invB : 0.0);
            double e_j = obj_exact(rep[i + 1].st.G, rep[i + 1].st.E, rep[i + 1].st.C, wc, wr) - (rep[i + 1].st.C > B ? rep[i].bud_pen * (rep[i + 1].st.C - B) * invB : 0.0);
            double delta = (1.0 / rep[i].T - 1.0 / rep[i + 1].T) * (e_j - e_i);
            if (delta >= 0.0 || rng.rd() < std::exp(std::max(-30.0, delta))) {
                std::swap(rep[i].st, rep[i + 1].st);
                rep[i].refresh(); rep[i + 1].refresh();
            }
        }
        ++step;
        // Periodically inject global best into coldest replica if stale
        if (has_best && (step % 40 == 0) && rep[0].st.C <= B && compute_pts(rep[0].st.G, rep[0].st.E, rep[0].st.C) < best_pts - 0.05L) {
            rep[0].st.init(best_pi); rep[0].refresh();
        }
    }
}

// Fast Ruin-and-Recreate LNS + Exact Scattered-Subset Slot DP sweep
static void run_dp_and_lns(State& st, double tcap, Rng& rng, double wc = 1.0, double wr = 1.0) {
    static int cur_pi[MAXN + 2], rem_mark[MAXN], stamp = 0;
    int slots[12];
    int iter = 0;
    while (elapsed() < tcap) {
        ++iter;
        if (st.dag_v > 0 || st.win_v > 0) break;
        double alpha = 1.0 / std::max(1.0, (double)(Q_s + st.G));
        double mu_c = wc * invB;
        int op = rng.ri(100);
        if (op < 55) {
            // Exact Scattered-Subset Slot DP (k = 9..11)
            int k = rng.rr(8, 11);
            int sub = rng.ri(4);
            std::vector<int> picked; picked.reserve(k);
            if (sub == 0) {
                // Contiguous block!
                int a = rng.rr(1, std::max(1, N - k + 1));
                for (int i = 0; i < k; ++i) picked.push_back(a + i);
            } else if (sub == 1) {
                // Worst-edge endpoints + their neighbors (scattered!)
                std::vector<std::pair<double, int>> ev; ev.reserve(N - 1);
                for (int p = 1; p < N; ++p)
                    ev.emplace_back(alpha * S_mat[st.pi[p]][st.pi[p + 1]] - wr * 2.0e-6 * R_mat[st.pi[p]][st.pi[p + 1]], p);
                std::sort(ev.begin(), ev.end());
                ++stamp;
                int pool = std::min((int)ev.size(), 60);
                for (int t = 0; t < 60 && (int)picked.size() < k; ++t) {
                    int p = ev[rng.ri(pool)].second + rng.ri(2);
                    if (p >= 1 && p <= N && rem_mark[p] != stamp) { rem_mark[p] = stamp; picked.push_back(p); }
                }
            } else if (sub == 2 && !top_edges.empty()) {
                // Pick a top unused edge (u,v) + random positions near u and v!
                auto [u, v] = top_edges[rng.ri(std::min(500, (int)top_edges.size()))];
                ++stamp;
                for (int c : {st.pos[u], st.pos[v]}) {
                    if (rem_mark[c] != stamp && (int)picked.size() < k) { rem_mark[c] = stamp; picked.push_back(c); }
                    for (int t = 0; t < 6 && (int)picked.size() < k; ++t) {
                        int p = std::clamp(c + rng.rr(-12, 12), 1, N);
                        if (rem_mark[p] != stamp) { rem_mark[p] = stamp; picked.push_back(p); }
                    }
                }
            } else {
                // Pure random scattered subset (or Smith-high-displacement subset!)
                ++stamp;
                for (int t = 0; t < 50 && (int)picked.size() < k; ++t) {
                    int p = rng.rr(1, N);
                    if (rem_mark[p] != stamp) { rem_mark[p] = stamp; picked.push_back(p); }
                }
            }
            if ((int)picked.size() < 2) continue;
            std::sort(picked.begin(), picked.end());
            int kk = std::min(12, (int)picked.size());
            for (int i = 0; i < kk; ++i) slots[i] = picked[i];
            // Try 2 alpha scales (slightly tighter/looser cost penalty!) when near budget
            double mu = (st.C > B * 0.94 && rng.ri(2) == 0) ? mu_c * (1.0 + 0.5 * rng.rd()) : mu_c;
            exact_slot_dp(st, slots, kk, alpha, mu, wr, true, "slot_dp");
        } else {
            // Fast Ruin-and-Recreate (k = 10..48)
            int k_rm = rng.rr(8, std::max(10, std::min(50, N / 7)));
            ++stamp; std::vector<int> removed; removed.reserve(k_rm);
            int strat = rng.ri(3);
            if (strat == 0) {
                std::vector<std::pair<double, int>> ev; ev.reserve(N - 1);
                for (int p = 1; p < N; ++p)
                    ev.emplace_back(alpha * S_mat[st.pi[p]][st.pi[p + 1]] - wr * 2.0e-6 * R_mat[st.pi[p]][st.pi[p + 1]], p);
                std::sort(ev.begin(), ev.end());
                int pool = std::min((int)ev.size(), k_rm * 3);
                for (int t = 0; t < k_rm * 4 && (int)removed.size() < k_rm; ++t) {
                    int u = st.pi[ev[rng.ri(pool)].second + rng.ri(2)];
                    if (rem_mark[u] != stamp) { rem_mark[u] = stamp; removed.push_back(u); }
                }
            } else if (strat == 1) {
                int a = rng.rr(1, std::max(1, N - k_rm + 1));
                for (int p = a; p < a + k_rm && p <= N; ++p) { rem_mark[st.pi[p]] = stamp; removed.push_back(st.pi[p]); }
            } else {
                for (int t = 0; t < k_rm * 3 && (int)removed.size() < k_rm; ++t) {
                    int u = rng.ri(N); if (rem_mark[u] != stamp) { rem_mark[u] = stamp; removed.push_back(u); }
                }
            }
            if (removed.empty()) continue;
            int m = 0; cur_pi[0] = N;
            for (int p = 1; p <= N; ++p) if (rem_mark[st.pi[p]] != stamp) cur_pi[++m] = st.pi[p];
            cur_pi[m + 1] = N;
            std::sort(removed.begin(), removed.end(), [](int a, int b) { return (R[a] - L[a]) < (R[b] - L[b]); });
            for (int i = 0; i < (int)removed.size(); ++i) {
                int j = rng.rr(std::max(0, i - 5), std::min((int)removed.size() - 1, i + 5));
                std::swap(removed[i], removed[j]);
            }
            i64 pO[MAXN + 2], pP[MAXN + 2]; int ppos[MAXN];
            std::fill(ppos, ppos + N, -1);
            i64 g = 0, e = 0, c = 0, ctx = L0; pO[0] = pP[0] = 0;
            for (int p = 1; p <= m; ++p) {
                int a = cur_pi[p]; ppos[a] = p;
                pO[p] = pO[p - 1] + O[a]; pP[p] = pP[p - 1] + P[a];
                c += P[a] * ctx + Po[a] * O[a]; ctx += O[a];
                if (p < m) { g += S_mat[a][cur_pi[p + 1]]; e += R_mat[a][cur_pi[p + 1]]; }
            }
            bool ok = true; double cur_sc = obj_exact(st.G, st.E, st.C, wc, wr);
            bool cur_feas = (st.C <= B);
            for (int idx = 0; idx < (int)removed.size(); ++idx) {
                int u = removed[idx];
                int lo = 1, hi = m + 1;
                for (int v = 0; v < N; ++v) if (ppos[v] >= 0) {
                    if (tc_in[u].test(v)) lo = std::max(lo, ppos[v] + 1);
                    if (tc_out[u].test(v)) hi = std::min(hi, ppos[v]);
                }
                for (int p = m; p >= lo; --p) if (p + 1 > R[cur_pi[p]]) { lo = p + 1; break; }
                if (lo > hi) { ok = false; break; }
                int bp = -1; double bsc = -1e30; i64 bdg = 0, bde = 0, bdc = 0; i64 totP = pP[m];
                for (int p = lo; p <= hi; ++p) {
                    int prv = cur_pi[p - 1], nxt = cur_pi[p];
                    i64 dg = (prv < N ? S_mat[prv][u] : 0) + (nxt < N ? S_mat[u][nxt] : 0) - ((prv < N && nxt < N) ? S_mat[prv][nxt] : 0);
                    i64 de = (prv < N ? R_mat[prv][u] : 0) + (nxt < N ? R_mat[u][nxt] : 0) - ((prv < N && nxt < N) ? R_mat[prv][nxt] : 0);
                    i64 dc = P[u] * (L0 + pO[p - 1]) + Po[u] * O[u] + O[u] * (totP - pP[p - 1]);
                    i64 nc = c + dc;
                    double sc = obj_exact(g + dg, e + de, nc, wc, wr);
                    if (nc > B) sc -= (idx + 1 == (int)removed.size() && cur_feas ? 100.0 : 2.0) * (double)(nc - B) * invB;
                    if (sc > bsc) { bsc = sc; bp = p; bdg = dg; bde = de; bdc = dc; }
                }
                if (bp < 0) { ok = false; break; }
                for (int p = m; p >= bp; --p) { cur_pi[p + 1] = cur_pi[p]; ppos[cur_pi[p + 1]] = p + 1; }
                cur_pi[bp] = u; ppos[u] = bp; ++m; cur_pi[m + 1] = N;
                g += bdg; e += bde; c += bdc;
                for (int p = bp; p <= m; ++p) { int a = cur_pi[p]; pO[p] = pO[p - 1] + O[a]; pP[p] = pP[p - 1] + P[a]; }
            }
            if (!ok || m != N) continue;
            bool feas = true;
            for (int p = 1; p <= N; ++p) if (p < L[cur_pi[p]] || p > R[cur_pi[p]]) { feas = false; break; }
            if (!feas) continue;
            for (auto [u, v] : orig_edges) if (ppos[u] >= ppos[v]) { feas = false; break; }
            if (!feas || (cur_feas && c > B)) continue;
            if (obj_exact(g, e, c, wc, wr) > cur_sc + 1e-11) {
                st.init(cur_pi);
                if (st.C <= B) record_best(st.pi, "lns_rr");
            }
        }
    }
}

static void build_init(int* out, Rng& rng) {
    for (int m = 0; m < 10; ++m) {
        std::vector<int> rem_in(N, 0), used(N, 0);
        for (int u = 0; u < N; ++u) rem_in[u] = (int)adj_in[u].size();
        out[0] = out[N + 1] = N;
        bool ok = true;
        for (int k = 1; k <= N; ++k) {
            int pick = -1; double best = 1e30;
            for (int u = 0; u < N; ++u) {
                if (used[u] || rem_in[u] != 0) continue;
                if (k > R[u]) { ok = false; break; }
                double sc = (m == 0) ? (smith_rk[u] + 0.3 * R[u]) : (R[u] + 0.2 * smith_rk[u] + rng.rd() * 20.0);
                if (R[u] == k) sc -= 1e9;
                if (sc < best) { best = sc; pick = u; }
            }
            if (!ok || pick < 0) { ok = false; break; }
            out[k] = pick; used[pick] = 1;
            for (int v : adj_out[pick]) --rem_in[v];
        }
        if (ok) return;
    }
    out[0] = out[N + 1] = N;
    for (int k = 1; k <= N; ++k) out[k] = topo[k - 1];
}

static bool load_warm(const std::string& path, int* out) {
    std::ifstream f(path); if (!f) return false;
    out[0] = out[N + 1] = N;
    for (int k = 1; k <= N; ++k) { int x; if (!(f >> x)) return false; out[k] = x - 1; }
    return true;
}

int main(int argc, char** argv) {
    T_START = std::chrono::steady_clock::now();
    for (int q = 1; q <= 1024; ++q) lgt[q] = std::log(q / 1024.0);
    double time_lim = 30.0, wc = 1.0, wr = 1.0;
    u64 seed = 1;
    std::string mode = "hybrid", warm_path, out_path;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--time" && i + 1 < argc) time_lim = std::stod(argv[++i]);
        else if (a == "--seed" && i + 1 < argc) seed = std::stoull(argv[++i]);
        else if (a == "--mode" && i + 1 < argc) mode = argv[++i];
        else if (a == "--warm" && i + 1 < argc) warm_path = argv[++i];
        else if (a == "--out" && i + 1 < argc) out_path = argv[++i];
        else if (a == "--wcost" && i + 1 < argc) wc = std::stod(argv[++i]);
        else if (a == "--wrisk" && i + 1 < argc) wr = std::stod(argv[++i]);
        else if (a == "--log") do_log = true;
    }
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    if (!(std::cin >> N >> L0 >> B)) return 1;
    invB = 1.0 / (double)B; Q_s = 0;
    for (int i = 0; i < N; ++i) { std::string qs; std::cin >> qs >> O[i] >> P[i] >> Po[i]; Q_i[i] = parse_milli(qs); Q_s += Q_i[i]; }
    U_s = Q_s + 100000LL * (N - 1);
    std::string tok;
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) { std::cin >> tok; S_mat[i][j] = parse_milli(tok); }
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) { std::cin >> tok; R_mat[i][j] = parse_milli(tok); }
    std::cin >> M; orig_edges.resize(M);
    for (int i = 0; i < M; ++i) { int u, v; std::cin >> u >> v; --u; --v; orig_edges[i] = {u, v}; adj_out[u].push_back(v); adj_in[v].push_back(u); }
    for (int i = 0; i < N; ++i) std::cin >> origL[i] >> origR[i];

    propagate_and_stats();
    build_candidates(wc, wr, 52);
    Rng rng(0xB16B00B52291AULL ^ (seed * 0x9E3779B97F4A7C15ULL) ^ (u64)N);

    if (do_log) {
        std::cerr << "Instance N=" << N << " M=" << M << " ch=" << max_chain
                  << " Cs/B=" << std::fixed << std::setprecision(4) << (double)smith_cost / B
                  << " corrSR=" << std::setprecision(3) << corr_sr << " symS=" << sym_s
                  << " mode=" << mode << " tl=" << time_lim << "\n";
    }

    int init_pi[MAXN + 2];
    if (!warm_path.empty() && load_warm(warm_path, init_pi)) {
        record_best(init_pi, "warm");
    } else {
        build_init(init_pi, rng);
        State tmp; tmp.init(init_pi);
        if (tmp.dag_v == 0 && tmp.win_v == 0 && tmp.C <= B) record_best(tmp.pi, "edf");
    }
    State st; st.init(has_best ? best_pi : init_pi);

    if (mode == "dp_only") {
        run_dp_and_lns(st, time_lim, rng, wc, wr);
    } else if (mode == "pt_only") {
        run_parallel_tempering(st.pi, time_lim, rng, wc, wr, true);
    } else if (mode == "frontier") {
        std::vector<std::pair<double, double>> grid = {
            {0.0, 1.0}, {0.35, 1.0}, {0.7, 1.0}, {1.0, 1.0}, {1.35, 1.0}, {2.0, 1.0},
            {1.0, 0.25}, {1.0, 2.0}, {1.0, 4.0}, {0.5, 2.5}, {1.5, 0.5}
        };
        double slot = time_lim / (double)grid.size();
        for (auto [gwc, gwr] : grid) {
            double te = std::min(time_lim, elapsed() + slot);
            build_candidates(gwc, gwr, 52);
            run_parallel_tempering(has_best ? best_pi : st.pi, elapsed() + slot * 0.72, rng, gwc, gwr, false);
            State s2; s2.init(has_best ? best_pi : st.pi);
            // Re-run short DP polish under (gwc, gwr)
            run_dp_and_lns(s2, te, rng, gwc, gwr);
            if (s2.dag_v == 0 && s2.win_v == 0 && s2.C <= B) {
                ld pts = compute_pts(s2.G, s2.E, s2.C);
                double q = U_s == 0 ? 1.0 : (double)(Q_s + s2.G) / (double)U_s;
                std::cout << "{\"wc\":" << gwc << ",\"wr\":" << gwr
                          << ",\"pts\":" << std::fixed << std::setprecision(6) << (double)pts
                          << ",\"cb\":" << (double)s2.C / B << ",\"q\":" << q
                          << ",\"r\":" << (double)s2.E / (1000.0 * std::max(1, N - 1)) << "}\n";
            }
        }
    } else {
        // Hybrid: alternate Parallel Tempering (6 replicas incl. soft-DAG!) and Exact Slot-DP + LNS!
        int ep = 0;
        while (elapsed() < time_lim - 0.1) {
            ++ep;
            double rem = time_lim - elapsed();
            double slot = std::min(rem, std::max(3.0, time_lim * 0.34));
            if (has_best) st.init(best_pi);
            if (ep % 2 == 1) {
                run_parallel_tempering(st.pi, elapsed() + slot * 0.72, rng, wc, wr, true);
                if (has_best) st.init(best_pi);
                run_dp_and_lns(st, elapsed() + slot * 0.28, rng, wc, wr);
            } else {
                run_dp_and_lns(st, elapsed() + slot * 0.45, rng, wc, wr);
                if (has_best) st.init(best_pi);
                build_candidates(wc, wr, 52);
                run_parallel_tempering(st.pi, elapsed() + slot * 0.55, rng, wc, wr, true);
            }
        }
    }

    if (has_best) {
        if (!out_path.empty()) {
            std::ofstream f(out_path);
            for (int k = 1; k <= N; ++k) { if (k > 1) f << ' '; f << (best_pi[k] + 1); }
            f << '\n';
        } else {
            for (int k = 1; k <= N; ++k) { if (k > 1) std::cout << ' '; std::cout << (best_pi[k] + 1); }
            std::cout << '\n';
        }
        if (do_log) {
            std::cerr << "FINAL pts=" << std::fixed << std::setprecision(6) << (double)best_pts
                      << " src=" << best_src << " best_t=" << std::setprecision(2) << best_time
                      << " cb=" << std::setprecision(4) << (double)best_C / B
                      << " q=" << (U_s == 0 ? 1.0 : (double)(Q_s + best_G) / (double)U_s)
                      << " r=" << (double)best_E / (1000.0 * std::max(1, N - 1)) << "\n";
        }
    } else { std::cerr << "NO FEASIBLE SOLUTION\n"; return 2; }
    return 0;
}
