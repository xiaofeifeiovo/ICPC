#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// Independent single-threaded C++17 solver for CF 2291A
// Design: Multi-start Simulated Annealing directly on log(points) with:
//   - Exact int64 tracking of G_s, E_s, Cost (zero drift)
//   - O(1) exact Cost delta via prefix sums for Relocate, Or-opt (any len), Swap, Block-swap, 3-cycle
//   - Adaptive Lagrangian penalty allowing temporary budget infeasibility (Cost > B)
//   - Candidate-edge guided 3-opt / block moves + arbitrary-length block moves + 2-opt reversals
//   - Exact direct-edge DAG checks and fast window checks
//   - Strict-feasible VND polish after each restart

struct Rng {
    uint64_t s;
    explicit Rng(uint64_t seed = 0x9e3779b97f4a7c15ULL) : s(seed ? seed : 0x9e3779b97f4a7c15ULL) {}
    inline uint64_t next() {
        uint64_t x = s;
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        return s = x;
    }
    inline uint32_t u32(uint32_t n) { return (uint32_t)((__uint128_t)(uint32_t)next() * n >> 32); }
    inline int range(int lo, int hi) { return lo + (int)u32((uint32_t)(hi - lo + 1)); }
    inline double u01() { return (next() >> 11) * (1.0 / 9007199254740992.0); }
};

static constexpr int MAXN = 505;
static constexpr int WORDS = 8; // 8 * 64 = 512 >= 500

struct Instance {
    int N = 0;
    int64_t L0 = 0;
    int64_t B = 1;
    int64_t Q_s = 0;
    int64_t U_s = 0;
    int64_t const_cost = 0;

    vector<int64_t> O, pin, pout;
    vector<int> orig_L, orig_R;
    vector<int> L, R; // tightened 1-based windows

    // Scaled by 1000, flat N*N arrays
    vector<int32_t> S, Rm;
    // Direct DAG edges (0-based node ids)
    int M = 0;
    vector<pair<int, int>> edges;
    vector<vector<int>> out_adj, in_adj;
    // Transitive closure bitsets
    uint64_t desc[MAXN][WORDS];
    uint64_t anc[MAXN][WORDS];
    int desc_cnt[MAXN], anc_cnt[MAXN];

    bool has_dag = false;
    bool has_win = false;
    double sym_ratio = 0.0;

    // Candidate lists: top outgoing and incoming neighbors per node
    static constexpr int CAND_K = 24;
    vector<vector<int>> cand_out, cand_in;
    vector<int> smith_order;
    vector<int> smith_rank;

    inline int32_t getS(int u, int v) const { return S[u * N + v]; }
    inline int32_t getR(int u, int v) const { return Rm[u * N + v]; }

    void read_input() {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);

        if (!(cin >> N >> L0 >> B)) exit(1);
        O.resize(N);
        pin.resize(N);
        pout.resize(N);
        Q_s = 0;
        const_cost = 0;
        for (int i = 0; i < N; ++i) {
            double q;
            cin >> q >> O[i] >> pin[i] >> pout[i];
            Q_s += llround(q * 1000.0);
            const_cost += pin[i] * L0 + pout[i] * O[i];
        }
        U_s = Q_s + 100000LL * (N - 1);

