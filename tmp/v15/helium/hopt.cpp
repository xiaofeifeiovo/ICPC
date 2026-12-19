// Independent optimizer for Codeforces 2291A (tmp/v15/helium/hopt.cpp)
// Designs intentionally distinct from solution_readable.cpp:
//   1. Soft-DAG + Soft-Window + Soft-Budget SA with penalty oscillation (tunneling past DAG chains)
//   2. Feasible DAG-Closure "Drag" moves (pull u + ancestors / push u + descendants, preserving relative order)
//   3. Full-objective Ruin-and-Recreate LNS (worst-edge, interval, Smith-inversion, gap-bridge removal)
//   4. Exhaustive Or-opt (len 1..6), Segment Swap, 2-opt, Pair Swap, and Drag-Insert polish
//   5. Multi-objective parametric sweep (w_cost, w_risk) + Elite Path Relinking
//
// Compile: g++ -O2 -std=c++17 tmp/v15/helium/hopt.cpp -o tmp/v15/helium/hopt
// Usage:
//   ./hopt --time 60 --seed 1 --mode hybrid [--warm FILE] [--out FILE] [--log] [--wcost X] [--wrisk X] < IN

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
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using i64 = int64_t;
using u64 = uint64_t;
using ld = long double;

static constexpr int MAXN = 505;
static constexpr int MAXW = 8; // 8*64 = 512 >= 500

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
    inline double rlog() { return std::log(std::max(1e-18, rd())); }
};

struct Bits {
    u64 w[MAXW] = {};
    inline void set(int i) { w[i >> 6] |= (1ULL << (i & 63)); }
    inline bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
    inline void merge(const Bits& o, int nw) { for (int k = 0; k < nw; ++k) w[k] |= o.w[k]; }
    inline int popcnt(int nw) const { int s = 0; for (int k = 0; k < nw; ++k) s += __builtin_popcountll(w[k]); return s; }
};

static int N, M, NW;
static i64 L0, B, Q_s, U_s, C0;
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
static int max_chain = 1;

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
    bool neg = false;
    size_t i = 0;
    if (!s.empty() && s[0] == '-') { neg = true; i = 1; }
    i64 ip = 0, fp = 0, fd = 0;
    bool dot = false;
    for (; i < s.size(); ++i) {
        if (s[i] == '.') { dot = true; continue; }
        int d = s[i] - '0';
        if (d < 0 || d > 9) continue;
        if (!dot) ip = ip * 10 + d;
        else if (fd < 3) { fp = fp * 10 + d; ++fd; }
    }
    while (fd < 3) { fp *= 10; ++fd; }
    i64 val = ip * 1000 + fp;
    return neg ? -val : val;
}

static inline ld compute_pts(i64 g, i64 e, i64 c) {
    if (U_s == 0) return 100.0L * std::expl(-(ld)c / (ld)B) * std::expl(-2.0e-6L * (ld)e);
    if (Q_s + g <= 0) return 0.0L;
    return 100.0L * ((ld)(Q_s + g) / (ld)U_s) * std::expl(-(ld)c / (ld)B) * std::expl(-2.0e-6L * (ld)e);
}

static inline double obj_val(i64 g, i64 e, i64 c, double w_cost, double w_risk) {
    if (U_s == 0) return -w_cost * invB * (double)c - w_risk * 2.0e-6 * (double)e;
    i64 qg = Q_s + g;
    double lq = (qg > 0) ? std::log((double)qg) : -30.0;
    return lq - w_cost * invB * (double)c - w_risk * 2.0e-6 * (double)e;
}

static bool eval_orig(const int* pi, i64& og, i64& oe, i64& oc, bool& ok_all) {
    static int seen[MAXN], pp[MAXN], stamp = 0;
    ++stamp;
    ok_all = true;
    for (int k = 1; k <= N; ++k) {
        int a = pi[k];
        if (a < 0 || a >= N || seen[a] == stamp) { ok_all = false; return false; }
        seen[a] = stamp;
        pp[a] = k;
        if (k < origL[a] || k > origR[a]) { ok_all = false; }
    }
    for (auto [u, v] : orig_edges) {
        if (pp[u] >= pp[v]) { ok_all = false; break; }
    }
    i64 ctx = L0, c = 0, g = 0, e = 0;
    for (int k = 1; k <= N; ++k) {
        int a = pi[k];
        c += P[a] * ctx + Po[a] * O[a];
        ctx += O[a];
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
        has_best = true;
        best_pts = pts; best_G = g; best_E = e; best_C = c;
        best_time = elapsed();
        best_src = src;
        best_pi[0] = best_pi[N + 1] = N;
        std::memcpy(best_pi + 1, pi + 1, sizeof(int) * N);
        if (do_log) {
            double q = U_s == 0 ? 1.0 : (double)(Q_s + g) / (double)U_s;
            std::cerr << std::fixed << std::setprecision(6)
                      << "[t=" << std::setw(6) << std::setprecision(2) << best_time << "] "
                      << std::setw(14) << src
                      << " pts=" << std::setprecision(6) << (double)pts
                      << " cb=" << std::setprecision(4) << (double)c / (double)B
                      << " q=" << q
                      << " r=" << (double)e / (1000.0 * std::max(1, N - 1)) << "\n";
        }
        return true;
    }
    return false;
}