        S.assign(N * N, 0);
        Rm.assign(N * N, 0);
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                double x;
                cin >> x;
                S[i * N + j] = (int32_t)llround(x * 1000.0);
            }
        }
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                double x;
                cin >> x;
                Rm[i * N + j] = (int32_t)llround(x * 1000.0);
            }
        }

        cin >> M;
        edges.resize(M);
        out_adj.assign(N, {});
        in_adj.assign(N, {});
        for (int i = 0; i < M; ++i) {
            int u, v;
            cin >> u >> v;
            --u; --v;
            edges[i] = {u, v};
            out_adj[u].push_back(v);
            in_adj[v].push_back(u);
        }
        for (int i = 0; i < N; ++i) {
            sort(out_adj[i].begin(), out_adj[i].end());
            out_adj[i].erase(unique(out_adj[i].begin(), out_adj[i].end()), out_adj[i].end());
            sort(in_adj[i].begin(), in_adj[i].end());
            in_adj[i].erase(unique(in_adj[i].begin(), in_adj[i].end()), in_adj[i].end());
        }
        has_dag = (M > 0);

        orig_L.resize(N);
        orig_R.resize(N);
        has_win = false;
        for (int i = 0; i < N; ++i) {
            cin >> orig_L[i] >> orig_R[i];
            if (orig_L[i] > 1 || orig_R[i] < N) has_win = true;
        }

        preprocess();
    }

    void preprocess() {
        // Transitive closure via topo sort
        memset(desc, 0, sizeof(desc));
        memset(anc, 0, sizeof(anc));
        vector<int> indeg(N, 0), topo;
        for (int u = 0; u < N; ++u)
            for (int v : out_adj[u]) indeg[v]++;
        topo.reserve(N);
        for (int u = 0; u < N; ++u) if (indeg[u] == 0) topo.push_back(u);
        for (size_t i = 0; i < topo.size(); ++i) {
            int u = topo[i];
            for (int v : out_adj[u]) {
                if (--indeg[v] == 0) topo.push_back(v);
            }
        }
        for (int u : topo) {
            for (int v : out_adj[u]) {
                anc[v][u >> 6] |= (1ULL << (u & 63));
                for (int w = 0; w < WORDS; ++w) anc[v][w] |= anc[u][w];
            }
        }
        for (int i = N - 1; i >= 0; --i) {
            int u = topo[i];
            for (int v : out_adj[u]) {
                desc[u][v >> 6] |= (1ULL << (v & 63));
                for (int w = 0; w < WORDS; ++w) desc[u][w] |= desc[v][w];
            }
        }
        for (int u = 0; u < N; ++u) {
            int dc = 0, ac = 0;
            for (int w = 0; w < WORDS; ++w) {
                dc += __builtin_popcountll(desc[u][w]);
                ac += __builtin_popcountll(anc[u][w]);
            }
            desc_cnt[u] = dc;
            anc_cnt[u] = ac;
        }

        // Tighten windows
        L = orig_L;
        R = orig_R;
        for (int u = 0; u < N; ++u) {
            L[u] = max(L[u], 1 + anc_cnt[u]);
            R[u] = min(R[u], N - desc_cnt[u]);
        }
        bool changed = true;
        while (changed) {
            changed = false;
            for (int u = 0; u < N; ++u) {
                for (int v : out_adj[u]) {
                    if (L[v] < L[u] + 1) { L[v] = L[u] + 1; changed = true; }
                    if (R[u] > R[v] - 1) { R[u] = R[v] - 1; changed = true; }
                }
            }
        }

        // Smith ratio order: O[i]/pin[i] ascending
        smith_order.resize(N);
        iota(smith_order.begin(), smith_order.end(), 0);
        stable_sort(smith_order.begin(), smith_order.end(), [&](int a, int b) {
            return O[a] * pin[b] < O[b] * pin[a];
        });
        smith_rank.resize(N);
        for (int i = 0; i < N; ++i) smith_rank[smith_order[i]] = i;

        // Symmetry ratio of S
        double diff_sum = 0.0, mag_sum = 0.0;
        for (int i = 0; i < N; ++i) {
            for (int j = i + 1; j < N; ++j) {
                double a = S[i * N + j], b = S[j * N + i];
                diff_sum += fabs(a - b);
                mag_sum += a + b;
            }
        }
        sym_ratio = (mag_sum > 1e-9) ? max(0.0, 1.0 - diff_sum / mag_sum) : 0.0;

        // Build candidate lists (union of pure S-R and Smith-rank-compatible S-R)
        cand_out.assign(N, {});
        cand_in.assign(N, {});
        double avg_G_scale = max(1.0, (double)Q_s + 50000.0 * max(1, N - 1));
        double risk_w = 2e-6 * avg_G_scale; // approx gain-units per risk-unit (scaled)
        double smith_pen = 50000.0 / max(1, N);
        for (int u = 0; u < N; ++u) {
            vector<pair<double, int>> s1, s2;
            s1.reserve(N);
            s2.reserve(N);
            for (int v = 0; v < N; ++v) {
                if (u == v) continue;
                if (has_dag && ((anc[u][v >> 6] >> (v & 63)) & 1ULL)) continue;
                if (L[u] >= R[v]) continue; // u cannot precede v
                double sc = (double)getS(u, v) - risk_w * (double)getR(u, v);
                s1.push_back({sc, v});
                double sc2 = sc - smith_pen * fabs((double)(smith_rank[u] - smith_rank[v]));
                s2.push_back({sc2, v});
            }
            int k1 = min((int)s1.size(), 16);
            int k2 = min((int)s2.size(), 12);
            if (k1 > 0) {
                partial_sort(s1.begin(), s1.begin() + k1, s1.end(),
                             [](const pair<double, int>& a, const pair<double, int>& b) {
                                 return a.first > b.first;
                             });
                for (int i = 0; i < k1; ++i) cand_out[u].push_back(s1[i].second);
            }
            if (k2 > 0) {
                partial_sort(s2.begin(), s2.begin() + k2, s2.end(),
                             [](const pair<double, int>& a, const pair<double, int>& b) {
                                 return a.first > b.first;
                             });
                for (int i = 0; i < k2; ++i) {
                    int v = s2[i].second;
                    if (find(cand_out[u].begin(), cand_out[u].end(), v) == cand_out[u].end())
                        cand_out[u].push_back(v);
                }
            }
        }
        for (int v = 0; v < N; ++v) {
            vector<pair<double, int>> scored;
            scored.reserve(N);
            for (int u = 0; u < N; ++u) {
                if (u == v) continue;
                if (has_dag && ((anc[u][v >> 6] >> (v & 63)) & 1ULL)) continue;
                if (L[u] >= R[v]) continue;
                double sc = (double)getS(u, v) - risk_w * (double)getR(u, v);
                scored.push_back({sc, u});
            }
            int k = min((int)scored.size(), CAND_K);
            if (k > 0) {
                partial_sort(scored.begin(), scored.begin() + k, scored.end(),
                             [](const pair<double, int>& a, const pair<double, int>& b) {
                                 return a.first > b.first;
                             });
                cand_in[v].reserve(k);
                for (int i = 0; i < k; ++i) cand_in[v].push_back(scored[i].second);
            }
        }
    }

    // Exact verification against original constraints and exact points
    bool verify_and_score(const vector<int>& pi, double& out_pts, int64_t& out_cost, int64_t& out_G, int64_t& out_E) const {
        if ((int)pi.size() != N + 1) return false;
        vector<int> pos(N, 0);
        for (int k = 1; k <= N; ++k) {
            int u = pi[k];
            if (u < 0 || u >= N || pos[u] != 0) return false;
            if (k < orig_L[u] || k > orig_R[u]) return false;
            pos[u] = k;
        }
        for (auto [u, v] : edges) {
            if (pos[u] >= pos[v]) return false;
        }
        int64_t ctx = L0, cost = 0, G = 0, E = 0;
        for (int k = 1; k <= N; ++k) {
            int u = pi[k];
            cost += pin[u] * ctx + pout[u] * O[u];
            ctx += O[u];
            if (k < N) {
                G += getS(u, pi[k + 1]);
                E += getR(u, pi[k + 1]);
            }
        }
        out_cost = cost;
        out_G = G;
        out_E = E;
        if (cost > B) return false;
        long double qual = (U_s == 0) ? 1.0L : (long double)(Q_s + G) / (long double)U_s;
        out_pts = (double)(100.0L * qual * expl(-(long double)cost / (long double)B) * expl(-2e-6L * (long double)E));
        return true;
    }
};

struct State {
    const Instance* inst = nullptr;
    int N = 0;
    vector<int> pi;       // 1..N (0-based node ids)
    vector<int> pos;      // 0..N-1 -> 1..N
    vector<int64_t> P_O;  // prefix sum of O[pi[1..k]]
    vector<int64_t> P_P;  // prefix sum of pin[pi[1..k]]
    int64_t G = 0;
    int64_t E = 0;
    int64_t Cost = 0;

    void init(const Instance& I, const vector<int>& order_1based) {
        inst = &I;
        N = I.N;
        pi = order_1based;
        pos.assign(N, 0);
        P_O.assign(N + 1, 0);
        P_P.assign(N + 1, 0);
        recompute_all();
    }

    void recompute_all() {
        G = 0;
        E = 0;
        int64_t ctx = inst->L0;
        Cost = 0;
        P_O[0] = 0;
        P_P[0] = 0;
        for (int k = 1; k <= N; ++k) {
            int u = pi[k];
            pos[u] = k;
            P_O[k] = P_O[k - 1] + inst->O[u];
            P_P[k] = P_P[k - 1] + inst->pin[u];
            Cost += inst->pin[u] * ctx + inst->pout[u] * inst->O[u];
            ctx += inst->O[u];
            if (k < N) {
                G += inst->getS(u, pi[k + 1]);
                E += inst->getR(u, pi[k + 1]);
            }
        }
    }

    inline void update_prefix(int lo, int hi) {
        for (int k = lo; k <= hi; ++k) {
            int u = pi[k];
            pos[u] = k;
            P_O[k] = P_O[k - 1] + inst->O[u];
            P_P[k] = P_P[k - 1] + inst->pin[u];
        }
    }

    inline double log_obj(int64_t g, int64_t e, int64_t c, double pen) const {
        double val = log((double)max<int64_t>(1, inst->Q_s + g))
                     - (double)c / (double)inst->B
                     - 2e-6 * (double)e;
        if (c > inst->B) {
            val -= pen * (double)(c - inst->B) / (double)inst->B;
        }
        return val;
    }