static void propagate_and_stats() {
    NW = (N + 63) >> 6;
    for (int i = 0; i < N; ++i) { L[i] = origL[i]; R[i] = origR[i]; }
    std::vector<int> indeg(N, 0);
    for (int u = 0; u < N; ++u) for (int v : adj_out[u]) indeg[v]++;
    std::vector<int> q;
    for (int i = 0; i < N; ++i) if (indeg[i] == 0) q.push_back(i);
    topo.clear();
    while (!q.empty()) {
        int u = q.back(); q.pop_back();
        topo.push_back(u);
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
    for (int u : topo) {
        for (int p : adj_in[u]) { tc_in[u].set(p); tc_in[u].merge(tc_in[p], NW); }
    }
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

    // Smith order
    std::iota(smith_ord, smith_ord + N, 0);
    std::sort(smith_ord, smith_ord + N, [](int a, int b) {
        i64 lhs = O[a] * P[b], rhs = O[b] * P[a];
        if (lhs != rhs) return lhs < rhs;
        if (P[a] != P[b]) return P[a] > P[b];
        return a < b;
    });
    i64 ctx = L0, rctx = L0;
    smith_cost = 0; rev_smith_cost = 0;
    for (int i = 0; i < N; ++i) {
        int u = smith_ord[i], v = smith_ord[N - 1 - i];
        smith_rk[u] = i;
        smith_cost += P[u] * ctx + Po[u] * O[u]; ctx += O[u];
        rev_smith_cost += P[v] * rctx + Po[v] * O[v]; rctx += O[v];
    }

    // Stats: corr(S, R) and sym(S)
    double ms = 0, mr = 0; int cnt = 0;
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) if (i != j) {
        ms += S_mat[i][j]; mr += R_mat[i][j]; ++cnt;
    }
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

static void build_candidates(double w_cost = 1.0, double w_risk = 1.0, int K = 48) {
    double alpha = 1.0 / std::max(1.0, (double)(Q_s + 60000LL * (N - 1)));
    top_edges.clear();
    std::vector<std::tuple<double, int, int>> global_e;
    global_e.reserve(std::min(N * 12, N * N));
    for (int u = 0; u < N; ++u) {
        std::vector<std::pair<double, int>> eo, ei;
        eo.reserve(N); ei.reserve(N);
        for (int v = 0; v < N; ++v) {
            if (u == v) continue;
            // Check hard impossibility
            if (tc_in[u].test(v)) continue;
            // Transitive reduction: exists w with u->*w and w->*v
            bool mid = false;
            for (int w = 0; w < NW; ++w) if (tc_out[u].w[w] & tc_in[v].w[w]) { mid = true; break; }
            if (mid) continue;
            int lo = std::max(L[u], L[v] - 1), hi = std::min(R[u], R[v] - 1);
            if (lo > hi || lo > N - 1 || hi < 1) continue;
            double inv_uv = std::max(0.0, (double)(O[u] * P[v] - O[v] * P[u])) * invB;
            double sc = alpha * S_mat[u][v] - w_risk * 2.0e-6 * R_mat[u][v] - w_cost * 0.25 * inv_uv;
            eo.emplace_back(-sc, v);
        }
        int take = std::min(K, (int)eo.size());
        if (take > 0) {
            std::partial_sort(eo.begin(), eo.begin() + take, eo.end());
            cand_out[u].resize(take);
            for (int i = 0; i < take; ++i) cand_out[u][i] = eo[i].second;
            for (int i = 0; i < std::min(6, take); ++i) global_e.emplace_back(eo[i].first, u, eo[i].second);
        } else cand_out[u].clear();
    }
    for (int v = 0; v < N; ++v) {
        std::vector<std::pair<double, int>> ei;
        ei.reserve(N);
        for (int u = 0; u < N; ++u) {
            if (u == v || tc_in[u].test(v)) continue;
            bool mid = false;
            for (int w = 0; w < NW; ++w) if (tc_out[u].w[w] & tc_in[v].w[w]) { mid = true; break; }
            if (mid) continue;
            int lo = std::max(L[u], L[v] - 1), hi = std::min(R[u], R[v] - 1);
            if (lo > hi || lo > N - 1 || hi < 1) continue;
            double inv_uv = std::max(0.0, (double)(O[u] * P[v] - O[v] * P[u])) * invB;
            double sc = alpha * S_mat[u][v] - w_risk * 2.0e-6 * R_mat[u][v] - w_cost * 0.25 * inv_uv;
            ei.emplace_back(-sc, u);
        }
        int take = std::min(K, (int)ei.size());
        if (take > 0) {
            std::partial_sort(ei.begin(), ei.begin() + take, ei.end());
            cand_in[v].resize(take);
            for (int i = 0; i < take; ++i) cand_in[v][i] = ei[i].second;
        } else cand_in[v].clear();
    }
    int ge = std::min(1500, (int)global_e.size());
    if (ge > 0) {
        std::partial_sort(global_e.begin(), global_e.begin() + ge, global_e.end());
        for (int i = 0; i < ge; ++i) top_edges.emplace_back(std::get<1>(global_e[i]), std::get<2>(global_e[i]));
    }
}

struct State {
    int pi[MAXN + 2], pos[MAXN + 1];
    i64 pO[MAXN + 2], pP[MAXN + 2];
    i64 G = 0, E = 0, C = 0;
    int dag_v = 0;       // # violated original DAG edges
    i64 dag_dist = 0;    // sum max(0, pos[u]-pos[v]) over violated DAG edges
    int win_v = 0;       // sum max(0, L[a]-k) + max(0, k-R[a])

    void init(const int* a) {
        pi[0] = pi[N + 1] = N;
        std::memcpy(pi + 1, a + 1, sizeof(int) * N);
        rebuild();
    }
    void rebuild() {
        pi[0] = pi[N + 1] = N;
        pO[0] = pP[0] = 0;
        G = E = 0;
        i64 ctx = L0, c = 0;
        win_v = 0;
        for (int k = 1; k <= N; ++k) {
            int a = pi[k];
            pos[a] = k;
            pO[k] = pO[k - 1] + O[a];
            pP[k] = pP[k - 1] + P[a];
            c += P[a] * ctx + Po[a] * O[a];
            ctx += O[a];
            if (k < N) { G += S_mat[a][pi[k + 1]]; E += R_mat[a][pi[k + 1]]; }
            if (k < L[a]) win_v += L[a] - k;
            else if (k > R[a]) win_v += k - R[a];
        }
        C = c;
        dag_v = 0; dag_dist = 0;
        for (auto [u, v] : orig_edges) {
            if (pos[u] >= pos[v]) { ++dag_v; dag_dist += (pos[u] - pos[v]); }
        }
    }

    inline i64 dc_block_swap(int x, int y, int z) const {
        // Swap [x..y] and [y+1..z]
        i64 oA = pO[y] - pO[x - 1], pA = pP[y] - pP[x - 1];
        i64 oB = pO[z] - pO[y], pB = pP[z] - pP[y];
        return oB * pA - oA * pB;
    }
    inline void ge_block_swap(int x, int y, int z, i64& dg, i64& de) const {
        int px = pi[x - 1], ax = pi[x], ay = pi[y], bx = pi[y + 1], bz = pi[z], nz = pi[z + 1];
        dg = (S_mat[px][bx] + S_mat[bz][ax] + S_mat[ay][nz]) - (S_mat[px][ax] + S_mat[ay][bx] + S_mat[bz][nz]);
        de = (R_mat[px][bx] + R_mat[bz][ax] + R_mat[ay][nz]) - (R_mat[px][ax] + R_mat[ay][bx] + R_mat[bz][nz]);
    }
    inline bool win_ok_block_swap(int x, int y, int z) const {
        int lenB = z - y, lenA = y - x + 1;
        for (int k = x; k <= y; ++k) { int np = k + lenB; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
        for (int k = y + 1; k <= z; ++k) { int np = k - lenA; if (np < L[pi[k]] || np > R[pi[k]]) return false; }
        return true;
    }
    inline bool dag_ok_block_swap(int x, int y, int z) const {
        // No edge from [x..y] to [y+1..z]
        for (int k = x; k <= y; ++k) {
            int u = pi[k];
            for (int v : adj_out[u]) {
                int pv = pos[v];
                if (pv > y && pv <= z) return false;
            }
        }
        return true;
    }
    inline void delta_dag_win_range(int l, int r, const int* old_sub, int& d_dv, i64& d_dd, int& d_wv) const {
        // Call AFTER modifying pi[l..r] and pos[...] for nodes in [l..r], comparing against old_sub[0..r-l]
        // Actually simpler: compute old contribution before mutating, new after.
        (void)l; (void)r; (void)old_sub; (void)d_dv; (void)d_dd; (void)d_wv;
    }
    inline void apply_block_swap_soft(int x, int y, int z, i64 dg, i64 de, i64 dc, bool update_dag_win = true) {
        static int tmp[MAXN + 2];
        static int seen[MAXN], stamp = 0;
        if (update_dag_win) {
            // Update window violation
            for (int k = x; k <= z; ++k) {
                int a = pi[k];
                if (k < L[a]) win_v -= L[a] - k;
                else if (k > R[a]) win_v -= k - R[a];
            }
            // Collect unique incident edges of nodes in [x..z]
            // Fast path: if range small, iterate smaller side?
            int lenA = y - x + 1, lenB = z - y;
            if (lenA <= lenB) {
                // Only edges between A and B can flip! Wait: also dist of edges from A/B to outside changes!
                // Updating dag_dist exactly: track nodes in [x..z]
                ++stamp;
                for (int k = x; k <= z; ++k) seen[pi[k]] = stamp;
                for (int k = x; k <= z; ++k) {
                    int u = pi[k];
                    for (int v : adj_out[u]) {
                        if (pos[u] >= pos[v]) { --dag_v; dag_dist -= (pos[u] - pos[v]); }
                    }
                    for (int p : adj_in[u]) {
                        if (seen[p] == stamp) continue;
                        if (pos[p] >= pos[u]) { --dag_v; dag_dist -= (pos[p] - pos[u]); }
                    }
                }
            } else {
                ++stamp;
                for (int k = x; k <= z; ++k) seen[pi[k]] = stamp;
                for (int k = x; k <= z; ++k) {
                    int u = pi[k];
                    for (int v : adj_out[u]) {
                        if (pos[u] >= pos[v]) { --dag_v; dag_dist -= (pos[u] - pos[v]); }
                    }
                    for (int p : adj_in[u]) {
                        if (seen[p] == stamp) continue;
                        if (pos[p] >= pos[u]) { --dag_v; dag_dist -= (pos[p] - pos[u]); }
                    }
                }
            }
        }
        int lenA = y - x + 1, lenB = z - y;
        std::memcpy(tmp, pi + y + 1, sizeof(int) * lenB);
        std::memmove(pi + x + lenB, pi + x, sizeof(int) * lenA);
        std::memcpy(pi + x, tmp, sizeof(int) * lenB);
        for (int k = x; k <= z; ++k) {
            int a = pi[k];
            pos[a] = k;
            pO[k] = pO[k - 1] + O[a];
            pP[k] = pP[k - 1] + P[a];
        }
        G += dg; E += de; C += dc;
        if (update_dag_win) {
            for (int k = x; k <= z; ++k) {
                int a = pi[k];
                if (k < L[a]) win_v += L[a] - k;
                else if (k > R[a]) win_v += k - R[a];
            }
            ++stamp;
            for (int k = x; k <= z; ++k) seen[pi[k]] = stamp;
            for (int k = x; k <= z; ++k) {
                int u = pi[k];
                for (int v : adj_out[u]) {
                    if (pos[u] >= pos[v]) { ++dag_v; dag_dist += (pos[u] - pos[v]); }
                }
                for (int p : adj_in[u]) {
                    if (seen[p] == stamp) continue;
                    if (pos[p] >= pos[u]) { ++dag_v; dag_dist += (pos[p] - pos[u]); }
                }
            }
        }
    }

    inline void eval_seg_swap(int a, int b, int c, int d, i64& dg, i64& de, i64& dc) const {
        // a <= b < c <= d
        i64 oA = pO[b] - pO[a - 1], pA = pP[b] - pP[a - 1];
        i64 oM = pO[c - 1] - pO[b], pM = pP[c - 1] - pP[b];
        i64 oC = pO[d] - pO[c - 1], pC = pP[d] - pP[c - 1];
        dc = (oC - oA) * pM + (pA - pC) * oM + oC * pA - oA * pC;
        if (c == b + 1) {
            ge_block_swap(a, b, d, dg, de);
        } else {
            int pa = pi[a - 1], ua = pi[a], ub = pi[b], mb = pi[b + 1], mc = pi[c - 1], uc = pi[c], ud = pi[d], nd = pi[d + 1];
            dg = (S_mat[pa][uc] + S_mat[ud][mb] + S_mat[mc][ua] + S_mat[ub][nd])
               - (S_mat[pa][ua] + S_mat[ub][mb] + S_mat[mc][uc] + S_mat[ud][nd]);
            de = (R_mat[pa][uc] + R_mat[ud][mb] + R_mat[mc][ua] + R_mat[ub][nd])
               - (R_mat[pa][ua] + R_mat[ub][mb] + R_mat[mc][uc] + R_mat[ud][nd]);
        }
    }

    inline void apply_seg_swap_soft(int a, int b, int c, int d, i64 dg, i64 de, i64 dc, bool update_dw = true) {
        if (c == b + 1) { apply_block_swap_soft(a, b, d, dg, de, dc, update_dw); return; }
        static int tmp[MAXN + 2];
        static int seen[MAXN], stamp = 0;
        if (update_dw) {
            ++stamp;
            for (int k = a; k <= d; ++k) {
                int u = pi[k]; seen[u] = stamp;
                if (k < L[u]) win_v -= L[u] - k;
                else if (k > R[u]) win_v -= k - R[u];
            }
            for (int k = a; k <= d; ++k) {
                int u = pi[k];
                for (int v : adj_out[u]) if (pos[u] >= pos[v]) { --dag_v; dag_dist -= (pos[u] - pos[v]); }
                for (int p : adj_in[u]) if (seen[p] != stamp && pos[p] >= pos[u]) { --dag_v; dag_dist -= (pos[p] - pos[u]); }
            }
        }
        int lenA = b - a + 1, lenM = c - b - 1, lenC = d - c + 1;
        std::memcpy(tmp, pi + c, sizeof(int) * lenC);
        std::memcpy(tmp + lenC, pi + b + 1, sizeof(int) * lenM);
        std::memcpy(tmp + lenC + lenM, pi + a, sizeof(int) * lenA);
        std::memcpy(pi + a, tmp, sizeof(int) * (lenA + lenM + lenC));
        for (int k = a; k <= d; ++k) {
            int u = pi[k];
            pos[u] = k;
            pO[k] = pO[k - 1] + O[u];
            pP[k] = pP[k - 1] + P[u];
        }
        G += dg; E += de; C += dc;
        if (update_dw) {
            ++stamp;
            for (int k = a; k <= d; ++k) {
                int u = pi[k]; seen[u] = stamp;
                if (k < L[u]) win_v += L[u] - k;
                else if (k > R[u]) win_v += k - R[u];
            }
            for (int k = a; k <= d; ++k) {
                int u = pi[k];
                for (int v : adj_out[u]) if (pos[u] >= pos[v]) { ++dag_v; dag_dist += (pos[u] - pos[v]); }
                for (int p : adj_in[u]) if (seen[p] != stamp && pos[p] >= pos[u]) { ++dag_v; dag_dist += (pos[p] - pos[u]); }
            }
        }
    }

    inline void eval_rev(int a, int b, i64& dg, i64& de, i64& dc) const {
        dg = S_mat[pi[a - 1]][pi[b]] + S_mat[pi[a]][pi[b + 1]] - S_mat[pi[a - 1]][pi[a]] - S_mat[pi[b]][pi[b + 1]];
        de = R_mat[pi[a - 1]][pi[b]] + R_mat[pi[a]][pi[b + 1]] - R_mat[pi[a - 1]][pi[a]] - R_mat[pi[b]][pi[b + 1]];
        for (int k = a; k < b; ++k) {
            dg += S_mat[pi[k + 1]][pi[k]] - S_mat[pi[k]][pi[k + 1]];
            de += R_mat[pi[k + 1]][pi[k]] - R_mat[pi[k]][pi[k + 1]];
        }
        i64 so = 0, sp = 0; dc = 0;
        for (int k = a; k <= b; ++k) {
            int u = pi[k];
            dc += P[u] * (-so) + O[u] * (sp); //Wait check sign!
            so += O[u]; sp += P[u];
        }
        // Check: for pair (i<j) originally O[i]*P[j], after rev O[j]*P[i] -> delta = O[j]*P[i] - O[i]*P[j]
        // At k=j: u=pi[j], so=sum_{i<j} O[i], sp=sum_{i<j} P[i]. Term added = O[j]*sp - P[j]*so. Exact!
    }

    inline void apply_rev_soft(int a, int b, i64 dg, i64 de, i64 dc, bool update_dw = true) {
        static int seen[MAXN], stamp = 0;
        if (update_dw) {
            ++stamp;
            for (int k = a; k <= b; ++k) {
                int u = pi[k]; seen[u] = stamp;
                if (k < L[u]) win_v -= L[u] - k;
                else if (k > R[u]) win_v -= k - R[u];
            }
            for (int k = a; k <= b; ++k) {
                int u = pi[k];
                for (int v : adj_out[u]) if (pos[u] >= pos[v]) { --dag_v; dag_dist -= (pos[u] - pos[v]); }
                for (int p : adj_in[u]) if (seen[p] != stamp && pos[p] >= pos[u]) { --dag_v; dag_dist -= (pos[p] - pos[u]); }
            }
        }
        std::reverse(pi + a, pi + b + 1);
        for (int k = a; k <= b; ++k) {
            int u = pi[k];
            pos[u] = k;
            pO[k] = pO[k - 1] + O[u];
            pP[k] = pP[k - 1] + P[u];
        }
        G += dg; E += de; C += dc;
        if (update_dw) {
            ++stamp;
            for (int k = a; k <= b; ++k) {
                int u = pi[k]; seen[u] = stamp;
                if (k < L[u]) win_v += L[u] - k;
                else if (k > R[u]) win_v += k - R[u];
            }
            for (int k = a; k <= b; ++k) {
                int u = pi[k];
                for (int v : adj_out[u]) if (pos[u] >= pos[v]) { ++dag_v; dag_dist += (pos[u] - pos[v]); }
                for (int p : adj_in[u]) if (seen[p] != stamp && pos[p] >= pos[u]) { ++dag_v; dag_dist += (pos[p] - pos[u]); }
            }
        }
    }

    inline bool try_best_if_feas(const char* src) const {
        if (dag_v == 0 && win_v == 0 && C <= B) {
            return record_best(pi, src);
        }
        return false;
    }

    // Feasible DAG-closure drag: move node u to be placed at/before p (if p < pos[u]) or at/after p (if p > pos[u]).
    // Preserves relative order of all dragged nodes and all remaining nodes -> ALWAYS DAG-feasible!
    bool build_drag_move(int u, int p, int* out_pi, int& lo_chg, int& hi_chg) const {
        int pu = pos[u];
        if (p == pu) return false;
        static int mark[MAXN], stamp = 0;
        ++stamp;
        if (p < pu) {
            // Pull u and all transitive ancestors currently in [p..pu-1] right before p
            mark[u] = stamp;
            int cnt = 1;
            for (int k = p; k < pu; ++k) {
                int x = pi[k];
                if (tc_in[u].test(x)) { mark[x] = stamp; ++cnt; }
            }
            // Wait: if x in [p..pu-1] is ancestor of u, then any ancestor of x in [p..pu-1] is ALSO ancestor of u (transitivity)!
            // So mark is already downward-closed in [p..pu]!
            lo_chg = p; hi_chg = pu;
            int idx = p;
            for (int k = p; k <= pu; ++k) if (mark[pi[k]] == stamp) {
                int a = pi[k];
                if (idx < L[a] || idx > R[a]) return false;
                out_pi[idx++] = a;
            }
            for (int k = p; k <= pu; ++k) if (mark[pi[k]] != stamp) {
                int a = pi[k];
                if (idx < L[a] || idx > R[a]) return false;
                out_pi[idx++] = a;
            }
            return (cnt < pu - p + 1); // non-trivial
        } else {
            // Push u and all transitive descendants currently in [pu+1..p] right after p
            mark[u] = stamp;
            int cnt = 1;
            for (int k = pu + 1; k <= p; ++k) {
                int x = pi[k];
                if (tc_out[u].test(x)) { mark[x] = stamp; ++cnt; }
            }
            lo_chg = pu; hi_chg = p;
            int idx = pu;
            for (int k = pu; k <= p; ++k) if (mark[pi[k]] != stamp) {
                int a = pi[k];
                if (idx < L[a] || idx > R[a]) return false;
                out_pi[idx++] = a;
            }
            for (int k = pu; k <= p; ++k) if (mark[pi[k]] == stamp) {
                int a = pi[k];
                if (idx < L[a] || idx > R[a]) return false;
                out_pi[idx++] = a;
            }
            return (cnt < p - pu + 1);
        }
    }

    void eval_sub_delta(const int* np, int lo, int hi, i64& dg, i64& de, i64& dc) const {
        i64 og = 0, oe = 0, ng = 0, ne = 0;
        i64 ctx = L0 + pO[lo - 1], oc = 0, nc = 0, nctx = ctx;
        for (int k = lo; k <= hi; ++k) {
            int a = pi[k], b = np[k];
            oc += P[a] * ctx; ctx += O[a];
            nc += P[b] * nctx; nctx += O[b];
            if (k < hi) {
                og += S_mat[a][pi[k + 1]]; oe += R_mat[a][pi[k + 1]];
                ng += S_mat[b][np[k + 1]]; ne += R_mat[b][np[k + 1]];
            }
        }
        og += S_mat[pi[lo - 1]][pi[lo]] + S_mat[pi[hi]][pi[hi + 1]];
        oe += R_mat[pi[lo - 1]][pi[lo]] + R_mat[pi[hi]][pi[hi + 1]];
        ng += S_mat[pi[lo - 1]][np[lo]] + S_mat[np[hi]][pi[hi + 1]];
        ne += R_mat[pi[lo - 1]][np[lo]] + R_mat[np[hi]][pi[hi + 1]];
        dg = ng - og; de = ne - oe; dc = nc - oc;
    }

    void apply_sub(const int* np, int lo, int hi, i64 dg, i64 de, i64 dc) {
        std::memcpy(pi + lo, np + lo, sizeof(int) * (hi - lo + 1));
        for (int k = lo; k <= hi; ++k) {
            int a = pi[k];
            pos[a] = k;
            pO[k] = pO[k - 1] + O[a];
            pP[k] = pP[k - 1] + P[a];
        }
        G += dg; E += de; C += dc;
    }

    // Feasible repair of a soft state (preserving current order as much as possible, using topological sort + window repair)
    void repair_feas(Rng& rng, double w_cost, double w_risk) {
        if (dag_v == 0 && win_v == 0) return;
        // Build a valid permutation prioritizing current position + deadline urgency
        std::vector<int> rem_in(N, 0);
        for (int u = 0; u < N; ++u) rem_in[u] = (int)adj_in[u].size();
        static int placed[MAXN], stamp = 0; ++stamp;
        int np[MAXN + 2]; np[0] = np[N + 1] = N;
        bool ok = true;
        for (int k = 1; k <= N; ++k) {
            int best_u = -1; double best_sc = 1e30;
            // Tightest deadline check: count nodes with R[u] == k among unplaced
            int must_u = -1;
            for (int u = 0; u < N; ++u) if (placed[u] != stamp && rem_in[u] == 0) {
                if (R[u] <= k) { must_u = u; break; }
            }
            if (must_u >= 0) best_u = must_u;
            else {
                for (int u = 0; u < N; ++u) if (placed[u] != stamp && rem_in[u] == 0) {
                    double sc = (double)pos[u] + 0.05 * R[u];
                    if (R[u] - k < 5) sc -= 1000.0 * (5 - (R[u] - k));
                    if (sc < best_sc) { best_sc = sc; best_u = u; }
                }
            }
            if (best_u < 0) { ok = false; break; }
            np[k] = best_u; placed[best_u] = stamp;
            for (int v : adj_out[best_u]) --rem_in[v];
        }
        if (ok) {
            init(np);
            if (win_v > 0) {
                // Quick swap repair for windows
                for (int it = 0; it < N * 4 && win_v > 0; ++it) {
                    int a = -1;
                    for (int k = 1; k <= N; ++k) if (k < L[pi[k]] || k > R[pi[k]]) { a = k; break; }
                    if (a < 0) break;
                    int u = pi[a];
                    int lo = L[u], hi = R[u];
                    for (int p : adj_in[u]) lo = std::max(lo, pos[p] + 1);
                    for (int v : adj_out[u]) hi = std::min(hi, pos[v] - 1);
                    int b = (lo <= hi) ? rng.rr(lo, hi) : rng.rr(1, N);
                    if (b == a) continue;
                    i64 dg, de, dc; eval_seg_swap(std::min(a, b), std::min(a, b), std::max(a, b), std::max(a, b), dg, de, dc);
                    int old_w = win_v, old_d = dag_v;
                    apply_seg_swap_soft(std::min(a, b), std::min(a, b), std::max(a, b), std::max(a, b), dg, de, dc, true);
                    if (win_v > old_w || dag_v > old_d) {
                        eval_seg_swap(std::min(a, b), std::min(a, b), std::max(a, b), std::max(a, b), dg, de, dc);
                        apply_seg_swap_soft(std::min(a, b), std::min(a, b), std::max(a, b), std::max(a, b), dg, de, dc, true);
                    }
                }
            }
        }
        (void)w_cost; (void)w_risk;
    }

    // Check if single-element shift (from a to c) keeps ALL windows and DAG ok
    inline bool can_shift_feas(int a, int c) const {
        if (a == c || c < 1 || c > N) return false;
        int x, y, z;
        if (c > a) { x = a; y = a; z = c; }
        else { x = c; y = a - 1; z = a; }
        return win_ok_block_swap(x, y, z) && dag_ok_block_swap(x, y, z);
    }
};

// Build a feasible initial order via EDF + cost/randomization
static bool build_init_edf(int* out, int mode, Rng& rng) {
    // mode 0: Smith+EDF, 1: random+EDF, 2: gain-greedy+EDF
    std::vector<int> rem_in(N, 0), used(N, 0);
    for (int u = 0; u < N; ++u) rem_in[u] = (int)adj_in[u].size();
    out[0] = out[N + 1] = N;
    double alpha = 1.0 / std::max(1.0, (double)(Q_s + 50000LL * (N - 1)));
    for (int k = 1; k <= N; ++k) {
        int pick = -1; double best = 1e30;
        for (int u = 0; u < N; ++u) {
            if (used[u] || rem_in[u] != 0) continue;
            if (k > R[u]) return false;
            double sc;
            if (mode == 0) sc = (double)smith_rk[u] + 0.3 * R[u];
            else if (mode == 1) sc = (double)R[u] + 0.2 * smith_rk[u] + rng.rd() * 10.0;
            else {
                double prev_b = (k > 1) ? (alpha * S_mat[out[k - 1]][u] - 2.0e-6 * R_mat[out[k - 1]][u]) : 0.0;
                sc = -prev_b * 100.0 + 0.02 * smith_rk[u] + (R[u] - k < 8 ? -500.0 : 0.0);
            }
            if (R[u] == k) sc -= 1e9;
            if (sc < best) { best = sc; pick = u; }
        }
        if (pick < 0) return false;
        out[k] = pick; used[pick] = 1;
        for (int v : adj_out[pick]) --rem_in[v];
    }
    return true;
}

// Budget reduction greedy polish (preserving DAG + windows)
static void reduce_cost(State& st, double tcap) {
    if (st.C <= B) return;
    bool imp = true;
    while (imp && st.C > B && elapsed() < tcap) {
        imp = false;
        for (int a = 1; a <= N && st.C > B; ++a) {
            int u = st.pi[a];
            int lo = L[u], hi = R[u];
            for (int p : adj_in[u]) lo = std::max(lo, st.pos[p] + 1);
            for (int v : adj_out[u]) hi = std::min(hi, st.pos[v] - 1);
            int bc = a; i64 bdc = 0;
            for (int c = lo; c <= hi; ++c) {
                if (c == a) continue;
                int x = c > a ? a : c, y = c > a ? a : a - 1, z = c > a ? c : a;
                i64 dc = st.dc_block_swap(x, y, z);
                if (dc < bdc && st.win_ok_block_swap(x, y, z)) { bdc = dc; bc = c; }
            }
            if (bc != a) {
                int x = bc > a ? a : bc, y = bc > a ? a : a - 1, z = bc > a ? bc : a;
                i64 dg, de; st.ge_block_swap(x, y, z, dg, de);
                st.apply_block_swap_soft(x, y, z, dg, de, bdc, false);
                imp = true;
            }
        }
    }
    if (st.C > B && elapsed() < tcap) {
        // Also try swaps
        for (int a = 1; a <= N && st.C > B; ++a) {
            for (int b = a + 1; b <= N; ++b) {
                if (b > R[st.pi[a]] || a < L[st.pi[b]]) continue;
                i64 dg, de, dc; st.eval_seg_swap(a, a, b, b, dg, de, dc);
                if (dc >= 0) continue;
                // quick DAG check for swap
                bool ok = true;
                int u = st.pi[a], v = st.pi[b];
                for (int w : adj_out[u]) if (st.pos[w] <= b) { ok = false; break; }
                if (!ok) continue;
                for (int w : adj_in[v]) if (st.pos[w] >= a) { ok = false; break; }
                if (!ok) continue;
                st.apply_seg_swap_soft(a, a, b, b, dg, de, dc, false);
                if (st.C <= B) break;
            }
        }
    }
}

// Module 1: Feasible Exhaustive Polish (Or-opt len 1..6 + Swap + 2-opt + Drag-Insert)
static void feasible_polish(State& st, double tcap, double w_cost = 1.0, double w_risk = 1.0, bool record_true = true) {
    if (st.dag_v > 0 || st.win_v > 0) return;
    bool use_true = record_true && std::fabs(w_cost - 1.0) < 1e-9 && std::fabs(w_risk - 1.0) < 1e-9;
    static int buf[MAXN + 2];
    bool imp = true;
    int rounds = 0;
    while (imp && elapsed() < tcap && rounds < 40) {
        imp = false; ++rounds;
        // 1. Or-opt for segment lengths 1, 2, 3, 4, 6
        int lens[] = {1, 2, 3, 4, 6};
        for (int len : lens) {
            if (len >= N || elapsed() >= tcap) break;
            for (int a = 1; a + len - 1 <= N && elapsed() < tcap; ++a) {
                int b = a + len - 1;
                double cur = obj_val(st.G, st.E, st.C, w_cost, w_risk);
                bool cur_feas = (st.C <= B);
                // Compute legal range [lo, hi] for start position of block [a..b]
                int lo = 1, hi = N - len + 1;
                for (int k = a; k <= b; ++k) {
                    int u = st.pi[k];
                    lo = std::max(lo, L[u] - (k - a));
                    hi = std::min(hi, R[u] - (k - a));
                    for (int p : adj_in[u]) if (st.pos[p] < a) lo = std::max(lo, st.pos[p] + 1);
                    for (int v : adj_out[u]) if (st.pos[v] > b) hi = std::min(hi, st.pos[v] - len);
                }
                if (lo >= hi) continue;
                int best_pos = a; double best_sc = cur;
                i64 best_dg = 0, best_de = 0, best_dc = 0;
                // Check left shifts (moving [a..b] left to start at p in [lo..a-1])
                // For window feasibility of displaced nodes [p..a-1] moving right by +len:
                int l_min = a;
                for (int k = a - 1; k >= lo; --k) {
                    if (k + len > R[st.pi[k]]) break;
                    l_min = k;
                }
                for (int p = l_min; p < a; ++p) {
                    i64 dg, de, dc;
                    st.ge_block_swap(p, a - 1, b, dg, de);
                    dc = st.dc_block_swap(p, a - 1, b);
                    i64 nc = st.C + dc;
                    if (use_true && cur_feas && nc > B) continue;
                    double sc = obj_val(st.G + dg, st.E + de, nc, w_cost, w_risk);
                    if (sc > best_sc + 1e-11) {
                        best_sc = sc; best_pos = p; best_dg = dg; best_de = de; best_dc = dc;
                    }
                }
                // Check right shifts (moving [a..b] right to start at p in [a+1..hi], i.e. end at p+len-1)
                int r_max = a;
                for (int k = b + 1; k <= hi + len - 1; ++k) {
                    if (k - len < L[st.pi[k]]) break;
                    r_max = k - len + 1;
                }
                for (int p = a + 1; p <= r_max; ++p) {
                    int z = p + len - 1;
                    i64 dg, de, dc;
                    st.ge_block_swap(a, b, z, dg, de);
                    dc = st.dc_block_swap(a, b, z);
                    i64 nc = st.C + dc;
                    if (use_true && cur_feas && nc > B) continue;
                    double sc = obj_val(st.G + dg, st.E + de, nc, w_cost, w_risk);
                    if (sc > best_sc + 1e-11) {
                        best_sc = sc; best_pos = p; best_dg = dg; best_de = de; best_dc = dc;
                    }
                }
                if (best_pos != a) {
                    if (best_pos < a) st.apply_block_swap_soft(best_pos, a - 1, b, best_dg, best_de, best_dc, false);
                    else st.apply_block_swap_soft(a, b, best_pos + len - 1, best_dg, best_de, best_dc, false);
                    if (record_true && st.C <= B) record_best(st.pi, "polish_or");
                    imp = true;
                }
            }
        }
        // 2. Pair swap (full neighborhood if small/fast, else candidate-focused)
        for (int a = 1; a <= N && elapsed() < tcap; ++a) {
            int u = st.pi[a];
            int lo = L[u], hi = R[u];
            for (int p : adj_in[u]) lo = std::max(lo, st.pos[p] + 1);
            for (int v : adj_out[u]) hi = std::min(hi, st.pos[v] - 1);
            double cur = obj_val(st.G, st.E, st.C, w_cost, w_risk);
            bool cur_feas = (st.C <= B);
            int best_b = -1; double best_sc = cur; i64 bdg = 0, bde = 0, bdc = 0;
            for (int b = lo; b <= hi; ++b) {
                if (b == a) continue;
                int x = std::min(a, b), y = std::max(a, b);
                if (y > R[st.pi[x]] || x < L[st.pi[y]]) continue;
                int ux = st.pi[x], vy = st.pi[y];
                bool ok = true;
                for (int w : adj_out[ux]) if (st.pos[w] <= y) { ok = false; break; }
                if (!ok) continue;
                for (int w : adj_in[vy]) if (st.pos[w] >= x) { ok = false; break; }
                if (!ok) continue;
                i64 dg, de, dc; st.eval_seg_swap(x, x, y, y, dg, de, dc);
                i64 nc = st.C + dc;
                if (use_true && cur_feas && nc > B) continue;
                double sc = obj_val(st.G + dg, st.E + de, nc, w_cost, w_risk);
                if (sc > best_sc + 1e-11) { best_sc = sc; best_b = b; bdg = dg; bde = de; bdc = dc; }
            }
            if (best_b >= 0) {
                int x = std::min(a, best_b), y = std::max(a, best_b);
                st.apply_seg_swap_soft(x, x, y, y, bdg, bde, bdc, false);
                if (record_true && st.C <= B) record_best(st.pi, "polish_swap");
                imp = true;
            }
        }
        // 3. DAG-closure Drag moves (pull u+ancestors to candidate predecessor, push u+descendants to candidate successor)
        for (int u = 0; u < N && elapsed() < tcap; ++u) {
            int pu = st.pos[u];
            double cur = obj_val(st.G, st.E, st.C, w_cost, w_risk);
            bool cur_feas = (st.C <= B);
            int tried = 0;
            for (int v : cand_in[u]) {
                if (++tried > 12) break;
                int pv = st.pos[v];
                int p = (pv < pu) ? pv + 1 : pv;
                if (p == pu || p < 1 || p > N) continue;
                int lo, hi;
                if (!st.build_drag_move(u, p, buf, lo, hi)) continue;
                i64 dg, de, dc; st.eval_sub_delta(buf, lo, hi, dg, de, dc);
                i64 nc = st.C + dc;
                if (use_true && cur_feas && nc > B) continue;
                if (obj_val(st.G + dg, st.E + de, nc, w_cost, w_risk) > cur + 1e-11) {
                    st.apply_sub(buf, lo, hi, dg, de, dc);
                    if (record_true && st.C <= B) record_best(st.pi, "polish_drag");
                    imp = true;
                    break;
                }
            }
            if (imp) continue;
            tried = 0;
            for (int v : cand_out[u]) {
                if (++tried > 12) break;
                int pv = st.pos[v];
                int p = (pv > pu) ? pv - 1 : pv;
                if (p == pu || p < 1 || p > N) continue;
                int lo, hi;
                if (!st.build_drag_move(u, p, buf, lo, hi)) continue;
                i64 dg, de, dc; st.eval_sub_delta(buf, lo, hi, dg, de, dc);
                i64 nc = st.C + dc;
                if (use_true && cur_feas && nc > B) continue;
                if (obj_val(st.G + dg, st.E + de, nc, w_cost, w_risk) > cur + 1e-11) {
                    st.apply_sub(buf, lo, hi, dg, de, dc);
                    if (record_true && st.C <= B) record_best(st.pi, "polish_drag");
                    imp = true;
                    break;
                }
            }
        }
        // 4. 2-opt reversals (when symmetric or small range)
        if (sym_s > 0.15) {
            for (int a = 1; a < N && elapsed() < tcap; ++a) {
                int maxb = std::min(N, a + (sym_s > 0.35 ? 120 : 30));
                double cur = obj_val(st.G, st.E, st.C, w_cost, w_risk);
                bool cur_feas = (st.C <= B);
                for (int b = a + 1; b <= maxb; ++b) {
                    bool ok = true;
                    for (int k = a; k <= b; ++k) {
                        int np = a + b - k, u = st.pi[k];
                        if (np < L[u] || np > R[u]) { ok = false; break; }
                        for (int w : adj_out[u]) if (st.pos[w] <= b) { ok = false; break; }
                        if (!ok) break;
                    }
                    if (!ok) continue;
                    i64 dg, de, dc; st.eval_rev(a, b, dg, de, dc);
                    i64 nc = st.C + dc;
                    if (use_true && cur_feas && nc > B) continue;
                    if (obj_val(st.G + dg, st.E + de, nc, w_cost, w_risk) > cur + 1e-11) {
                        st.apply_rev_soft(a, b, dg, de, dc, false);
                        if (record_true && st.C <= B) record_best(st.pi, "polish_rev");
                        imp = true;
                        break;
                    }
                }
            }
        }
    }
}

// Module 2: Soft-DAG + Soft-Window + Soft-Budget SA (tunnels directly across DAG chains & budget)
static void soft_sa(State& st, double tcap, Rng& rng, double w_cost = 1.0, double w_risk = 1.0,
                    bool soft_dag = true, double t0_scale = 1.0, const char* tag = "soft_sa") {
    double t0 = elapsed(), dur = tcap - t0;
    if (dur <= 0.05) return;
    double alpha = 1.0 / std::max(1.0, (double)(Q_s + 50000LL * (N - 1)));
    double T_init = std::max(0.002, 0.012 * t0_scale);
    double T_end = 0.00012;
    double lr = std::log(T_end / T_init);

    // Penalty weights (oscillate so solver can tunnel through DAG edges and return to feasible)
    double dag_pen_base = soft_dag ? 0.008 : 100.0;
    double dag_pen = dag_pen_base;
    double win_pen = soft_dag ? 0.005 : 100.0;
    double bud_pen = 1.5;

    auto energy = [&](i64 g, i64 e, i64 c, int dv, i64 dd, int wv) -> double {
        double sc = obj_val(g, e, c, w_cost, w_risk);
        double over = (c > B) ? bud_pen * (double)(c - B) * invB : 0.0;
        double dp = dv * dag_pen + dd * (dag_pen * 0.04);
        double wp = wv * win_pen;
        return sc - over - dp - wp;
    };

    double T = T_init;
    static int drag_buf[MAXN + 2];
    int feas_hits = 0, dag_infeas_samples = 0, bud_infeas_samples = 0, samples = 0;

    // Track violated DAG edge list for targeted repair moves
    std::vector<std::pair<int, int>> viol_e;
    auto rebuild_viol = [&]() {
        viol_e.clear();
        for (auto [u, v] : orig_edges) if (st.pos[u] >= st.pos[v]) viol_e.emplace_back(u, v);
    };
    if (soft_dag) rebuild_viol();

    for (u64 it = 0; ; ++it) {
        if ((it & 1023) == 0) {
            double nw = elapsed();
            if (nw >= tcap) break;
            double pr = (nw - t0) / dur;
            T = T_init * std::exp(lr * pr);
            if (soft_dag) {
                // Periodic oscillation in middle, then tighten hard in last 18%
                if (pr < 0.80) {
                    double wave = 0.5 + 0.5 * std::sin(pr * 6.0 * 3.1415926535);
                    dag_pen = (0.003 + 0.055 * wave) * (0.6 + 2.0 * pr);
                    win_pen = (0.002 + 0.03 * wave) * (0.6 + 1.5 * pr);
                } else {
                    double q = (pr - 0.80) / 0.20;
                    dag_pen = 0.04 * std::exp(6.0 * q);
                    win_pen = 0.03 * std::exp(6.0 * q);
                }
            }
            if ((it & 4095) == 0 && samples > 0) {
                double bf = (double)bud_infeas_samples / samples;
                if (pr > 0.88 && (bf > 0 || st.C > B)) bud_pen = std::min(1e5, bud_pen * 1.6);
                else if (bf > 0.30) bud_pen = std::min(1e4, bud_pen * 1.22);
                else if (bf < 0.05 && st.C > B * 0.96) bud_pen = std::max(0.25, bud_pen * 0.88);
                samples = bud_infeas_samples = dag_infeas_samples = 0;
            }
            if (soft_dag && (it & 8191) == 0) rebuild_viol();
        }
        if ((it & 63) == 0) {
            ++samples;
            if (st.C > B) ++bud_infeas_samples;
            if (st.dag_v > 0) ++dag_infeas_samples;
        }

        double cur_e = energy(st.G, st.E, st.C, st.dag_v, st.dag_dist, st.win_v);
        int mv = rng.ri(100);

        if (soft_dag && st.dag_v > 0 && !viol_e.empty() && mv < 20) {
            // Targeted DAG-violation repair move: swap or shift endpoints of a violated edge
            auto [u, v] = viol_e[rng.ri((int)viol_e.size())];
            int pu = st.pos[u], pv = st.pos[v];
            if (pu < pv) continue;
            if (rng.ri(2) == 0) {
                // Move u just left of v (or v just right of u)
                int x, y, z;
                if (rng.ri(2) == 0) { x = pv; y = pu - 1; z = pu; }
                else { x = pv; y = pv; z = pu; }
                i64 dg, de, dc; st.ge_block_swap(x, y, z, dg, de); dc = st.dc_block_swap(x, y, z);
                int odw = st.dag_v, owv = st.win_v; i64 odd = st.dag_dist;
                st.apply_block_swap_soft(x, y, z, dg, de, dc, true);
                double ne = energy(st.G, st.E, st.C, st.dag_v, st.dag_dist, st.win_v);
                if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                    if (st.try_best_if_feas(tag)) ++feas_hits;
                } else {
                    // Undo: reverse block swap [x..z] where old B moved to [x..x+lenB-1]
                    int nlenA = z - y;
                    i64 udg, ude, udc; st.ge_block_swap(x, x + nlenA - 1, z, udg, ude); udc = st.dc_block_swap(x, x + nlenA - 1, z);
                    st.apply_block_swap_soft(x, x + nlenA - 1, z, udg, ude, udc, true);
                    (void)odw; (void)owv; (void)odd;
                }
            } else {
                // Swap u and v directly
                i64 dg, de, dc; st.eval_seg_swap(pv, pv, pu, pu, dg, de, dc);
                st.apply_seg_swap_soft(pv, pv, pu, pu, dg, de, dc, true);
                double ne = energy(st.G, st.E, st.C, st.dag_v, st.dag_dist, st.win_v);
                if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                    if (st.try_best_if_feas(tag)) ++feas_hits;
                } else {
                    i64 udg, ude, udc; st.eval_seg_swap(pv, pv, pu, pu, udg, ude, udc);
                    st.apply_seg_swap_soft(pv, pv, pu, pu, udg, ude, udc, true);
                }
            }
        } else if (mv < 46) {
            // Single-node shift (candidate-guided 70%, random 30%)
            int a = rng.rr(1, N), u = st.pi[a], c;
            if (rng.ri(100) < 70 && (!cand_out[u].empty() || !cand_in[u].empty())) {
                if ((rng.ri(2) == 0 && !cand_in[u].empty()) || cand_out[u].empty()) {
                    int v = cand_in[u][rng.ri(std::min(20, (int)cand_in[u].size()))];
                    c = st.pos[v]; if (c < a) ++c;
                } else {
                    int v = cand_out[u][rng.ri(std::min(20, (int)cand_out[u].size()))];
                    c = st.pos[v]; if (c > a) --c;
                }
            } else {
                int lo = soft_dag ? std::max(1, L[u] - 5) : L[u];
                int hi = soft_dag ? std::min(N, R[u] + 5) : R[u];
                c = rng.rr(lo, hi);
            }
            if (c < 1 || c > N || c == a) continue;
            int x = c > a ? a : c, y = c > a ? a : a - 1, z = c > a ? c : a;
            if (!soft_dag) {
                if (!st.win_ok_block_swap(x, y, z) || !st.dag_ok_block_swap(x, y, z)) continue;
                i64 dg, de, dc; st.ge_block_swap(x, y, z, dg, de); dc = st.dc_block_swap(x, y, z);
                double ne = energy(st.G + dg, st.E + de, st.C + dc, 0, 0, 0);
                if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                    st.apply_block_swap_soft(x, y, z, dg, de, dc, false);
                    if (st.try_best_if_feas(tag)) ++feas_hits;
                }
            } else {
                i64 dg, de, dc; st.ge_block_swap(x, y, z, dg, de); dc = st.dc_block_swap(x, y, z);
                st.apply_block_swap_soft(x, y, z, dg, de, dc, true);
                double ne = energy(st.G, st.E, st.C, st.dag_v, st.dag_dist, st.win_v);
                if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                    if (st.try_best_if_feas(tag)) ++feas_hits;
                } else {
                    int nlenA = z - y;
                    i64 udg, ude, udc; st.ge_block_swap(x, x + nlenA - 1, z, udg, ude); udc = st.dc_block_swap(x, x + nlenA - 1, z);
                    st.apply_block_swap_soft(x, x + nlenA - 1, z, udg, ude, udc, true);
                }
            }
        } else if (mv < 72) {
            // Contiguous block shift (arbitrary length 2..N/4)
            int r = rng.ri(100);
            int len = rng.rr(2, std::max(2, std::min(N - 1, r < 50 ? 6 : (r < 85 ? 25 : N / 4))));
            int a = rng.rr(1, N - len + 1), b = a + len - 1;
            int u = st.pi[a], v = st.pi[b], c;
            if (rng.ri(100) < 65 && (!cand_in[u].empty() || !cand_out[v].empty())) {
                if ((rng.ri(2) == 0 && !cand_in[u].empty()) || cand_out[v].empty()) {
                    int p = st.pos[cand_in[u][rng.ri(std::min(16, (int)cand_in[u].size()))]];
                    c = (p > b) ? p : p + 1;
                } else {
                    int p = st.pos[cand_out[v][rng.ri(std::min(16, (int)cand_out[v].size()))]];
                    c = (p < a) ? p : p - 1;
                }
            } else {
                c = rng.rr(1, N);
            }
            if (c < 1 || c > N || (c >= a && c <= b)) continue;
            int x = c > b ? a : c, y = c > b ? b : a - 1, z = c > b ? c : b;
            if (!soft_dag) {
                if (!st.win_ok_block_swap(x, y, z) || !st.dag_ok_block_swap(x, y, z)) continue;
                i64 dg, de, dc; st.ge_block_swap(x, y, z, dg, de); dc = st.dc_block_swap(x, y, z);
                double ne = energy(st.G + dg, st.E + de, st.C + dc, 0, 0, 0);
                if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                    st.apply_block_swap_soft(x, y, z, dg, de, dc, false);
                    if (st.try_best_if_feas(tag)) ++feas_hits;
                }
            } else {
                i64 dg, de, dc; st.ge_block_swap(x, y, z, dg, de); dc = st.dc_block_swap(x, y, z);
                st.apply_block_swap_soft(x, y, z, dg, de, dc, true);
                double ne = energy(st.G, st.E, st.C, st.dag_v, st.dag_dist, st.win_v);
                if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                    if (st.try_best_if_feas(tag)) ++feas_hits;
                } else {
                    int nlenA = z - y;
                    i64 udg, ude, udc; st.ge_block_swap(x, x + nlenA - 1, z, udg, ude); udc = st.dc_block_swap(x, x + nlenA - 1, z);
                    st.apply_block_swap_soft(x, x + nlenA - 1, z, udg, ude, udc, true);
                }
            }
        } else if (mv < 86) {
            // Segment swap (unequal lengths 1..8)
            int l1 = rng.rr(1, std::min(8, N / 4)), l2 = rng.rr(1, std::min(8, N / 4));
            int a = rng.rr(1, N - l1 - l2 + 1), b = a + l1 - 1;
            int c = rng.rr(b + 1, N - l2 + 1), d = c + l2 - 1;
            if (!soft_dag) {
                // Quick feasibility check
                bool ok = true;
                int shiftA = d - b, shiftC = a - c, shiftM = l2 - l1;
                for (int k = a; k <= b && ok; ++k) { int np = k + shiftA; if (np < L[st.pi[k]] || np > R[st.pi[k]]) ok = false; }
                for (int k = b + 1; k < c && ok; ++k) { int np = k + shiftM; if (np < L[st.pi[k]] || np > R[st.pi[k]]) ok = false; }
                for (int k = c; k <= d && ok; ++k) { int np = k + shiftC; if (np < L[st.pi[k]] || np > R[st.pi[k]]) ok = false; }
                if (!ok) continue;
                for (int k = a; k <= b && ok; ++k) for (int w : adj_out[st.pi[k]]) if (st.pos[w] <= d) ok = false;
                for (int k = b + 1; k < c && ok; ++k) for (int w : adj_out[st.pi[k]]) if (st.pos[w] >= c && st.pos[w] <= d) ok = false;
                if (!ok) continue;
                i64 dg, de, dc; st.eval_seg_swap(a, b, c, d, dg, de, dc);
                double ne = energy(st.G + dg, st.E + de, st.C + dc, 0, 0, 0);
                if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                    st.apply_seg_swap_soft(a, b, c, d, dg, de, dc, false);
                    if (st.try_best_if_feas(tag)) ++feas_hits;
                }
            } else {
                i64 dg, de, dc; st.eval_seg_swap(a, b, c, d, dg, de, dc);
                st.apply_seg_swap_soft(a, b, c, d, dg, de, dc, true);
                double ne = energy(st.G, st.E, st.C, st.dag_v, st.dag_dist, st.win_v);
                if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                    if (st.try_best_if_feas(tag)) ++feas_hits;
                } else {
                    int nc1 = a + l2 - 1, nc2 = d - l1 + 1;
                    i64 udg, ude, udc; st.eval_seg_swap(a, nc1, nc2, d, udg, ude, udc);
                    st.apply_seg_swap_soft(a, nc1, nc2, d, udg, ude, udc, true);
                }
            }
        } else if (mv < 94 && !soft_dag) {
            // Feasible DAG-closure drag move!
            int u = rng.ri(N), pu = st.pos[u], p;
            if (!cand_in[u].empty() && rng.ri(2) == 0) {
                int pv = st.pos[cand_in[u][rng.ri(std::min(16, (int)cand_in[u].size()))]];
                p = (pv < pu) ? pv + 1 : pv;
            } else if (!cand_out[u].empty()) {
                int pv = st.pos[cand_out[u][rng.ri(std::min(16, (int)cand_out[u].size()))]];
                p = (pv > pu) ? pv - 1 : pv;
            } else p = rng.rr(std::max(1, L[u]), std::min(N, R[u]));
            int lo, hi;
            if (!st.build_drag_move(u, p, drag_buf, lo, hi)) continue;
            i64 dg, de, dc; st.eval_sub_delta(drag_buf, lo, hi, dg, de, dc);
            double ne = energy(st.G + dg, st.E + de, st.C + dc, 0, 0, 0);
            if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                st.apply_sub(drag_buf, lo, hi, dg, de, dc);
                if (st.try_best_if_feas(tag)) ++feas_hits;
            }
        } else {
            // Reversal (2-opt), useful for symmetric or soft-DAG tunneling
            if (!soft_dag && sym_s <= 0.15) continue;
            int a = rng.rr(1, N - 1);
            int maxl = sym_s > 0.35 ? std::min(N - a, 80) : std::min(N - a, 20);
            int b = a + rng.rr(1, std::max(1, maxl));
            if (!soft_dag) {
                bool ok = true;
                for (int k = a; k <= b && ok; ++k) {
                    int np = a + b - k, u = st.pi[k];
                    if (np < L[u] || np > R[u]) ok = false;
                    for (int w : adj_out[u]) if (st.pos[w] <= b) ok = false;
                }
                if (!ok) continue;
                i64 dg, de, dc; st.eval_rev(a, b, dg, de, dc);
                double ne = energy(st.G + dg, st.E + de, st.C + dc, 0, 0, 0);
                if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                    st.apply_rev_soft(a, b, dg, de, dc, false);
                    if (st.try_best_if_feas(tag)) ++feas_hits;
                }
            } else {
                i64 dg, de, dc; st.eval_rev(a, b, dg, de, dc);
                st.apply_rev_soft(a, b, dg, de, dc, true);
                double ne = energy(st.G, st.E, st.C, st.dag_v, st.dag_dist, st.win_v);
                if (ne >= cur_e || rng.rlog() * T < ne - cur_e) {
                    if (st.try_best_if_feas(tag)) ++feas_hits;
                } else {
                    i64 udg, ude, udc; st.eval_rev(a, b, udg, ude, udc);
                    st.apply_rev_soft(a, b, udg, ude, udc, true);
                }
            }
        }
    }
    if (soft_dag && (st.dag_v > 0 || st.win_v > 0)) st.repair_feas(rng, w_cost, w_risk);
    (void)alpha; (void)feas_hits;
}