    inline double true_log_obj() const {
        return log((double)max<int64_t>(1, inst->Q_s + G))
               - (double)Cost / (double)inst->B
               - 2e-6 * (double)E;
    }

    // Check if swapping adjacent blocks A=[a..b] and B=[b+1..c] -> B, A is window+DAG valid
    inline bool can_swap_adj_blocks(int a, int b, int c) const {
        int lenA = b - a + 1;
        int lenB = c - b;
        if (inst->has_win) {
            for (int k = a; k <= b; ++k) {
                if (k + lenB > inst->R[pi[k]]) return false;
            }
            for (int k = b + 1; k <= c; ++k) {
                if (k - lenA < inst->L[pi[k]]) return false;
            }
        }
        if (inst->has_dag) {
            if (lenA <= lenB) {
                for (int k = a; k <= b; ++k) {
                    for (int v : inst->out_adj[pi[k]]) {
                        int pv = pos[v];
                        if (pv > b && pv <= c) return false;
                    }
                }
            } else {
                for (int k = b + 1; k <= c; ++k) {
                    for (int u : inst->in_adj[pi[k]]) {
                        int pu = pos[u];
                        if (pu >= a && pu <= b) return false;
                    }
                }
            }
        }
        return true;
    }

    // Exact delta for swapping adjacent blocks A=[a..b] and B=[b+1..c] -> B, A
    inline void delta_swap_adj_blocks(int a, int b, int c, int64_t& dG, int64_t& dE, int64_t& dC) const {
        int64_t OA = P_O[b] - P_O[a - 1];
        int64_t PA = P_P[b] - P_P[a - 1];
        int64_t OB = P_O[c] - P_O[b];
        int64_t PB = P_P[c] - P_P[b];
        dC = OB * PA - OA * PB;

        int u_a = pi[a], u_b = pi[b], u_b1 = pi[b + 1], u_c = pi[c];
        int64_t remG = inst->getS(u_b, u_b1);
        int64_t addG = inst->getS(u_c, u_a);
        int64_t remE = inst->getR(u_b, u_b1);
        int64_t addE = inst->getR(u_c, u_a);
        if (a > 1) {
            int prev = pi[a - 1];
            remG += inst->getS(prev, u_a);
            addG += inst->getS(prev, u_b1);
            remE += inst->getR(prev, u_a);
            addE += inst->getR(prev, u_b1);
        }
        if (c < N) {
            int nxt = pi[c + 1];
            remG += inst->getS(u_c, nxt);
            addG += inst->getS(u_b, nxt);
            remE += inst->getR(u_c, nxt);
            addE += inst->getR(u_b, nxt);
        }
        dG = addG - remG;
        dE = addE - remE;
    }

    inline void apply_swap_adj_blocks(int a, int b, int c, int64_t dG, int64_t dE, int64_t dC) {
        rotate(pi.begin() + a, pi.begin() + b + 1, pi.begin() + c + 1);
        update_prefix(a, c);
        G += dG;
        E += dE;
        Cost += dC;
    }

    // Check if swapping single elements at i < j is window+DAG valid
    inline bool can_swap(int i, int j) const {
        int u = pi[i], v = pi[j];
        if (inst->has_win) {
            if (j < inst->L[u] || j > inst->R[u]) return false;
            if (i < inst->L[v] || i > inst->R[v]) return false;
        }
        if (inst->has_dag) {
            for (int w : inst->out_adj[u]) {
                if (pos[w] <= j) return false;
            }
            for (int w : inst->in_adj[v]) {
                if (pos[w] >= i) return false;
            }
        }
        return true;
    }

    // Exact delta for Swap(i, j), i < j
    inline void delta_swap(int i, int j, int64_t& dG, int64_t& dE, int64_t& dC) const {
        int u = pi[i], v = pi[j];
        int64_t SO = P_O[j - 1] - P_O[i];
        int64_t SP = P_P[j - 1] - P_P[i];
        dC = (inst->O[v] - inst->O[u]) * SP
             + (inst->pin[u] - inst->pin[v]) * SO
             + inst->O[v] * inst->pin[u] - inst->O[u] * inst->pin[v];

        int64_t remG = 0, addG = 0, remE = 0, addE = 0;
        if (j == i + 1) {
            remG += inst->getS(u, v); addG += inst->getS(v, u);
            remE += inst->getR(u, v); addE += inst->getR(v, u);
            if (i > 1) {
                int p = pi[i - 1];
                remG += inst->getS(p, u); addG += inst->getS(p, v);
                remE += inst->getR(p, u); addE += inst->getR(p, v);
            }
            if (j < N) {
                int q = pi[j + 1];
                remG += inst->getS(v, q); addG += inst->getS(u, q);
                remE += inst->getR(v, q); addE += inst->getR(u, q);
            }
        } else {
            if (i > 1) {
                int p = pi[i - 1];
                remG += inst->getS(p, u); addG += inst->getS(p, v);
                remE += inst->getR(p, u); addE += inst->getR(p, v);
            }
            int r1 = pi[i + 1];
            remG += inst->getS(u, r1); addG += inst->getS(v, r1);
            remE += inst->getR(u, r1); addE += inst->getR(v, r1);

            int l2 = pi[j - 1];
            remG += inst->getS(l2, v); addG += inst->getS(l2, u);
            remE += inst->getR(l2, v); addE += inst->getR(l2, u);

            if (j < N) {
                int q = pi[j + 1];
                remG += inst->getS(v, q); addG += inst->getS(u, q);
                remE += inst->getR(v, q); addE += inst->getR(u, q);
            }
        }
        dG = addG - remG;
        dE = addE - remE;
    }

    inline void apply_swap(int i, int j, int64_t dG, int64_t dE, int64_t dC) {
        swap(pi[i], pi[j]);
        update_prefix(i, j);
        G += dG;
        E += dE;
        Cost += dC;
    }

    // Equal-length 2-block swap: A=[a..a+L-1], B=[b..b+L-1], a+L <= b (non-overlapping, if a+L==b it's adj)
    inline bool can_swap_eq_blocks(int a, int b, int len) const {
        int a2 = a + len - 1, b2 = b + len - 1;
        int shift = b - a;
        if (inst->has_win) {
            for (int k = a; k <= a2; ++k) {
                if (k + shift > inst->R[pi[k]]) return false;
            }
            for (int k = b; k <= b2; ++k) {
                if (k - shift < inst->L[pi[k]]) return false;
            }
        }
        if (inst->has_dag) {
            // A moves to [b..b2], M=[a2+1..b-1] stays, B moves to [a..a2].
            // Need: no edge from A to M u B, and no edge from M to B.
            for (int k = a; k <= a2; ++k) {
                for (int v : inst->out_adj[pi[k]]) {
                    int pv = pos[v];
                    if (pv > a2 && pv <= b2) return false;
                }
            }
            for (int k = b; k <= b2; ++k) {
                for (int u : inst->in_adj[pi[k]]) {
                    int pu = pos[u];
                    if (pu >= a && pu < b) return false;
                }
            }
        }
        return true;
    }

    inline void delta_swap_eq_blocks(int a, int b, int len, int64_t& dG, int64_t& dE, int64_t& dC) const {
        int a2 = a + len - 1, b2 = b + len - 1;
        if (a2 + 1 == b) {
            delta_swap_adj_blocks(a, a2, b2, dG, dE, dC);
            return;
        }
        int64_t OA = P_O[a2] - P_O[a - 1], PA = P_P[a2] - P_P[a - 1];
        int64_t OM = P_O[b - 1] - P_O[a2], PM = P_P[b - 1] - P_P[a2];
        int64_t OB = P_O[b2] - P_O[b - 1], PB = P_P[b2] - P_P[b - 1];
        dC = (OB - OA) * PM + (PA - PB) * OM + OB * PA - OA * PB;

        int64_t remG = 0, addG = 0, remE = 0, addE = 0;
        if (a > 1) {
            int p = pi[a - 1];
            remG += inst->getS(p, pi[a]); addG += inst->getS(p, pi[b]);
            remE += inst->getR(p, pi[a]); addE += inst->getR(p, pi[b]);
        }
        remG += inst->getS(pi[a2], pi[a2 + 1]); addG += inst->getS(pi[b2], pi[a2 + 1]);
        remE += inst->getR(pi[a2], pi[a2 + 1]); addE += inst->getR(pi[b2], pi[a2 + 1]);

        remG += inst->getS(pi[b - 1], pi[b]); addG += inst->getS(pi[b - 1], pi[a]);
        remE += inst->getR(pi[b - 1], pi[b]); addE += inst->getR(pi[b - 1], pi[a]);

        if (b2 < N) {
            int q = pi[b2 + 1];
            remG += inst->getS(pi[b2], q); addG += inst->getS(pi[a2], q);
            remE += inst->getR(pi[b2], q); addE += inst->getR(pi[a2], q);
        }
        dG = addG - remG;
        dE = addE - remE;
    }

    inline void apply_swap_eq_blocks(int a, int b, int len, int64_t dG, int64_t dE, int64_t dC) {
        for (int t = 0; t < len; ++t) swap(pi[a + t], pi[b + t]);
        update_prefix(a, b + len - 1);
        G += dG;
        E += dE;
        Cost += dC;
    }

    // 2-opt segment reversal of [a..b]
    inline bool can_reverse(int a, int b) const {
        if (inst->has_win) {
            for (int k = a; k <= b; ++k) {
                int nk = a + b - k;
                if (nk < inst->L[pi[k]] || nk > inst->R[pi[k]]) return false;
            }
        }
        if (inst->has_dag) {
            for (int k = a; k < b; ++k) {
                for (int v : inst->out_adj[pi[k]]) {
                    int pv = pos[v];
                    if (pv > k && pv <= b) return false;
                }
            }
        }
        return true;
    }

    inline void delta_reverse(int a, int b, int64_t& dG, int64_t& dE, int64_t& dC) const {
        int64_t remG = 0, addG = 0, remE = 0, addE = 0;
        if (a > 1) {
            remG += inst->getS(pi[a - 1], pi[a]); addG += inst->getS(pi[a - 1], pi[b]);
            remE += inst->getR(pi[a - 1], pi[a]); addE += inst->getR(pi[a - 1], pi[b]);
        }
        if (b < N) {
            remG += inst->getS(pi[b], pi[b + 1]); addG += inst->getS(pi[a], pi[b + 1]);
            remE += inst->getR(pi[b], pi[b + 1]); addE += inst->getR(pi[a], pi[b + 1]);
        }
        for (int k = a; k < b; ++k) {
            remG += inst->getS(pi[k], pi[k + 1]);
            addG += inst->getS(pi[k + 1], pi[k]);
            remE += inst->getR(pi[k], pi[k + 1]);
            addE += inst->getR(pi[k + 1], pi[k]);
        }
        dG = addG - remG;
        dE = addE - remE;

        // Cost delta: pairs inside [a..b] flip
        int64_t old_in = 0, new_in = 0;
        int64_t prefO = 0;
        for (int k = a; k <= b; ++k) {
            old_in += prefO * inst->pin[pi[k]];
            prefO += inst->O[pi[k]];
        }
        prefO = 0;
        for (int k = b; k >= a; --k) {
            new_in += prefO * inst->pin[pi[k]];
            prefO += inst->O[pi[k]];
        }
        dC = new_in - old_in;
    }

    inline void apply_reverse(int a, int b, int64_t dG, int64_t dE, int64_t dC) {
        reverse(pi.begin() + a, pi.begin() + b + 1);
        update_prefix(a, b);
        G += dG;
        E += dE;
        Cost += dC;
    }
};

// Construct a DAG+window feasible permutation using EDF + Hall tight-deadline check
// Mode: 0 = Smith-ratio, 1 = Gain-Risk greedy, 2 = Balanced, 3 = Random, 4 = Pure EDF
bool construct_edf(const Instance& I, int mode, Rng& rng, vector<int>& out_pi) {
    int N = I.N;
    out_pi.assign(N + 1, -1);
    vector<int> indeg(N, 0);
    for (int u = 0; u < N; ++u)
        for (int v : I.out_adj[u]) indeg[v]++;

    vector<char> used(N, 0);
    vector<int> r_cnt(N + 2, 0);
    for (int u = 0; u < N; ++u) r_cnt[I.R[u]]++;

    double risk_w = 2e-6 * max(1.0, (double)I.Q_s + 50000.0 * max(1, N - 1));
    double smith_w = (mode == 2) ? rng.u01() * 80000.0 : 0.0;

    for (int k = 1; k <= N; ++k) {
        // Find tightest deadline d* >= k such that sum_{r<=d*} unplaced == d* - k + 1
        int d_star = N;
        if (I.has_win) {
            int acc = 0;
            for (int d = k; d <= N; ++d) {
                acc += r_cnt[d];
                if (acc >= d - k + 1) {
                    d_star = d;
                    break;
                }
            }
        }

        int best_u = -1;
        double best_sc = -1e100;
        int best_r = N + 1;
        int prev_u = (k > 1) ? out_pi[k - 1] : -1;

        for (int u = 0; u < N; ++u) {
            if (used[u] || indeg[u] != 0) continue;
            if (I.L[u] > k || I.R[u] > d_star) continue;

            if (mode == 4) {
                // Pure EDF, tie-break by Smith
                if (I.R[u] < best_r || (I.R[u] == best_r && I.smith_rank[u] < I.smith_rank[best_u])) {
                    best_r = I.R[u];
                    best_u = u;
                }
            } else {
                double sc = 0.0;
                if (mode == 0) {
                    sc = -(double)I.smith_rank[u];
                } else if (mode == 1) {
                    if (prev_u >= 0) sc = (double)I.getS(prev_u, u) - risk_w * (double)I.getR(prev_u, u);
                    else sc = -0.1 * I.smith_rank[u];
                    sc += (rng.u01() - 0.5) * 5000.0;
                } else if (mode == 2) {
                    if (prev_u >= 0) sc = (double)I.getS(prev_u, u) - risk_w * (double)I.getR(prev_u, u);
                    sc -= smith_w * ((double)I.smith_rank[u] / max(1, N));
                    sc += (rng.u01() - 0.5) * 2000.0;
                } else {
                    sc = rng.u01();
                }
                if (best_u == -1 || sc > best_sc) {
                    best_sc = sc;
                    best_u = u;
                }
            }
        }

        if (best_u == -1) return false;
        out_pi[k] = best_u;
        used[best_u] = 1;
        r_cnt[I.R[best_u]]--;
        for (int v : I.out_adj[best_u]) indeg[v]--;
    }
    return true;
}