// Module 3: Full-objective Ruin-and-Recreate LNS
static void lns_rr(State& st, double tcap, Rng& rng, double w_cost = 1.0, double w_risk = 1.0, bool record_true = true) {
    if (st.dag_v > 0 || st.win_v > 0) return;
    bool use_true = record_true && std::fabs(w_cost - 1.0) < 1e-9 && std::fabs(w_risk - 1.0) < 1e-9;
    static int cur_pi[MAXN + 2], rem_mark[MAXN], stamp = 0;
    double cur_sc = obj_val(st.G, st.E, st.C, w_cost, w_risk);
    bool cur_feas = (st.C <= B);

    while (elapsed() < tcap) {
        int k_rm = rng.rr(std::max(4, N / 45), std::max(8, std::min(64, N / 6)));
        int strat = rng.ri(5);
        ++stamp;
        std::vector<int> removed;
        removed.reserve(k_rm);

        if (strat == 0) {
            // Worst-edge endpoints removal
            std::vector<std::pair<double, int>> ev;
            ev.reserve(N - 1);
            double alpha = 1.0 / std::max(1.0, (double)(Q_s + st.G));
            for (int k = 1; k < N; ++k) {
                int u = st.pi[k], v = st.pi[k + 1];
                double val = alpha * S_mat[u][v] - w_risk * 2.0e-6 * R_mat[u][v];
                ev.emplace_back(val, k);
            }
            std::sort(ev.begin(), ev.end());
            int pool = std::min((int)ev.size(), k_rm * 3);
            for (int t = 0; t < k_rm * 3 && (int)removed.size() < k_rm; ++t) {
                int pos_e = ev[rng.ri(pool)].second;
                int u = st.pi[pos_e + rng.ri(2)];
                if (rem_mark[u] != stamp) { rem_mark[u] = stamp; removed.push_back(u); }
            }
        } else if (strat == 1) {
            // Contiguous window removal
            int a = rng.rr(1, std::max(1, N - k_rm + 1));
            for (int k = a; k < a + k_rm && k <= N; ++k) {
                int u = st.pi[k]; rem_mark[u] = stamp; removed.push_back(u);
            }
        } else if (strat == 2) {
            // Smith-inversion culprits removal (nodes farthest from their Smith rank!)
            std::vector<std::pair<i64, int>> inv;
            inv.reserve(N);
            for (int k = 1; k <= N; ++k) {
                int u = st.pi[k];
                i64 d = std::abs(k - 1 - smith_rk[u]);
                inv.emplace_back(-d * (O[u] + P[u]), u);
            }
            std::sort(inv.begin(), inv.end());
            int pool = std::min(N, k_rm * 3);
            for (int t = 0; t < k_rm * 3 && (int)removed.size() < k_rm; ++t) {
                int u = inv[rng.ri(pool)].second;
                if (rem_mark[u] != stamp) { rem_mark[u] = stamp; removed.push_back(u); }
            }
        } else if (strat == 3 && !top_edges.empty()) {
            // Bridge-building removal: pick a high-value unused edge (u, v) and remove nodes near u, v
            auto [u, v] = top_edges[rng.ri(std::min(400, (int)top_edges.size()))];
            int pu = st.pos[u], pv = st.pos[v];
            if (pu > pv) std::swap(pu, pv);
            // Remove u, v and random slice around both
            for (int c : {pu, pv}) {
                int lo = std::max(1, c - k_rm / 4), hi = std::min(N, c + k_rm / 4);
                for (int k = lo; k <= hi && (int)removed.size() < k_rm; ++k) {
                    int w = st.pi[k];
                    if (rem_mark[w] != stamp) { rem_mark[w] = stamp; removed.push_back(w); }
                }
            }
        } else {
            // Pure random scatter
            for (int t = 0; t < k_rm * 3 && (int)removed.size() < k_rm; ++t) {
                int u = rng.ri(N);
                if (rem_mark[u] != stamp) { rem_mark[u] = stamp; removed.push_back(u); }
            }
        }
        if (removed.empty()) continue;

        // Build base sequence without removed nodes
        int m = 0;
        cur_pi[0] = N;
        for (int k = 1; k <= N; ++k) if (rem_mark[st.pi[k]] != stamp) cur_pi[++m] = st.pi[k];
        cur_pi[m + 1] = N;

        // Shuffle removed order (with small bias to constrained nodes first)
        std::shuffle(removed.begin(), removed.end(), [&](){ struct G{ using result_type = u64; Rng* r; static constexpr u64 min(){return 0;} static constexpr u64 max(){return ~0ULL;} u64 operator()(){return r->next();} }; return G{&rng}; }());
        std::sort(removed.begin(), removed.end(), [](int a, int b) {
            return (R[a] - L[a]) < (R[b] - L[b]);
        });
        // Randomly swap pairs so order varies
        for (int i = 0; i < (int)removed.size(); ++i) {
            int j = rng.rr(std::max(0, i - 6), std::min((int)removed.size() - 1, i + 6));
            std::swap(removed[i], removed[j]);
        }

        // Track partial cost/gain/risk incrementally during insertion
        i64 pO[MAXN + 2], pP[MAXN + 2];
        int ppos[MAXN];
        for (int i = 0; i < N; ++i) ppos[i] = -1;
        i64 g = 0, e = 0, c = 0, ctx = L0;
        pO[0] = pP[0] = 0;
        for (int k = 1; k <= m; ++k) {
            int a = cur_pi[k];
            ppos[a] = k;
            pO[k] = pO[k - 1] + O[a];
            pP[k] = pP[k - 1] + P[a];
            c += P[a] * ctx + Po[a] * O[a];
            ctx += O[a];
            if (k < m) { g += S_mat[a][cur_pi[k + 1]]; e += R_mat[a][cur_pi[k + 1]]; }
        }

        // Reinsert each removed node at best legal slot (1..m+1)
        // Compute slack bounds for shifting right by +1: for slot p, every j in [p..m] must satisfy j+1 <= R[cur_pi[j]]
        bool ok_all = true;
        double noise = (rng.ri(4) == 0) ? 0.0 : 0.0005 * rng.rd();
        // Actually sort removed topologically? No: we track unplaced deps dynamically so any node can be inserted!
        // Simple fix: insert nodes whose already-placed deps allow a valid range [lo, hi],
        // and to guarantee EVERY remaining unplaced node still has a valid slot after shifting, we only check placed constraints.
        for (int idx = 0; idx < (int)removed.size(); ++idx) {
            int u = removed[idx];
            // Wait: if we insert u right now, we need remaining unplaced nodes' L/R and DAG edges respected!
            // Easiest guaranteed-feasible check: only compute [lo, hi] against ALREADY-placed nodes (strict DAG)
            // and reject the candidate permutation at the end if any window fails (fast check!).
            int lo = std::max(1, L[u] - (int)(removed.size() - 1 - idx)), hi = std::min(m + 1, R[u]);
            // Even safer: exact bounds wrt already-placed nodes
            int p_lo = 1, p_hi = m + 1;
            for (int v = 0; v < N; ++v) if (ppos[v] >= 0) {
                if (tc_in[u].test(v)) p_lo = std::max(p_lo, ppos[v] + 1);
                if (tc_out[u].test(v)) p_hi = std::min(p_hi, ppos[v]);
            }
            lo = std::max(1, p_lo); hi = std::min(m + 1, p_hi);
            // Also ensure shifting nodes at >= p by +1 doesn't violate R (conservative: keep orig slack)
            for (int k = m; k >= lo; --k) {
                if (k + 1 > R[cur_pi[k]]) { lo = k + 1; break; }
            }
            if (lo > hi) { ok_all = false; break; }

            int best_p = -1; double best_sc = -1e30;
            i64 bdg = 0, bde = 0, bdc = 0;
            // For inserting u before cur_pi[p] (i.e. at position p in 1..m+1):
            //   O[u]*P[j] added for all j >= p
            //   P[u]*O[i] added for all i < p
            i64 totP = pP[m];
            for (int p = lo; p <= hi; ++p) {
                int prv = cur_pi[p - 1], nxt = cur_pi[p];
                i64 dg = (prv < N ? S_mat[prv][u] : 0) + (nxt < N ? S_mat[u][nxt] : 0) - ((prv < N && nxt < N) ? S_mat[prv][nxt] : 0);
                i64 de = (prv < N ? R_mat[prv][u] : 0) + (nxt < N ? R_mat[u][nxt] : 0) - ((prv < N && nxt < N) ? R_mat[prv][nxt] : 0);
                i64 dc = P[u] * (L0 + pO[p - 1]) + Po[u] * O[u] + O[u] * (totP - pP[p - 1]);
                i64 nc = c + dc;
                double sc = obj_val(g + dg, e + de, nc, w_cost, w_risk);
                if (nc > B && idx == (int)removed.size() - 1 && use_true && cur_feas) sc -= 100.0;
                else if (nc > B) sc -= 2.0 * (double)(nc - B) * invB;
                if (noise > 0) sc += (rng.rd() - 0.5) * noise;
                if (sc > best_sc) { best_sc = sc; best_p = p; bdg = dg; bde = de; bdc = dc; }
            }
            if (best_p < 0) { ok_all = false; break; }
            // Insert u at best_p
            for (int k = m; k >= best_p; --k) { cur_pi[k + 1] = cur_pi[k]; ppos[cur_pi[k + 1]] = k + 1; }
            cur_pi[best_p] = u; ppos[u] = best_p;
            ++m;
            cur_pi[m + 1] = N;
            g += bdg; e += bde; c += bdc;
            for (int k = best_p; k <= m; ++k) {
                int a = cur_pi[k];
                pO[k] = pO[k - 1] + O[a];
                pP[k] = pP[k - 1] + P[a];
            }
        }
        if (!ok_all || m != N) continue;
        // Verify full window & DAG feasibility
        bool feas = true;
        for (int k = 1; k <= N; ++k) if (k < L[cur_pi[k]] || k > R[cur_pi[k]]) { feas = false; break; }
        if (!feas) continue;
        for (auto [u, v] : orig_edges) if (ppos[u] >= ppos[v]) { feas = false; break; }
        if (!feas) continue;
        double nsc = obj_val(g, e, c, w_cost, w_risk);
        if (use_true && cur_feas && c > B) continue;
        if (nsc > cur_sc + 1e-11) {
            st.init(cur_pi);
            cur_sc = nsc;
            cur_feas = (st.C <= B);
            if (record_true && st.C <= B) record_best(st.pi, "lns_rr");
        }
    }
}