// Fast Cost minimization to ensure Cost <= B (or find near-minimal Cost)
void minimize_cost(State& st, double max_sec, Rng& rng, bool stop_when_feasible) {
    auto t0 = chrono::steady_clock::now();
    int N = st.N;
    if (N <= 1) return;
    if (stop_when_feasible && st.Cost <= st.inst->B) return;

    // 1) Greedy pass of swaps & block moves reducing Cost
    for (int pass = 0; pass < 3; ++pass) {
        bool imp = false;
        for (int i = 1; i <= N; ++i) {
            for (int len = 1; len <= 4 && i + len - 1 <= N; ++len) {
                // try shifting right
                int b = i + len - 1;
                int64_t best_dC = 0;
                int best_c = -1;
                for (int c = b + 1; c <= N; ++c) {
                    if (!st.can_swap_adj_blocks(i, b, c)) break;
                    int64_t dG, dE, dC;
                    st.delta_swap_adj_blocks(i, b, c, dG, dE, dC);
                    if (dC < best_dC) { best_dC = dC; best_c = c; }
                }
                if (best_c != -1) {
                    int64_t dG, dE, dC;
                    st.delta_swap_adj_blocks(i, b, best_c, dG, dE, dC);
                    st.apply_swap_adj_blocks(i, b, best_c, dG, dE, dC);
                    imp = true;
                    if (stop_when_feasible && st.Cost <= st.inst->B) return;
                }
            }
        }
        if (!imp) break;
    }
    if (stop_when_feasible && st.Cost <= st.inst->B) return;

    // 2) Short SA on Cost with arbitrary block moves + swaps
    double T0 = max(1.0, (double)st.inst->B * 0.01);
    double Tf = max(1.0, (double)st.inst->B * 1e-6);
    int64_t best_cost = st.Cost;
    vector<int> best_pi = st.pi;

    for (int iter = 0; ; ++iter) {
        if ((iter & 2047) == 0) {
            double el = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
            if (el >= max_sec) break;
        }
        double prog = min(1.0, chrono::duration<double>(chrono::steady_clock::now() - t0).count() / max_sec);
        double T = T0 * pow(Tf / T0, prog);

        int mv = rng.u32(100);
        if (mv < 75) {
            int a = rng.range(1, N - 1);
            int c = rng.range(a + 1, N);
            int b = rng.range(a, c - 1);
            if (!st.can_swap_adj_blocks(a, b, c)) continue;
            int64_t dG, dE, dC;
            st.delta_swap_adj_blocks(a, b, c, dG, dE, dC);
            if (dC <= 0 || rng.u01() < exp(-(double)dC / T)) {
                st.apply_swap_adj_blocks(a, b, c, dG, dE, dC);
                if (st.Cost < best_cost) {
                    best_cost = st.Cost;
                    best_pi = st.pi;
                    if (stop_when_feasible && best_cost <= st.inst->B) return;
                }
            }
        } else {
            int i = rng.range(1, N - 1);
            int j = rng.range(i + 1, N);
            if (!st.can_swap(i, j)) continue;
            int64_t dG, dE, dC;
            st.delta_swap(i, j, dG, dE, dC);
            if (dC <= 0 || rng.u01() < exp(-(double)dC / T)) {
                st.apply_swap(i, j, dG, dE, dC);
                if (st.Cost < best_cost) {
                    best_cost = st.Cost;
                    best_pi = st.pi;
                    if (stop_when_feasible && best_cost <= st.inst->B) return;
                }
            }
        }
    }
    if (best_cost < st.Cost) {
        st.init(*st.inst, best_pi);
    }
}