// Module 4: Feasible Path Relinking from A toward B using Drag/Shift moves
static void path_relink(const int* piA, const int* piB, double tcap, double w_cost = 1.0, double w_risk = 1.0) {
    State st; st.init(piA);
    if (st.dag_v > 0 || st.win_v > 0) return;
    static int posB[MAXN], buf[MAXN + 2];
    for (int k = 1; k <= N; ++k) posB[piB[k]] = k;
    int best_pi_mid[MAXN + 2]; double best_sc = -1e30; bool found = false;
    for (int step = 0; step < N && elapsed() < tcap; ++step) {
        // Find a node u farthest from its position in B that can be moved closer via drag move
        int best_u = -1, best_p = -1; double best_move_sc = -1e30;
        i64 bdg = 0, bde = 0, bdc = 0; int blo = 0, bhi = 0;
        for (int k = 1; k <= N; ++k) {
            int u = st.pi[k];
            if (posB[u] == k) continue;
            // Only test nodes where discrepancy >= 2 and occasionally
            if (std::abs(posB[u] - k) < 2) continue;
            int lo, hi;
            if (!st.build_drag_move(u, posB[u], buf, lo, hi)) continue;
            i64 dg, de, dc; st.eval_sub_delta(buf, lo, hi, dg, de, dc);
            double sc = obj_val(st.G + dg, st.E + de, st.C + dc, w_cost, w_risk);
            if (st.C + dc > B) sc -= 5.0 * (double)(st.C + dc - B) * invB;
            if (sc > best_move_sc) { best_move_sc = sc; best_u = u; best_p = posB[u]; bdg = dg; bde = de; bdc = dc; blo = lo; bhi = hi; }
        }
        if (best_u < 0) break;
        st.build_drag_move(best_u, best_p, buf, blo, bhi);
        st.apply_sub(buf, blo, bhi, bdg, bde, bdc);
        if (st.C <= B) {
            record_best(st.pi, "relink");
            double sc = obj_val(st.G, st.E, st.C, w_cost, w_risk);
            if (sc > best_sc && step >= 2) {
                best_sc = sc; found = true;
                std::memcpy(best_pi_mid, st.pi, sizeof(int) * (N + 2));
            }
        }
    }
    if (found && elapsed() < tcap) {
        State ms; ms.init(best_pi_mid);
        feasible_polish(ms, tcap, w_cost, w_risk, true);
    }
}

static bool load_warm(const std::string& path, int* out) {
    std::ifstream f(path);
    if (!f) return false;
    out[0] = out[N + 1] = N;
    for (int k = 1; k <= N; ++k) {
        int x; if (!(f >> x)) return false;
        out[k] = x - 1;
    }
    return true;
}

static void write_sol(const std::string& path, const int* pi) {
    std::ofstream f(path);
    for (int k = 1; k <= N; ++k) {
        if (k > 1) f << ' ';
        f << (pi[k] + 1);
    }
    f << '\n';
}

int main(int argc, char** argv) {
    T_START = std::chrono::steady_clock::now();
    double time_lim = 30.0;
    u64 seed = 1;
    std::string mode = "hybrid", warm_path, out_path;
    double w_cost = 1.0, w_risk = 1.0;

    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a == "--time" && i + 1 < argc) time_lim = std::stod(argv[++i]);
        else if (a == "--seed" && i + 1 < argc) seed = std::stoull(argv[++i]);
        else if (a == "--mode" && i + 1 < argc) mode = argv[++i];
        else if (a == "--warm" && i + 1 < argc) warm_path = argv[++i];
        else if (a == "--out" && i + 1 < argc) out_path = argv[++i];
        else if (a == "--wcost" && i + 1 < argc) w_cost = std::stod(argv[++i]);
        else if (a == "--wrisk" && i + 1 < argc) w_risk = std::stod(argv[++i]);
        else if (a == "--log") do_log = true;
    }

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (!(std::cin >> N >> L0 >> B)) return 1;
    invB = 1.0 / (double)B;
    Q_s = 0; C0 = 0;
    for (int i = 0; i < N; ++i) {
        std::string qs; std::cin >> qs >> O[i] >> P[i] >> Po[i];
        Q_i[i] = parse_milli(qs); Q_s += Q_i[i];
        C0 += P[i] * L0 + Po[i] * O[i];
    }
    U_s = Q_s + 100000LL * (N - 1);
    std::string tok;
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) { std::cin >> tok; S_mat[i][j] = parse_milli(tok); }
    for (int i = 0; i < N; ++i) for (int j = 0; j < N; ++j) { std::cin >> tok; R_mat[i][j] = parse_milli(tok); }
    std::cin >> M;
    orig_edges.resize(M);
    for (int i = 0; i < M; ++i) {
        int u, v; std::cin >> u >> v; --u; --v;
        orig_edges[i] = {u, v};
        adj_out[u].push_back(v);
        adj_in[v].push_back(u);
    }
    for (int i = 0; i < N; ++i) std::cin >> origL[i] >> origR[i];

    propagate_and_stats();
    build_candidates(w_cost, w_risk, 48);
    Rng rng(0xC0FFEE2291AULL ^ (seed * 0x9E3779B97F4A7C15ULL) ^ (u64)N);

    if (do_log) {
        std::cerr << "Instance N=" << N << " M=" << M << " ch=" << max_chain
                  << " Cs/B=" << std::fixed << std::setprecision(4) << (double)smith_cost / B
                  << " corrSR=" << std::setprecision(3) << corr_sr
                  << " symS=" << sym_s << " mode=" << mode << " tl=" << time_lim << "\n";
    }

    int init_pi[MAXN + 2];
    bool have_init = false;
    if (!warm_path.empty() && load_warm(warm_path, init_pi)) {
        have_init = record_best(init_pi, "warm");
        if (!have_init) {
            State tmp; tmp.init(init_pi);
            if (tmp.dag_v == 0 && tmp.win_v == 0) have_init = true;
        }
    }
    if (!have_init) {
        for (int m = 0; m < 3; ++m) {
            if (build_init_edf(init_pi, m, rng)) {
                State tmp; tmp.init(init_pi);
                if (tmp.C > B) reduce_cost(tmp, elapsed() + 1.0);
                if (tmp.C <= B) { record_best(tmp.pi, "edf"); std::memcpy(init_pi, tmp.pi, sizeof(int) * (N + 2)); have_init = true; break; }
            }
        }
        if (!have_init) {
            for (int t = 0; t < 20; ++t) {
                if (build_init_edf(init_pi, 1, rng)) {
                    State tmp; tmp.init(init_pi);
                    if (tmp.C > B) reduce_cost(tmp, elapsed() + 0.5);
                    if (tmp.C <= B) { record_best(tmp.pi, "edf_rnd"); std::memcpy(init_pi, tmp.pi, sizeof(int) * (N + 2)); have_init = true; break; }
                }
            }
        }
    }

    State st;
    if (have_init) st.init(init_pi);
    else {
        for (int k = 1; k <= N; ++k) init_pi[k] = topo[k - 1];
        init_pi[0] = init_pi[N + 1] = N;
        st.init(init_pi);
        st.repair_feas(rng, w_cost, w_risk);
    }

    if (mode == "frontier") {
        // Parametric sweep over (w_cost, w_risk) — prints JSON-lines to stdout for Pareto frontier analysis!
        std::vector<std::pair<double, double>> grid = {
            {0.0, 1.0}, {0.4, 1.0}, {0.75, 1.0}, {1.0, 1.0}, {1.3, 1.0}, {1.8, 1.0},
            {1.0, 0.3}, {1.0, 2.0}, {1.0, 4.0}, {0.5, 2.5}, {1.5, 0.5}
        };
        double slot = time_lim / (double)grid.size();
        for (auto [wc, wr] : grid) {
            double te = std::min(time_lim, elapsed() + slot);
            build_candidates(wc, wr, 48);
            State s2;
            s2.init(has_best ? best_pi : st.pi);
            soft_sa(s2, elapsed() + slot * 0.60, rng, wc, wr, true, 1.0, "fr_soft");
            if (s2.dag_v > 0 || s2.win_v > 0) s2.repair_feas(rng, wc, wr);
            if (s2.C > B) reduce_cost(s2, elapsed() + slot * 0.10);
            feasible_polish(s2, te, wc, wr, true);
            if (s2.dag_v == 0 && s2.win_v == 0 && s2.C <= B) {
                ld pts = compute_pts(s2.G, s2.E, s2.C);
                double q = U_s == 0 ? 1.0 : (double)(Q_s + s2.G) / (double)U_s;
                std::cout << "{\"wc\":" << wc << ",\"wr\":" << wr
                          << ",\"pts\":" << std::fixed << std::setprecision(6) << (double)pts
                          << ",\"cb\":" << (double)s2.C / B
                          << ",\"q\":" << q
                          << ",\"r\":" << (double)s2.E / (1000.0 * std::max(1, N - 1)) << "}\n";
            }
        }
    } else if (mode == "softdag") {
        // Pure soft-DAG tunneling with alternating feasible polish + LNS
        double rem = time_lim - elapsed();
        soft_sa(st, elapsed() + rem * 0.65, rng, w_cost, w_risk, true, 1.3, "soft_t1");
        if (st.C > B) reduce_cost(st, elapsed() + 1.0);
        feasible_polish(st, elapsed() + rem * 0.15, w_cost, w_risk, true);
        lns_rr(st, elapsed() + rem * 0.12, rng, w_cost, w_risk, true);
        feasible_polish(st, time_lim, w_cost, w_risk, true);
    } else if (mode == "lns") {
        while (elapsed() < time_lim) {
            if (has_best) st.init(best_pi);
            lns_rr(st, std::min(time_lim, elapsed() + 3.0), rng, w_cost, w_risk, true);
            feasible_polish(st, std::min(time_lim, elapsed() + 1.5), w_cost, w_risk, true);
        }
    } else if (mode == "drag_sa") {
        while (elapsed() < time_lim) {
            double slot = std::min(time_lim - elapsed(), std::max(3.0, time_lim * 0.35));
            soft_sa(st, elapsed() + slot * 0.72, rng, w_cost, w_risk, false, 1.0, "drag_sa");
            feasible_polish(st, elapsed() + slot * 0.28, w_cost, w_risk, true);
        }
    } else {
        // Hybrid: combine ALL distinct mechanisms with elite pool & path relinking!
        //   Phase A: Initial feasible polish + LNS (establish clean baseline)
        //   Phase B: Alternating Soft-DAG tunneling SA (with different t0 & cost/risk perturbations!) + Repair + Polish + LNS
        //   Phase C: Feasible Drag-SA (strict DAG, closure drag + arbitrary block shifts + segment swaps) + Polish
        //   Phase D: Path Relinking across diverse elites + final polish on global best
        std::vector<std::array<int, MAXN + 2>> elites;
        auto push_elite = [&](const int* pi) {
            std::array<int, MAXN + 2> arr;
            arr[0] = arr[N + 1] = N;
            std::memcpy(arr.data() + 1, pi + 1, sizeof(int) * N);
            for (auto& e : elites) {
                int diff = 0; for (int k = 1; k <= N; ++k) diff += (e[k] != arr[k]);
                if (diff < std::max(8, N / 15)) {
                    i64 g1, e1, c1, g2, e2, c2; bool ok1, ok2;
                    eval_orig(arr.data(), g1, e1, c1, ok1);
                    eval_orig(e.data(), g2, e2, c2, ok2);
                    if (ok1 && (!ok2 || compute_pts(g1, e1, c1) > compute_pts(g2, e2, c2))) e = arr;
                    return;
                }
            }
            if (elites.size() < 12) elites.push_back(arr);
        };
        if (has_best) push_elite(best_pi);

        // Phase A: Polish & LNS (~12% of time)
        feasible_polish(st, std::min(time_lim * 0.08, elapsed() + 3.0), w_cost, w_risk, true);
        lns_rr(st, std::min(time_lim * 0.14, elapsed() + 3.0), rng, w_cost, w_risk, true);
        if (has_best) push_elite(best_pi);

        // Cycle diverse epochs until time runs out
        int ep = 0;
        while (elapsed() < time_lim - 0.5) {
            ++ep;
            double rem = time_lim - elapsed();
            double slot = std::min(rem, std::max(4.0, time_lim * 0.22));
            double te = elapsed() + slot;

            // Choose starting state: best or random elite
            if (!elites.empty() && ep % 2 == 0) {
                st.init(elites[rng.ri((int)elites.size())].data());
            } else if (has_best) {
                st.init(best_pi);
            }

            if (ep % 3 == 1) {
                // Soft-DAG tunneling SA (slightly perturbed w_cost/w_risk on early epochs)
                double wc = (ep == 1) ? w_cost : (w_cost * (ep % 6 == 4 ? 0.85 : (ep % 6 == 1 ? 1.0 : 1.15)));
                double wr = (ep == 1) ? w_risk : (w_risk * (corr_sr > 0.1 ? (ep % 6 == 4 ? 1.4 : 1.0) : 1.0));
                soft_sa(st, elapsed() + slot * 0.62, rng, wc, wr, true, (ep % 2 ? 1.2 : 0.7), "h_soft");
                if (st.C > B) reduce_cost(st, elapsed() + slot * 0.06);
                feasible_polish(st, elapsed() + slot * 0.18, 1.0, 1.0, true);
                lns_rr(st, te, rng, 1.0, 1.0, true);
            } else if (ep % 3 == 2) {
                // Strict-feasible Drag-SA + LNS
                soft_sa(st, elapsed() + slot * 0.58, rng, w_cost, w_risk, false, 1.1, "h_drag");
                if (st.C > B) reduce_cost(st, elapsed() + slot * 0.06);
                feasible_polish(st, elapsed() + slot * 0.18, 1.0, 1.0, true);
                lns_rr(st, te, rng, 1.0, 1.0, true);
            } else {
                // Intensive LNS + Polish + Path Relinking
                lns_rr(st, elapsed() + slot * 0.45, rng, w_cost, w_risk, true);
                feasible_polish(st, elapsed() + slot * 0.25, 1.0, 1.0, true);
                if (elites.size() >= 2) {
                    int i = rng.ri((int)elites.size()), j = rng.ri((int)elites.size());
                    if (i != j) path_relink(elites[i].data(), elites[j].data(), te, 1.0, 1.0);
                }
            }
            if (st.dag_v == 0 && st.win_v == 0 && st.C <= B) push_elite(st.pi);
            if (has_best) push_elite(best_pi);
        }
    }

    if (has_best) {
        if (!out_path.empty()) write_sol(out_path, best_pi);
        else {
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
    } else {
        std::cerr << "NO FEASIBLE SOLUTION FOUND\n";
        return 2;
    }
    return 0;
}