// Strict-feasible VND polish (Or-opt len 1..8, Swap, Candidate-guided block move)
void vnd_polish(State& st, double max_sec) {
    auto t0 = chrono::steady_clock::now();
    int N = st.N;
    if (N <= 1 || st.Cost > st.inst->B) return;

    auto time_up = [&]() {
        return chrono::duration<double>(chrono::steady_clock::now() - t0).count() >= max_sec;
    };

    double cur_obj = st.true_log_obj();
    for (int round = 0; round < 30 && !time_up(); ++round) {
        bool improved = false;

        // 1) Or-opt len 1..6
        for (int len = 1; len <= 6 && !time_up(); ++len) {
            for (int a = 1; a + len - 1 <= N; ++a) {
                int b = a + len - 1;
                // shift right
                for (int c = b + 1; c <= N; ++c) {
                    if (!st.can_swap_adj_blocks(a, b, c)) {
                        // Note: for window/DAG, if a..b can't cross c, larger c also fails for DAG/window!
                        break;
                    }
                    int64_t dG, dE, dC;
                    st.delta_swap_adj_blocks(a, b, c, dG, dE, dC);
                    if (st.Cost + dC > st.inst->B) continue;
                    double nobj = st.log_obj(st.G + dG, st.E + dE, st.Cost + dC, 0.0);
                    if (nobj > cur_obj + 1e-12) {
                        st.apply_swap_adj_blocks(a, b, c, dG, dE, dC);
                        cur_obj = nobj;
                        improved = true;
                        break;
                    }
                }
                if (time_up()) break;
                // shift left (A = [c..a-1], B = [a..b] -> B, A)
                for (int c = a - 1; c >= 1; --c) {
                    if (!st.can_swap_adj_blocks(c, a - 1, b)) break;
                    int64_t dG, dE, dC;
                    st.delta_swap_adj_blocks(c, a - 1, b, dG, dE, dC);
                    if (st.Cost + dC > st.inst->B) continue;
                    double nobj = st.log_obj(st.G + dG, st.E + dE, st.Cost + dC, 0.0);
                    if (nobj > cur_obj + 1e-12) {
                        st.apply_swap_adj_blocks(c, a - 1, b, dG, dE, dC);
                        cur_obj = nobj;
                        improved = true;
                        break;
                    }
                }
            }
        }

        // 2) All feasible swaps
        for (int i = 1; i < N && !time_up(); ++i) {
            for (int j = i + 1; j <= N; ++j) {
                if (!st.can_swap(i, j)) continue;
                int64_t dG, dE, dC;
                st.delta_swap(i, j, dG, dE, dC);
                if (st.Cost + dC > st.inst->B) continue;
                double nobj = st.log_obj(st.G + dG, st.E + dE, st.Cost + dC, 0.0);
                if (nobj > cur_obj + 1e-12) {
                    st.apply_swap(i, j, dG, dE, dC);
                    cur_obj = nobj;
                    improved = true;
                }
            }
        }

        // 3) Candidate-guided arbitrary-length block moves (non-reversing 3-opt)
        for (int a = 1; a <= N && !time_up(); ++a) {
            int u = st.pi[a];
            for (int v : st.inst->cand_out[u]) {
                int b = st.pos[v];
                if (b == a + 1) continue;
                if (b > a + 1) {
                    // Move [b..c] right after a: swap adj blocks [a+1..b-1] and [b..c]
                    for (int c = b; c <= N; ++c) {
                        if (!st.can_swap_adj_blocks(a + 1, b - 1, c)) break;
                        int64_t dG, dE, dC;
                        st.delta_swap_adj_blocks(a + 1, b - 1, c, dG, dE, dC);
                        if (st.Cost + dC > st.inst->B) continue;
                        double nobj = st.log_obj(st.G + dG, st.E + dE, st.Cost + dC, 0.0);
                        if (nobj > cur_obj + 1e-12) {
                            st.apply_swap_adj_blocks(a + 1, b - 1, c, dG, dE, dC);
                            cur_obj = nobj;
                            improved = true;
                            break;
                        }
                    }
                    if (st.pos[u] != a) break;
                    // Move [d..a] right before b: swap adj blocks [d..a] and [a+1..b-1]
                    for (int d = a; d >= 1; --d) {
                        if (!st.can_swap_adj_blocks(d, a, b - 1)) break;
                        int64_t dG, dE, dC;
                        st.delta_swap_adj_blocks(d, a, b - 1, dG, dE, dC);
                        if (st.Cost + dC > st.inst->B) continue;
                        double nobj = st.log_obj(st.G + dG, st.E + dE, st.Cost + dC, 0.0);
                        if (nobj > cur_obj + 1e-12) {
                            st.apply_swap_adj_blocks(d, a, b - 1, dG, dE, dC);
                            cur_obj = nobj;
                            improved = true;
                            break;
                        }
                    }
                } else if (b < a) {
                    // v is before u: move [b..a-1] after a (puts v after a? no, moves [b..a-1] after a, so u is at b, v is at b+1!)
                    // Wait: [b..a-1] and [a..c] -> [a..c], [b..a-1]: then u is at b, and pi[c] is followed by v!
                    // To put u->v: move [d..b-1]? No, move [b..c] after a where c < a:
                    // swap adj blocks [b..c] and [c+1..a] -> [c+1..a], [b..c], which creates edge pi[a] -> pi[b] = u -> v!
                    for (int c = b; c < a; ++c) {
                        if (!st.can_swap_adj_blocks(b, c, a)) break;
                        int64_t dG, dE, dC;
                        st.delta_swap_adj_blocks(b, c, a, dG, dE, dC);
                        if (st.Cost + dC > st.inst->B) continue;
                        double nobj = st.log_obj(st.G + dG, st.E + dE, st.Cost + dC, 0.0);
                        if (nobj > cur_obj + 1e-12) {
                            st.apply_swap_adj_blocks(b, c, a, dG, dE, dC);
                            cur_obj = nobj;
                            improved = true;
                            break;
                        }
                    }
                }
                if (st.pos[u] != a) break;
            }
        }

        if (!improved) break;
    }
}

struct BestSolution {
    bool valid = false;
    double best_log = -1e100;
    vector<int> pi;

    void try_update(const State& st) {
        if (st.Cost > st.inst->B) return;
        double val = st.true_log_obj();
        if (!valid || val > best_log + 1e-15) {
            valid = true;
            best_log = val;
            pi = st.pi;
        }
    }
};

// Auto-calibrate typical local move delta magnitude
double calibrate_delta(const State& st, Rng& rng) {
    int N = st.N;
    if (N <= 2) return 0.01;
    vector<double> ds;
    ds.reserve(500);
    double cur = st.log_obj(st.G, st.E, st.Cost, 2.0);
    int max_sp = min(N - 1, max(4, min(20, N / 10)));
    for (int t = 0; t < 4000 && (int)ds.size() < 400; ++t) {
        if (t & 1) {
            int i = rng.range(1, N - 1);
            int j = i + rng.range(1, min(max_sp, N - i));
            if (!st.can_swap(i, j)) continue;
            int64_t dG, dE, dC;
            st.delta_swap(i, j, dG, dE, dC);
            double nxt = st.log_obj(st.G + dG, st.E + dE, st.Cost + dC, 2.0);
            double d = fabs(nxt - cur);
            if (d > 1e-12) ds.push_back(d);
        } else {
            int a = rng.range(1, N - 1);
            int c = a + rng.range(1, min(max_sp, N - a));
            int b = rng.range(a, c - 1);
            if (!st.can_swap_adj_blocks(a, b, c)) continue;
            int64_t dG, dE, dC;
            st.delta_swap_adj_blocks(a, b, c, dG, dE, dC);
            double nxt = st.log_obj(st.G + dG, st.E + dE, st.Cost + dC, 2.0);
            double d = fabs(nxt - cur);
            if (d > 1e-12) ds.push_back(d);
        }
    }
    if (ds.empty()) return 0.01;
    nth_element(ds.begin(), ds.begin() + ds.size() / 2, ds.end());
    return max(1e-5, ds[ds.size() / 2]);
}

// Main Simulated Annealing engine with adaptive budget penalty
void run_sa(State& st, BestSolution& best, double duration_sec, double temp_scale, bool allow_soft_budget, Rng& rng) {
    int N = st.N;
    if (N <= 1) {
        best.try_update(st);
        return;
    }

    auto t0 = chrono::steady_clock::now();
    double med_d = calibrate_delta(st, rng);
    double T0 = max(1e-4, 2.5 * med_d * temp_scale);
    double Tf = max(1e-7, 0.001 * med_d);
    if (T0 <= Tf * 2.0) T0 = Tf * 100.0;

    // Adaptive budget penalty
    double pen = allow_soft_budget ? 5.0 : 1e9;
    double cur_obj = st.log_obj(st.G, st.E, st.Cost, pen);
    const double invB = 1.0 / (double)st.inst->B;
    const int64_t B = st.inst->B;

    best.try_update(st);

    int num_anchors = 0;
    if (st.inst->has_win) {
        for (int u = 0; u < N; ++u) if (st.inst->L[u] == st.inst->R[u]) num_anchors++;
    }
    bool anchor_heavy = (num_anchors >= max(3, N / 25));

    int rev_weight = (st.inst->sym_ratio > 0.35) ? 8 : 2;
    int win_infeas = 0;
    int win_total = 0;
    int win_near = 0;

    double T = T0;
    double invT = 1.0 / T;
    double prog = 0.0;
    uint64_t iters = 0;

    // Fast exact accept test: uses O(1) upper bound log(1+x)<=x to reject before log/exp & before DAG/win checks
    auto fast_pass = [&](int64_t dG, int64_t dE, int64_t dC, double& out_nobj) -> bool {
        int64_t nC = st.Cost + dC;
        if (!allow_soft_budget && nC > B) return false;
        double invQG = 1.0 / (double)max<int64_t>(1, st.inst->Q_s + st.G);
        double cur_pen = (st.Cost > B) ? pen * (double)(st.Cost - B) * invB : 0.0;
        double new_pen = (nC > B) ? pen * (double)(nC - B) * invB : 0.0;
        double ub_diff = (double)dG * invQG - (double)dC * invB - 2e-6 * (double)dE - (new_pen - cur_pen);
        if (ub_diff < -13.0 * T) return false;
        out_nobj = st.log_obj(st.G + dG, st.E + dE, nC, pen);
        double diff = out_nobj - cur_obj;
        if (diff >= 0.0) return true;
        if (diff < -13.0 * T) return false;
        return rng.u01() < exp(diff * invT);
    };

    while (true) {
        if ((iters & 4095) == 0) {
            double el = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
            if (el >= duration_sec) break;
            prog = el / duration_sec;
            T = T0 * pow(Tf / T0, prog);
            invT = 1.0 / T;

            // Adaptive budget penalty update
            if (allow_soft_budget && win_total > 0) {
                double frac = (double)win_infeas / (double)win_total;
                if (prog > 0.88) {
                    if (st.Cost > B || frac > 0.0) {
                        pen = min(1e6, pen * 1.6);
                    }
                } else {
                    if (frac > 0.32) {
                        pen = min(1e5, pen * 1.25);
                    } else if (frac < 0.08 && win_near > 0) {
                        pen = max(0.25, pen * 0.85);
                    }
                }
                cur_obj = st.log_obj(st.G, st.E, st.Cost, pen);
                win_infeas = 0;
                win_total = 0;
                win_near = 0;
            }
        }
        ++iters;

        if (allow_soft_budget) {
            win_total++;
            if (st.Cost > B) win_infeas++;
            else if (st.Cost * 100 >= B * 97) win_near++;
        }

        int mv = (int)rng.u32(100);
        if (anchor_heavy && mv < 30) {
            // Candidate-guided swap (jumps over fixed anchors!)
            int a = rng.range(1, N - 1);
            int u = st.pi[a];
            const auto& cl = st.inst->cand_out[u];
            if (cl.empty()) continue;
            int v = cl[rng.u32((uint32_t)cl.size())];
            int b = st.pos[v];
            int i = a + 1, j = b;
            if (i == j) continue;
            if (i > j) swap(i, j);
            int ui = st.pi[i], vj = st.pi[j];
            if (j < st.inst->L[ui] || j > st.inst->R[ui] || i < st.inst->L[vj] || i > st.inst->R[vj]) continue;
            int64_t dG, dE, dC;
            st.delta_swap(i, j, dG, dE, dC);
            double nobj;
            if (fast_pass(dG, dE, dC, nobj) && st.can_swap(i, j)) {
                st.apply_swap(i, j, dG, dE, dC);
                cur_obj = nobj;
                if (st.Cost <= B) best.try_update(st);
            }
            continue;
        }

        if (mv < 30) {
            // 1) Single-node relocate (local + global mix)
            int i = rng.range(1, N);
            int j;
            if (rng.u32(100) < 65) {
                int span = min(N - 1, max(4, (int)(N * (0.25 * (1.0 - 0.8 * prog)))));
                int lo = max(1, i - span), hi = min(N, i + span);
                j = rng.range(lo, hi);
            } else {
                j = rng.range(1, N);
            }
            if (i == j) continue;
            int a, b, c;
            if (i < j) { a = i; b = i; c = j; }
            else { a = j; b = i - 1; c = i; }
            int64_t dG, dE, dC;
            st.delta_swap_adj_blocks(a, b, c, dG, dE, dC);
            double nobj;
            if (fast_pass(dG, dE, dC, nobj) && st.can_swap_adj_blocks(a, b, c)) {
                st.apply_swap_adj_blocks(a, b, c, dG, dE, dC);
                cur_obj = nobj;
                if (st.Cost <= B) best.try_update(st);
            }
        } else if (mv < 60) {
            // 2) Or-opt / Arbitrary-length adjacent block swap
            int a, b, c;
            int rtype = (int)rng.u32(10);
            if (rtype < 6) {
                int len = rng.range(2, min(12, N - 1));
                int span = min(N - len, max(4, N / 4));
                if (rng.u32(2) == 0) {
                    a = rng.range(1, N - len);
                    b = a + len - 1;
                    c = b + rng.range(1, min(span, N - b));
                } else {
                    c = rng.range(len + 1, N);
                    b = c - len;
                    a = max(1, b - rng.range(0, min(span, b - 1)));
                }
            } else {
                a = rng.range(1, N - 1);
                c = rng.range(a + 1, N);
                b = rng.range(a, c - 1);
            }
            int64_t dG, dE, dC;
            st.delta_swap_adj_blocks(a, b, c, dG, dE, dC);
            double nobj;
            if (fast_pass(dG, dE, dC, nobj) && st.can_swap_adj_blocks(a, b, c)) {
                st.apply_swap_adj_blocks(a, b, c, dG, dE, dC);
                cur_obj = nobj;
                if (st.Cost <= B) best.try_update(st);
            }
        } else if (mv < 82) {
            // 3) Candidate-guided 3-opt (non-reversing block move creating edge u -> v)
            int a = rng.range(1, N);
            int u = st.pi[a];
            const auto& cl = st.inst->cand_out[u];
            if (cl.empty()) continue;
            int idx = (int)rng.u32((uint32_t)cl.size());
            if (rng.u32(2) == 0) idx = min(idx, (int)rng.u32((uint32_t)cl.size()));
            int v = cl[idx];
            int b = st.pos[v];
            if (b == a + 1) continue;
            int x, y, z;
            if (b > a + 1) {
                if (rng.u32(2) == 0) {
                    int max_len = min(N - b + 1, max(1, (int)rng.u32(2) ? 12 : (N - b + 1)));
                    int c = b + rng.range(0, max_len - 1);
                    x = a + 1; y = b - 1; z = c;
                } else {
                    int max_len = min(a, max(1, (int)rng.u32(2) ? 12 : a));
                    int d = a - rng.range(0, max_len - 1);
                    x = d; y = a; z = b - 1;
                }
            } else {
                int c = rng.range(b, a - 1);
                x = b; y = c; z = a;
            }
            int64_t dG, dE, dC;
            st.delta_swap_adj_blocks(x, y, z, dG, dE, dC);
            double nobj;
            if (fast_pass(dG, dE, dC, nobj) && st.can_swap_adj_blocks(x, y, z)) {
                st.apply_swap_adj_blocks(x, y, z, dG, dE, dC);
                cur_obj = nobj;
                if (st.Cost <= B) best.try_update(st);
            }
        } else if (mv < 92 - rev_weight) {
            // 4) Swap(i, j) (mix of random and candidate-guided)
            int i, j;
            if (rng.u32(2) == 0) {
                int a = rng.range(1, N - 1);
                int u = st.pi[a];
                const auto& cl = st.inst->cand_out[u];
                if (cl.empty()) continue;
                int v = cl[rng.u32((uint32_t)cl.size())];
                i = a + 1; j = st.pos[v];
                if (i == j) continue;
                if (i > j) swap(i, j);
            } else {
                i = rng.range(1, N - 1);
                if (rng.u32(100) < 60) {
                    int span = min(N - i, max(4, N / 5));
                    j = i + rng.range(1, span);
                } else {
                    j = rng.range(i + 1, N);
                }
            }
            if (st.inst->has_win) {
                int ui = st.pi[i], vj = st.pi[j];
                if (j < st.inst->L[ui] || j > st.inst->R[ui] || i < st.inst->L[vj] || i > st.inst->R[vj]) continue;
            }
            int64_t dG, dE, dC;
            st.delta_swap(i, j, dG, dE, dC);
            double nobj;
            if (fast_pass(dG, dE, dC, nobj) && st.can_swap(i, j)) {
                st.apply_swap(i, j, dG, dE, dC);
                cur_obj = nobj;
                if (st.Cost <= B) best.try_update(st);
            }
        } else if (mv < 100 - rev_weight) {
            // 5) Equal-length 2-block swap
            if (N < 4) continue;
            int len = rng.range(2, min(8, N / 2));
            int a = rng.range(1, N - 2 * len + 1);
            int b = rng.range(a + len, N - len + 1);
            int64_t dG, dE, dC;
            st.delta_swap_eq_blocks(a, b, len, dG, dE, dC);
            double nobj;
            if (fast_pass(dG, dE, dC, nobj) && st.can_swap_eq_blocks(a, b, len)) {
                st.apply_swap_eq_blocks(a, b, len, dG, dE, dC);
                cur_obj = nobj;
                if (st.Cost <= B) best.try_update(st);
            }
        } else {
            // 6) 2-opt segment reversal
            int len = rng.range(2, min(28, N));
            int a = rng.range(1, N - len + 1);
            int b = a + len - 1;
            if (!st.can_reverse(a, b)) continue;
            int64_t dG, dE, dC;
            st.delta_reverse(a, b, dG, dE, dC);
            double nobj;
            if (fast_pass(dG, dE, dC, nobj)) {
                st.apply_reverse(a, b, dG, dE, dC);
                cur_obj = nobj;
                if (st.Cost <= B) best.try_update(st);
            }
        }
    }

    // If ended slightly infeasible, pull back into feasibility and polish
    if (st.Cost > B) {
        minimize_cost(st, min(0.5, duration_sec * 0.1), rng, true);
    }
    if (st.Cost <= B) {
        best.try_update(st);
        vnd_polish(st, min(0.5, duration_sec * 0.15));
        best.try_update(st);
    }
}

int main(int argc, char** argv) {
    double total_sec = 20.0;
    uint64_t seed = 42;
    if (argc >= 2) total_sec = atof(argv[1]);
    if (argc >= 3) seed = (uint64_t)atoll(argv[2]);

    auto start_time = chrono::steady_clock::now();
    Instance I;
    I.read_input();
    Rng rng(seed ^ (uint64_t)I.N * 1000003ULL ^ (uint64_t)I.B);

    if (I.N == 1) {
        cout << "1\n";
        return 0;
    }

    BestSolution best;

    // Helper to build a feasible initial state
    auto make_init = [&](int mode) -> State {
        vector<int> pi;
        if (!construct_edf(I, mode, rng, pi)) {
            if (!construct_edf(I, 4, rng, pi)) {
                // Fallback: try multiple random EDFs
                for (int t = 0; t < 20; ++t) {
                    if (construct_edf(I, 3, rng, pi)) break;
                }
            }
        }
        State st;
        st.init(I, pi);
        if (st.Cost > I.B) {
            minimize_cost(st, min(1.5, total_sec * 0.12), rng, true);
        }
        best.try_update(st);
        return st;
    };

    // Build initial feasible solution from Smith-EDF first
    State st0 = make_init(0);
    if (!best.valid) {
        // Harder cost repair from Smith-EDF
        minimize_cost(st0, min(3.0, total_sec * 0.25), rng, true);
        best.try_update(st0);
    }

    auto elapsed = [&]() {
        return chrono::duration<double>(chrono::steady_clock::now() - start_time).count();
    };

    // Multi-start SA schedule:
    // Run 1 (42%): Smith-EDF start, soft budget penalty
    // Run 2 (35%): Gain-Risk/Balanced-EDF start, soft budget penalty
    // Run 3 (23%): Reheated SA from global best + strict VND polish
    double rem = max(0.1, total_sec - elapsed());
    struct Plan { int mode; double frac; double tscale; bool from_best; };
    vector<Plan> plans = {
        {0, 0.42, 1.0, false},
        {2, 0.35, 1.2, false},
        {-1, 0.23, 0.30, true},
    };

    for (size_t idx = 0; idx < plans.size(); ++idx) {
        double left = total_sec - elapsed();
        if (left <= 0.05) break;
        double dur = min(left - 0.02, rem * plans[idx].frac);
        if (dur <= 0.02) continue;

        State st;
        if (plans[idx].from_best && best.valid) {
            st.init(I, best.pi);
        } else if (idx == 0) {
            st = st0;
        } else {
            st = make_init(plans[idx].mode);
        }
#ifdef HARD_BUDGET_ONLY
        run_sa(st, best, dur, plans[idx].tscale, false, rng);
#else
        run_sa(st, best, dur, plans[idx].tscale, true, rng);
#endif
    }

    // Final VND polish on global best
    if (best.valid) {
        State final_st;
        final_st.init(I, best.pi);
        vnd_polish(final_st, 0.5);
        best.try_update(final_st);
    }

    const vector<int>& ans = best.valid ? best.pi : st0.pi;
    for (int k = 1; k <= I.N; ++k) {
        if (k > 1) cout << ' ';
        cout << (ans[k] + 1);
    }
    cout << '\n';
    return 0;
}
