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
#include <limits>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace oracle {

using Clock = std::chrono::steady_clock;

static constexpr int WORDS = 8; // 8 * 64 = 512 >= 500

struct Bitset {
    uint64_t w[WORDS];
    inline void clear() { std::memset(w, 0, sizeof(w)); }
    inline void set(int i) { w[i >> 6] |= (1ULL << (i & 63)); }
    inline bool test(int i) const { return (w[i >> 6] >> (i & 63)) & 1ULL; }
    inline void or_with(const Bitset& o) {
        for (int i = 0; i < WORDS; ++i) w[i] |= o.w[i];
    }
    inline bool intersects(const Bitset& o) const {
        uint64_t acc = 0;
        for (int i = 0; i < WORDS; ++i) acc |= (w[i] & o.w[i]);
        return acc != 0;
    }
    inline int popcount() const {
        int s = 0;
        for (int i = 0; i < WORDS; ++i) s += __builtin_popcountll(w[i]);
        return s;
    }
};

struct Instance {
    int N = 0;
    int M = 0;
    int64_t L0 = 0;
    int64_t B = 0;
    double inv_B = 0.0;
    double Q_sum = 0.0;
    double U = 0.0;
    bool has_dag = false;
    bool has_win = false;

    std::vector<double> Q;
    std::vector<int64_t> O, Pin, Pout;
    std::vector<double> S, R; // flat N*N
    std::vector<std::pair<int, int>> edges;
    std::vector<int> orig_l, orig_r; // 0-based
    std::vector<int> win_l, win_r;   // tightened 0-based

    std::vector<std::vector<int>> adj_out, adj_in;
    std::vector<Bitset> desc_bits, anc_bits;
    std::vector<int> anc_cnt, desc_cnt;

    std::vector<std::vector<int>> top_out, top_in;
    std::vector<double> smith_ratio;
    std::vector<double> sidney_ratio;
    std::vector<double> smith_rank; // normalized [0, 1]
    double avg_S = 0.0;
    double risk_w_est = 0.0;

    inline double getS(int u, int v) const { return S[u * N + v]; }
    inline double getR(int u, int v) const { return R[u * N + v]; }

    bool load(const std::string& path) {
        std::ifstream in(path);
        if (!in.is_open()) return false;
        if (!(in >> N >> L0 >> B)) return false;
        inv_B = 1.0 / (double)B;
        Q.resize(N);
        O.resize(N);
        Pin.resize(N);
        Pout.resize(N);
        Q_sum = 0.0;
        for (int i = 0; i < N; ++i) {
            in >> Q[i] >> O[i] >> Pin[i] >> Pout[i];
            Q_sum += Q[i];
        }
        U = Q_sum + 100.0 * (N - 1);
        S.resize((size_t)N * N);
        R.resize((size_t)N * N);
        double s_sum = 0.0;
        for (int i = 0; i < N * N; ++i) {
            in >> S[i];
            s_sum += S[i];
        }
        for (int i = 0; i < N * N; ++i) {
            in >> R[i];
        }
        avg_S = (N > 1) ? (s_sum / ((double)N * (N - 1))) : 0.0;

        in >> M;
        has_dag = (M > 0);
        edges.resize(M);
        adj_out.assign(N, {});
        adj_in.assign(N, {});
        for (int i = 0; i < M; ++i) {
            int u, v;
            in >> u >> v;
            --u; --v;
            edges[i] = {u, v};
            adj_out[u].push_back(v);
            adj_in[v].push_back(u);
        }
        orig_l.resize(N);
        orig_r.resize(N);
        win_l.resize(N);
        win_r.resize(N);
        has_win = false;
        for (int i = 0; i < N; ++i) {
            int l, r;
            in >> l >> r;
            --l; --r;
            orig_l[i] = win_l[i] = l;
            orig_r[i] = win_r[i] = r;
            if (l > 0 || r < N - 1) has_win = true;
        }
        preprocess();
        return true;
    }

    void preprocess() {
        desc_bits.resize(N);
        anc_bits.resize(N);
        for (int i = 0; i < N; ++i) {
            desc_bits[i].clear();
            anc_bits[i].clear();
        }
        std::vector<int> indeg(N, 0);
        for (auto& e : edges) indeg[e.second]++;
        std::vector<int> topo;
        topo.reserve(N);
        for (int i = 0; i < N; ++i) if (indeg[i] == 0) topo.push_back(i);
        for (size_t idx = 0; idx < topo.size(); ++idx) {
            int u = topo[idx];
            for (int v : adj_out[u]) {
                anc_bits[v].set(u);
                anc_bits[v].or_with(anc_bits[u]);
                if (--indeg[v] == 0) topo.push_back(v);
            }
        }
        for (int idx = (int)topo.size() - 1; idx >= 0; --idx) {
            int u = topo[idx];
            for (int v : adj_out[u]) {
                desc_bits[u].set(v);
                desc_bits[u].or_with(desc_bits[v]);
            }
        }
        anc_cnt.resize(N);
        desc_cnt.resize(N);
        for (int i = 0; i < N; ++i) {
            anc_cnt[i] = anc_bits[i].popcount();
            desc_cnt[i] = desc_bits[i].popcount();
            if (anc_cnt[i] > win_l[i]) win_l[i] = anc_cnt[i];
            if (N - 1 - desc_cnt[i] < win_r[i]) win_r[i] = N - 1 - desc_cnt[i];
        }
        for (int u : topo) {
            for (int v : adj_out[u]) {
                if (win_l[u] + 1 > win_l[v]) win_l[v] = win_l[u] + 1;
            }
        }
        for (int idx = (int)topo.size() - 1; idx >= 0; --idx) {
            int u = topo[idx];
            for (int v : adj_out[u]) {
                if (win_r[v] - 1 < win_r[u]) win_r[u] = win_r[v] - 1;
            }
        }
        for (int i = 0; i < N; ++i) {
            if (win_l[i] > 0 || win_r[i] < N - 1) has_win = true;
        }

        smith_ratio.resize(N);
        for (int i = 0; i < N; ++i) {
            smith_ratio[i] = (double)O[i] / (double)Pin[i];
        }
        sidney_ratio = smith_ratio;
        if (has_dag) {
            for (int u = 0; u < N; ++u) {
                double best_r = smith_ratio[u];
                int cur = u;
                int64_t sumO = O[u], sumP = Pin[u];
                std::vector<uint8_t> vis(N, 0);
                vis[u] = 1;
                for (int step = 0; step < 40; ++step) {
                    int nxt = -1;
                    double nr = 1e30;
                    for (int v : adj_out[cur]) {
                        if (!vis[v] && smith_ratio[v] < nr) {
                            nr = smith_ratio[v];
                            nxt = v;
                        }
                    }
                    if (nxt == -1) break;
                    vis[nxt] = 1;
                    sumO += O[nxt];
                    sumP += Pin[nxt];
                    double r = (double)sumO / (double)sumP;
                    if (r < best_r) best_r = r;
                    cur = nxt;
                }
                sidney_ratio[u] = best_r;
            }
        }

        // Normalized Smith rank in [0, 1]
        std::vector<int> ord(N);
        std::iota(ord.begin(), ord.end(), 0);
        std::sort(ord.begin(), ord.end(), [&](int a, int b) {
            return sidney_ratio[a] < sidney_ratio[b];
        });
        smith_rank.resize(N);
        for (int i = 0; i < N; ++i) {
            smith_rank[ord[i]] = (N > 1) ? ((double)i / (double)(N - 1)) : 0.0;
        }

        double est_G = (N > 1) ? (N - 1) * std::min(100.0, avg_S * 1.6 + 15.0) : 0.0;
        risk_w_est = 0.002 * (Q_sum + est_G);

        build_candidates(risk_w_est);
    }

    void build_candidates(double rw) {
        top_out.assign(N, {});
        top_in.assign(N, {});
        std::vector<std::pair<double, int>> tmp1, tmp2;
        tmp1.reserve(N);
        tmp2.reserve(N);
        std::vector<uint8_t> mark(N, 0);

        const int K1 = 16; // pure ATSP gain-risk
        const int K2 = 14; // cost-compatible gain-risk

        for (int u = 0; u < N; ++u) {
            // Outgoing
            tmp1.clear();
            tmp2.clear();
            for (int v = 0; v < N; ++v) {
                if (u == v || anc_bits[u].test(v) || win_l[u] >= win_r[v]) continue;
                double base = getS(u, v) - rw * getR(u, v);
                double compat = base - 120.0 * std::fabs(smith_rank[u] - smith_rank[v]);
                tmp1.push_back({base, v});
                tmp2.push_back({compat, v});
            }
            auto merge_top = [&](std::vector<int>& dst) {
                int c1 = std::min((int)tmp1.size(), K1);
                if (c1 > 0) {
                    std::partial_sort(tmp1.begin(), tmp1.begin() + c1, tmp1.end(),
                        [](const auto& a, const auto& b) { return a.first > b.first; });
                    for (int i = 0; i < c1; ++i) {
                        int v = tmp1[i].second;
                        if (!mark[v]) { mark[v] = 1; dst.push_back(v); }
                    }
                }
                int c2 = std::min((int)tmp2.size(), K2);
                if (c2 > 0) {
                    std::partial_sort(tmp2.begin(), tmp2.begin() + c2, tmp2.end(),
                        [](const auto& a, const auto& b) { return a.first > b.first; });
                    for (int i = 0; i < c2; ++i) {
                        int v = tmp2[i].second;
                        if (!mark[v]) { mark[v] = 1; dst.push_back(v); }
                    }
                }
                for (int v : dst) mark[v] = 0;
            };
            merge_top(top_out[u]);

            // Incoming
            tmp1.clear();
            tmp2.clear();
            for (int v = 0; v < N; ++v) {
                if (u == v || desc_bits[u].test(v) || win_l[v] >= win_r[u]) continue;
                double base = getS(v, u) - rw * getR(v, u);
                double compat = base - 120.0 * std::fabs(smith_rank[v] - smith_rank[u]);
                tmp1.push_back({base, v});
                tmp2.push_back({compat, v});
            }
            merge_top(top_in[u]);
        }
    }
};

struct EvalResult {
    bool valid_struct = false;
    bool feasible = false;
    int64_t cost = 0;
    double G = 0.0;
    double E = 0.0;
    double obj = -1e100;
    double pts = 0.0;
};

EvalResult full_eval(const Instance& I, const std::vector<int>& pi) {
    EvalResult res;
    int N = I.N;
    if ((int)pi.size() != N) return res;
    std::vector<int> pos(N, -1);
    for (int k = 0; k < N; ++k) {
        int a = pi[k];
        if (a < 0 || a >= N || pos[a] != -1) return res;
        if (k < I.orig_l[a] || k > I.orig_r[a]) return res;
        pos[a] = k;
    }
    for (const auto& e : I.edges) {
        if (pos[e.first] >= pos[e.second]) return res;
    }
    res.valid_struct = true;
    int64_t ctx = I.L0;
    int64_t cost = 0;
    double G = 0.0, E = 0.0;
    for (int k = 0; k < N; ++k) {
        int a = pi[k];
        cost += I.Pin[a] * ctx + I.Pout[a] * I.O[a];
        ctx += I.O[a];
        if (k + 1 < N) {
            int b = pi[k + 1];
            G += I.getS(a, b);
            E += I.getR(a, b);
        }
    }
    res.cost = cost;
    res.G = G;
    res.E = E;
    double q_term = (I.U == 0.0) ? 0.0 : std::log(I.Q_sum + G);
    res.obj = q_term - (double)cost * I.inv_B - 0.002 * E;
    res.feasible = (cost <= I.B);
    if (res.feasible) {
        long double qual = (I.U == 0.0) ? 1.0L : ((long double)I.Q_sum + (long double)G) / (long double)I.U;
        long double pts = 100.0L * qual * std::exp(-(long double)cost / (long double)I.B)
                        * std::exp(-0.002L * (long double)E);
        res.pts = (double)pts;
    } else {
        res.pts = 0.0;
    }
    return res;
}

inline double calc_pen_obj(const Instance& I, double G, double E, int64_t cost, double pen_mult) {
    double q_term = (I.U == 0.0) ? 0.0 : std::log(I.Q_sum + G);
    double val = q_term - (double)cost * I.inv_B - 0.002 * E;
    if (cost > I.B) {
        double over = (double)(cost - I.B) * I.inv_B;
        val -= pen_mult * over + 0.05;
    }
    return val;
}

// Fast 2-cycle linear delta approximation for inner-loop screening
inline double fast_delta_screen(const Instance& I, double inv_QG, int64_t cur_cost,
                                double dG, double dE, int64_t dcost, double pen_mult) {
    double val = dG * inv_QG - 0.002 * dE - (double)dcost * I.inv_B;
    int64_t ncost = cur_cost + dcost;
    if (cur_cost <= I.B) {
        if (ncost > I.B) {
            val -= pen_mult * (double)(ncost - I.B) * I.inv_B + 0.05;
        }
    } else {
        double old_pen = pen_mult * (double)(cur_cost - I.B) * I.inv_B + 0.05;
        double new_pen = (ncost > I.B) ? (pen_mult * (double)(ncost - I.B) * I.inv_B + 0.05) : 0.0;
        val += (old_pen - new_pen);
    }
    return val;
}

struct Individual {
    std::vector<int> pi;
    std::vector<int> next_v;
    int64_t cost = 0;
    double G = 0.0;
    double E = 0.0;
    double obj = -1e100;
    double pts = 0.0;
    bool feasible = false;
    std::string origin;

    void build_next(int N) {
        next_v.assign(N, -1);
        for (int i = 0; i + 1 < N; ++i) next_v[pi[i]] = pi[i + 1];
    }
};

int edge_distance(const Individual& a, const Individual& b, int N) {
    int common = 0;
    for (int i = 0; i < N; ++i) {
        if (a.next_v[i] != -1 && a.next_v[i] == b.next_v[i]) ++common;
    }
    return (N - 1) - common;
}

struct Stats {
    struct OpStat {
        int calls = 0;
        int improvements = 0;
        double gain_pts = 0.0;
    };
    OpStat init, vnd_oropt, vnd_swap, vnd_3opt, vnd_bswap, vnd_dp, vnd_assign;
    OpStat eax, pr, eux, perturb;
    int64_t moves_checked = 0;
    int64_t moves_accepted = 0;
    int generations = 0;
};

struct Solver {
    const Instance& I;
    std::mt19937_64 rng;
    Clock::time_point t_start;
    double time_limit;
    double pen_mult = 40.0;

    std::vector<int> best_pi;
    double best_pts = -1.0;
    EvalResult best_eval;
    bool has_feasible = false;

    std::vector<Individual> pop;
    Stats st;

    std::vector<int> pos_buf;
    std::vector<int64_t> prefO, prefP;

    Solver(const Instance& inst, double tl, uint64_t seed = 20261218ULL)
        : I(inst), rng(seed), t_start(Clock::now()), time_limit(tl) {
        pos_buf.resize(I.N);
        prefO.resize(I.N + 1);
        prefP.resize(I.N + 1);
    }

    inline double elapsed() const {
        return std::chrono::duration<double>(Clock::now() - t_start).count();
    }

    inline bool time_up(double margin = 0.05) const {
        return elapsed() >= time_limit - margin;
    }

    Stats::OpStat* get_op_stat(const std::string& tag) {
        if (tag == "init") return &st.init;
        if (tag == "vnd_oropt") return &st.vnd_oropt;
        if (tag == "vnd_swap") return &st.vnd_swap;
        if (tag == "vnd_3opt") return &st.vnd_3opt;
        if (tag == "vnd_bswap") return &st.vnd_bswap;
        if (tag == "vnd_dp") return &st.vnd_dp;
        if (tag == "vnd_assign") return &st.vnd_assign;
        if (tag == "eax") return &st.eax;
        if (tag == "pr") return &st.pr;
        if (tag == "eux") return &st.eux;
        if (tag == "perturb") return &st.perturb;
        return nullptr;
    }

    bool record_candidate(const std::vector<int>& pi, const std::string& tag) {
        EvalResult ev = full_eval(I, pi);
        if (!ev.feasible) return false;
        if (!has_feasible || ev.pts > best_pts + 1e-11) {
            double old_pts = has_feasible ? best_pts : 0.0;
            double delta = ev.pts - old_pts;
            best_pi = pi;
            best_pts = ev.pts;
            best_eval = ev;
            if (has_feasible) {
                if (auto* op = get_op_stat(tag)) {
                    op->improvements++;
                    op->gain_pts += delta;
                }
            }
            has_feasible = true;
            std::cerr << std::fixed << std::setprecision(2)
                      << "[" << elapsed() << "s] IMPROVE (" << tag << "): "
                      << std::setprecision(6) << best_pts
                      << " (+" << delta << ") cost=" << ev.cost << "/" << I.B
                      << " G=" << std::setprecision(1) << ev.G
                      << " E=" << ev.E << "\n";
            return true;
        }
        return false;
    }

    Individual make_individual(const std::vector<int>& pi, const std::string& origin) {
        Individual ind;
        ind.pi = pi;
        ind.origin = origin;
        EvalResult ev = full_eval(I, pi);
        ind.cost = ev.cost;
        ind.G = ev.G;
        ind.E = ev.E;
        ind.feasible = ev.feasible;
        ind.pts = ev.pts;
        ind.obj = calc_pen_obj(I, ev.G, ev.E, ev.cost, pen_mult);
        ind.build_next(I.N);
        if (ev.feasible) record_candidate(pi, origin);
        return ind;
    }

    // -----------------------------------------------------------------------
    // 1. Constructive Builder (DAG + EDF Window-Safe)
    // -----------------------------------------------------------------------
    std::vector<int> construct_solution(double w_gain, double w_risk, double w_cost,
                                        double noise_scale, bool use_sidney) {
        int N = I.N;
        std::vector<int> indeg(N, 0);
        for (const auto& e : I.edges) indeg[e.second]++;

        std::vector<int> avail;
        avail.reserve(N);
        for (int i = 0; i < N; ++i) if (indeg[i] == 0) avail.push_back(i);

        std::vector<int> cnt_r(N, 0);
        if (I.has_win) for (int i = 0; i < N; ++i) cnt_r[I.win_r[i]]++;

        std::vector<int> pi;
        pi.reserve(N);
        std::uniform_real_distribution<double> u01(0.0, 1.0);

        std::vector<double> c_prio(N);
        double max_r = 1e-9;
        for (int i = 0; i < N; ++i) {
            double r = use_sidney ? I.sidney_ratio[i] : I.smith_ratio[i];
            if (r > max_r) max_r = r;
        }
        for (int i = 0; i < N; ++i) {
            double r = use_sidney ? I.sidney_ratio[i] : I.smith_ratio[i];
            c_prio[i] = r / max_r;
        }

        for (int pos = 0; pos < N; ++pos) {
            int max_allowed_r = N - 1;
            if (I.has_win) {
                int cum = 0;
                for (int r = pos; r < N; ++r) {
                    cum += cnt_r[r];
                    if (cum >= r - pos + 1) { max_allowed_r = r; break; }
                }
            }

            int best_idx = -1;
            double best_sc = -1e100;
            int prev = pi.empty() ? -1 : pi.back();

            for (int idx = 0; idx < (int)avail.size(); ++idx) {
                int u = avail[idx];
                if (I.has_win && (I.win_l[u] > pos || I.win_r[u] > max_allowed_r)) continue;
                double sc = -w_cost * c_prio[u];
                if (prev != -1) {
                    sc += w_gain * I.getS(prev, u) - w_risk * I.getR(prev, u);
                }
                if (I.has_win) {
                    sc -= 0.05 * (double)(I.win_r[u] - pos) / (double)N;
                }
                if (noise_scale > 0.0) {
                    sc += noise_scale * (u01(rng) - 0.5);
                }
                if (sc > best_sc) {
                    best_sc = sc;
                    best_idx = idx;
                }
            }

            if (best_idx == -1) {
                int best_r = N + 1;
                for (int idx = 0; idx < (int)avail.size(); ++idx) {
                    int u = avail[idx];
                    if (I.win_l[u] <= pos && I.win_r[u] < best_r) { best_r = I.win_r[u]; best_idx = idx; }
                }
                if (best_idx == -1) {
                    for (int idx = 0; idx < (int)avail.size(); ++idx) {
                        if (I.win_r[avail[idx]] < best_r) { best_r = I.win_r[avail[idx]]; best_idx = idx; }
                    }
                }
            }

            int chosen = avail[best_idx];
            avail[best_idx] = avail.back();
            avail.pop_back();
            pi.push_back(chosen);
            if (I.has_win) cnt_r[I.win_r[chosen]]--;
            for (int v : I.adj_out[chosen]) {
                if (--indeg[v] == 0) avail.push_back(v);
            }
        }
        return pi;
    }

    // -----------------------------------------------------------------------
    // 2. Fast Local Search (VND) with 2-cycle Linear Screening
    // -----------------------------------------------------------------------
    void sync_ls_state(const std::vector<int>& pi, int64_t& cost, double& G, double& E) {
        int N = I.N;
        prefO[0] = 0;
        prefP[0] = 0;
        int64_t ctx = I.L0;
        cost = 0;
        G = 0.0;
        E = 0.0;
        for (int i = 0; i < N; ++i) {
            int u = pi[i];
            pos_buf[u] = i;
            prefO[i + 1] = prefO[i] + I.O[u];
            prefP[i + 1] = prefP[i] + I.Pin[u];
            cost += I.Pin[u] * ctx + I.Pout[u] * I.O[u];
            ctx += I.O[u];
            if (i + 1 < N) {
                int v = pi[i + 1];
                G += I.getS(u, v);
                E += I.getR(u, v);
            }
        }
    }

    static void apply_oropt(std::vector<int>& pi, int l, int r, int p) {
        if (p > r) {
            std::rotate(pi.begin() + l, pi.begin() + r + 1, pi.begin() + p + 1);
        } else {
            std::rotate(pi.begin() + p, pi.begin() + l, pi.begin() + r + 1);
        }
    }

    // N1: Or-opt (block lengths 1..max_len) with linearized screening
    bool vnd_oropt(std::vector<int>& pi, int64_t& cost, double& G, double& E,
                   double& cur_obj, int max_len, bool cost_only_mode = false) {
        int N = I.N;
        bool any_improved = false;
        std::vector<int> order(N);
        std::iota(order.begin(), order.end(), 0);
        std::shuffle(order.begin(), order.end(), rng);

        for (int len = 1; len <= max_len; ++len) {
            if (time_up()) break;
            for (int idx = 0; idx < N; ++idx) {
                int l = order[idx];
                int r = l + len - 1;
                if (r >= N) continue;

                int64_t Ox = prefO[r + 1] - prefO[l];
                int64_t Px = prefP[r + 1] - prefP[l];
                int max_r_shift = N - 1 - r;
                int max_l_shift = l;
                Bitset desc_X, anc_X;
                if (I.has_dag) { desc_X.clear(); anc_X.clear(); }
                for (int k = l; k <= r; ++k) {
                    int u = pi[k];
                    if (I.has_win) {
                        int sr = I.win_r[u] - k;
                        int sl = k - I.win_l[u];
                        if (sr < max_r_shift) max_r_shift = sr;
                        if (sl < max_l_shift) max_l_shift = sl;
                    }
                    if (I.has_dag) {
                        desc_X.or_with(I.desc_bits[u]);
                        anc_X.or_with(I.anc_bits[u]);
                    }
                }

                int u_first = pi[l];
                int u_last = pi[r];
                int u_prev = (l > 0) ? pi[l - 1] : -1;
                int u_next = (r + 1 < N) ? pi[r + 1] : -1;

                double rem_G = 0.0, rem_E = 0.0;
                if (u_prev != -1) { rem_G -= I.getS(u_prev, u_first); rem_E -= I.getR(u_prev, u_first); }
                if (u_next != -1) { rem_G -= I.getS(u_last, u_next); rem_E -= I.getR(u_last, u_next); }
                if (u_prev != -1 && u_next != -1) { rem_G += I.getS(u_prev, u_next); rem_E += I.getR(u_prev, u_next); }

                double inv_QG = (I.U == 0.0) ? 0.0 : (1.0 / (I.Q_sum + G));
                int best_p = -1;
                double best_val = cur_obj + 1e-12;
                double best_lin = 0.0;
                int64_t best_ncost = cost;

                const double* S_last = &I.S[u_last * N];
                const double* R_last = &I.R[u_last * N];

                // Scan right
                int p_rmax = r + max_r_shift;
                if (len >= 3 && !cost_only_mode) p_rmax = std::min(p_rmax, r + 120);
                for (int p = r + 1; p <= p_rmax; ++p) {
                    int vp = pi[p];
                    if (I.has_win && (p - I.win_l[vp] < len)) break;
                    if (I.has_dag && desc_X.test(vp)) break;
                    st.moves_checked++;

                    int64_t Oy = prefO[p + 1] - prefO[r + 1];
                    int64_t Py = prefP[p + 1] - prefP[r + 1];
                    int64_t dcost = Oy * Px - Ox * Py;

                    if (cost_only_mode) {
                        if (cost + dcost < best_ncost) { best_ncost = cost + dcost; best_p = p; }
                        continue;
                    }

                    int vp_next = (p + 1 < N) ? pi[p + 1] : -1;
                    double dG = rem_G + I.getS(vp, u_first);
                    double dE = rem_E + I.getR(vp, u_first);
                    if (vp_next != -1) {
                        dG += S_last[vp_next] - I.getS(vp, vp_next);
                        dE += R_last[vp_next] - I.getR(vp, vp_next);
                    }
                    double lin = fast_delta_screen(I, inv_QG, cost, dG, dE, dcost, pen_mult);
                    if (lin > best_lin - 1e-4) {
                        double nval = calc_pen_obj(I, G + dG, E + dE, cost + dcost, pen_mult);
                        if (nval > best_val) {
                            best_val = nval;
                            best_lin = lin;
                            best_p = p;
                        }
                    }
                }

                // Scan left
                int p_lmin = l - max_l_shift;
                if (len >= 3 && !cost_only_mode) p_lmin = std::max(p_lmin, l - 120);
                for (int p = l - 1; p >= p_lmin; --p) {
                    int vp = pi[p];
                    if (I.has_win && (I.win_r[vp] - p < len)) break;
                    if (I.has_dag && anc_X.test(vp)) break;
                    st.moves_checked++;

                    int64_t Oy = prefO[l] - prefO[p];
                    int64_t Py = prefP[l] - prefP[p];
                    int64_t dcost = Ox * Py - Oy * Px;

                    if (cost_only_mode) {
                        if (cost + dcost < best_ncost) { best_ncost = cost + dcost; best_p = p; }
                        continue;
                    }

                    int vp_prev = (p > 0) ? pi[p - 1] : -1;
                    double dG = rem_G + S_last[vp];
                    double dE = rem_E + R_last[vp];
                    if (vp_prev != -1) {
                        dG += I.getS(vp_prev, u_first) - I.getS(vp_prev, vp);
                        dE += I.getR(vp_prev, u_first) - I.getR(vp_prev, vp);
                    }
                    double lin = fast_delta_screen(I, inv_QG, cost, dG, dE, dcost, pen_mult);
                    if (lin > best_lin - 1e-4) {
                        double nval = calc_pen_obj(I, G + dG, E + dE, cost + dcost, pen_mult);
                        if (nval > best_val) {
                            best_val = nval;
                            best_lin = lin;
                            best_p = p;
                        }
                    }
                }

                if (best_p != -1) {
                    apply_oropt(pi, l, r, best_p);
                    sync_ls_state(pi, cost, G, E);
                    cur_obj = calc_pen_obj(I, G, E, cost, pen_mult);
                    st.moves_accepted++;
                    any_improved = true;
                }
            }
        }
        return any_improved;
    }

    // N2: All-pairs Swap with linearized screening
    bool vnd_swap(std::vector<int>& pi, int64_t& cost, double& G, double& E,
                  double& cur_obj, bool cost_only_mode = false) {
        int N = I.N;
        bool any_improved = false;
        Bitset mid_bits;

        for (int i = 0; i + 1 < N; ++i) {
            if ((i & 31) == 0 && time_up()) break;
            int u = pi[i];
            int j_max = I.has_win ? std::min(N - 1, I.win_r[u]) : (N - 1);
            int64_t Ou = I.O[u], Pu = I.Pin[u];
            double inv_QG = (I.U == 0.0) ? 0.0 : (1.0 / (I.Q_sum + G));

            int best_j = -1;
            double best_val = cur_obj + 1e-12;
            double best_lin = 0.0;
            int64_t best_ncost = cost;

            if (I.has_dag) mid_bits.clear();
            int u_prev = (i > 0) ? pi[i - 1] : -1;
            int u_next = pi[i + 1];

            for (int j = i + 1; j <= j_max; ++j) {
                int v = pi[j];
                if (I.has_dag && I.desc_bits[u].test(v)) break;

                bool ok = true;
                if (I.has_win && I.win_l[v] > i) ok = false;
                if (ok && I.has_dag && j > i + 1 && I.anc_bits[v].intersects(mid_bits)) ok = false;

                if (ok) {
                    st.moves_checked++;
                    int64_t Ov = I.O[v], Pv = I.Pin[v];
                    int64_t Om = prefO[j] - prefO[i + 1];
                    int64_t Pm = prefP[j] - prefP[i + 1];
                    int64_t dcost = (Ov - Ou) * Pm - (Pv - Pu) * Om + Ov * Pu - Ou * Pv;

                    if (cost_only_mode) {
                        if (cost + dcost < best_ncost) { best_ncost = cost + dcost; best_j = j; }
                    } else {
                        double dG = 0.0, dE = 0.0;
                        int v_next = (j + 1 < N) ? pi[j + 1] : -1;
                        if (j == i + 1) {
                            dG += I.getS(v, u) - I.getS(u, v);
                            dE += I.getR(v, u) - I.getR(u, v);
                            if (u_prev != -1) {
                                dG += I.getS(u_prev, v) - I.getS(u_prev, u);
                                dE += I.getR(u_prev, v) - I.getR(u_prev, u);
                            }
                            if (v_next != -1) {
                                dG += I.getS(u, v_next) - I.getS(v, v_next);
                                dE += I.getR(u, v_next) - I.getR(v, v_next);
                            }
                        } else {
                            int v_prev = pi[j - 1];
                            if (u_prev != -1) {
                                dG += I.getS(u_prev, v) - I.getS(u_prev, u);
                                dE += I.getR(u_prev, v) - I.getR(u_prev, u);
                            }
                            dG += I.getS(v, u_next) - I.getS(u, u_next);
                            dE += I.getR(v, u_next) - I.getR(u, u_next);
                            dG += I.getS(v_prev, u) - I.getS(v_prev, v);
                            dE += I.getR(v_prev, u) - I.getR(v_prev, v);
                            if (v_next != -1) {
                                dG += I.getS(u, v_next) - I.getS(v, v_next);
                                dE += I.getR(u, v_next) - I.getR(v, v_next);
                            }
                        }
                        double lin = fast_delta_screen(I, inv_QG, cost, dG, dE, dcost, pen_mult);
                        if (lin > best_lin - 1e-4) {
                            double nval = calc_pen_obj(I, G + dG, E + dE, cost + dcost, pen_mult);
                            if (nval > best_val) {
                                best_val = nval;
                                best_lin = lin;
                                best_j = j;
                            }
                        }
                    }
                }
                if (I.has_dag) mid_bits.set(v);
            }

            if (best_j != -1) {
                std::swap(pi[i], pi[best_j]);
                sync_ls_state(pi, cost, G, E);
                cur_obj = calc_pen_obj(I, G, E, cost, pen_mult);
                st.moves_accepted++;
                any_improved = true;
            }
        }
        return any_improved;
    }

    // N3: Candidate-Guided Arbitrary-Length Or-opt (Both top_in and top_out!)
    bool vnd_cand_3opt(std::vector<int>& pi, int64_t& cost, double& G, double& E, double& cur_obj) {
        int N = I.N;
        bool any_improved = false;

        // Direction 1: top_in[pi[a]] -> move [a..b] right after c
        for (int a = 0; a < N; ++a) {
            if ((a & 15) == 0 && time_up()) break;
            int u = pi[a];
            int u_prev = (a > 0) ? pi[a - 1] : -1;
            double inv_QG = (I.U == 0.0) ? 0.0 : (1.0 / (I.Q_sum + G));

            int best_b = -1, best_c = -1;
            double best_val = cur_obj + 1e-12;
            double best_lin = 0.0;

            for (int c_node : I.top_in[u]) {
                int c = pos_buf[c_node];
                if (c == a - 1) continue;

                if (c < a - 1) {
                    int p = c + 1;
                    int shift = a - p;
                    int max_len_by_Y = N - a;
                    Bitset Y_bits;
                    if (I.has_dag) Y_bits.clear();
                    for (int k = p; k < a; ++k) {
                        int yv = pi[k];
                        if (I.has_win) max_len_by_Y = std::min(max_len_by_Y, I.win_r[yv] - k);
                        if (I.has_dag) Y_bits.set(yv);
                    }
                    if (max_len_by_Y <= 0) continue;

                    int64_t Oy = prefO[a] - prefO[p];
                    int64_t Py = prefP[a] - prefP[p];
                    int vp = pi[p];
                    int b_limit = std::min(N - 1, a + max_len_by_Y - 1);
                    double base_dG = I.getS(c_node, u) - I.getS(c_node, vp) - (u_prev != -1 ? I.getS(u_prev, u) : 0.0);
                    double base_dE = I.getR(c_node, u) - I.getR(c_node, vp) - (u_prev != -1 ? I.getR(u_prev, u) : 0.0);

                    for (int b = a; b <= b_limit; ++b) {
                        int vb = pi[b];
                        if (I.has_win && (b - I.win_l[vb] < shift)) break;
                        if (I.has_dag && I.anc_bits[vb].intersects(Y_bits)) break;
                        st.moves_checked++;

                        int64_t Ox = prefO[b + 1] - prefO[a];
                        int64_t Px = prefP[b + 1] - prefP[a];
                        int64_t dcost = Ox * Py - Oy * Px;

                        int b_next = (b + 1 < N) ? pi[b + 1] : -1;
                        double dG = base_dG + I.getS(vb, vp);
                        double dE = base_dE + I.getR(vb, vp);
                        if (b_next != -1) {
                            dG -= I.getS(vb, b_next);
                            dE -= I.getR(vb, b_next);
                            if (u_prev != -1) { dG += I.getS(u_prev, b_next); dE += I.getR(u_prev, b_next); }
                        }
                        double lin = fast_delta_screen(I, inv_QG, cost, dG, dE, dcost, pen_mult);
                        if (lin > best_lin - 1e-4) {
                            double nval = calc_pen_obj(I, G + dG, E + dE, cost + dcost, pen_mult);
                            if (nval > best_val) { best_val = nval; best_lin = lin; best_b = b; best_c = p; }
                        }
                    }
                } else if (c > a && c - a <= 120) {
                    static int min_y_slack[128];
                    static Bitset suff_anc[128];
                    int cur_ms = 1000000;
                    Bitset cur_bits;
                    if (I.has_dag) cur_bits.clear();
                    for (int k = c; k > a; --k) {
                        int yv = pi[k];
                        if (I.has_win) cur_ms = std::min(cur_ms, k - I.win_l[yv]);
                        if (I.has_dag) cur_bits.set(yv);
                        min_y_slack[k - a] = cur_ms;
                        if (I.has_dag) suff_anc[k - a] = cur_bits;
                    }
                    int min_x_r_slack = 1000000;
                    int c_next = (c + 1 < N) ? pi[c + 1] : -1;
                    Bitset desc_X;
                    if (I.has_dag) desc_X.clear();
                    double base_dG = I.getS(c_node, u) - (u_prev != -1 ? I.getS(u_prev, u) : 0.0) - (c_next != -1 ? I.getS(c_node, c_next) : 0.0);
                    double base_dE = I.getR(c_node, u) - (u_prev != -1 ? I.getR(u_prev, u) : 0.0) - (c_next != -1 ? I.getR(c_node, c_next) : 0.0);

                    for (int b = a; b < c; ++b) {
                        int vb = pi[b];
                        if (I.has_win) min_x_r_slack = std::min(min_x_r_slack, I.win_r[vb] - b);
                        if (I.has_dag) desc_X.or_with(I.desc_bits[vb]);

                        int len = b - a + 1;
                        int shift = c - b;
                        if (I.has_win && (shift > min_x_r_slack || len > min_y_slack[b + 1 - a])) continue;
                        if (I.has_dag && desc_X.intersects(suff_anc[b + 1 - a])) continue;

                        st.moves_checked++;
                        int64_t Ox = prefO[b + 1] - prefO[a];
                        int64_t Px = prefP[b + 1] - prefP[a];
                        int64_t Oy = prefO[c + 1] - prefO[b + 1];
                        int64_t Py = prefP[c + 1] - prefP[b + 1];
                        int64_t dcost = Oy * Px - Ox * Py;

                        int b_next = pi[b + 1];
                        double dG = base_dG - I.getS(vb, b_next);
                        double dE = base_dE - I.getR(vb, b_next);
                        if (u_prev != -1) { dG += I.getS(u_prev, b_next); dE += I.getR(u_prev, b_next); }
                        if (c_next != -1) { dG += I.getS(vb, c_next); dE += I.getR(vb, c_next); }

                        double lin = fast_delta_screen(I, inv_QG, cost, dG, dE, dcost, pen_mult);
                        if (lin > best_lin - 1e-4) {
                            double nval = calc_pen_obj(I, G + dG, E + dE, cost + dcost, pen_mult);
                            if (nval > best_val) { best_val = nval; best_lin = lin; best_b = b; best_c = c; }
                        }
                    }
                }
            }

            if (best_b != -1) {
                apply_oropt(pi, a, best_b, best_c);
                sync_ls_state(pi, cost, G, E);
                cur_obj = calc_pen_obj(I, G, E, cost, pen_mult);
                st.moves_accepted++;
                any_improved = true;
            }
        }

        // Direction 2: top_out[pi[b]] -> move [a..b] right before d = pos[d_node]
        for (int b = 0; b < N; ++b) {
            if ((b & 15) == 0 && time_up()) break;
            int v = pi[b];
            int b_next = (b + 1 < N) ? pi[b + 1] : -1;
            double inv_QG = (I.U == 0.0) ? 0.0 : (1.0 / (I.Q_sum + G));

            int best_a = -1, best_p = -1;
            double best_val = cur_obj + 1e-12;
            double best_lin = 0.0;

            for (int d_node : I.top_out[v]) {
                int d = pos_buf[d_node];
                if (d == b + 1) continue;

                if (d > b + 1) {
                    // Move [a..b] right to right after p = d - 1 (so v precedes d_node!)
                    int p = d - 1;
                    int shift = p - b;
                    int max_len_by_Y = b + 1;
                    Bitset Y_bits;
                    if (I.has_dag) Y_bits.clear();
                    for (int k = b + 1; k <= p; ++k) {
                        int yv = pi[k];
                        if (I.has_win) max_len_by_Y = std::min(max_len_by_Y, k - I.win_l[yv]);
                        if (I.has_dag) Y_bits.set(yv);
                    }
                    if (max_len_by_Y <= 0) continue;

                    int64_t Oy = prefO[p + 1] - prefO[b + 1];
                    int64_t Py = prefP[p + 1] - prefP[b + 1];
                    int vp = pi[p];
                    int a_limit = std::max(0, b - max_len_by_Y + 1);
                    double base_dG = I.getS(v, d_node) - I.getS(vp, d_node) - (b_next != -1 ? I.getS(v, b_next) : 0.0);
                    double base_dE = I.getR(v, d_node) - I.getR(vp, d_node) - (b_next != -1 ? I.getR(v, b_next) : 0.0);

                    for (int a = b; a >= a_limit; --a) {
                        int ua = pi[a];
                        if (I.has_win && (I.win_r[ua] - a < shift)) break;
                        if (I.has_dag && I.desc_bits[ua].intersects(Y_bits)) break;
                        st.moves_checked++;

                        int64_t Ox = prefO[b + 1] - prefO[a];
                        int64_t Px = prefP[b + 1] - prefP[a];
                        int64_t dcost = Oy * Px - Ox * Py;

                        int u_prev = (a > 0) ? pi[a - 1] : -1;
                        double dG = base_dG + I.getS(vp, ua);
                        double dE = base_dE + I.getR(vp, ua);
                        if (u_prev != -1) {
                            dG -= I.getS(u_prev, ua);
                            dE -= I.getR(u_prev, ua);
                            if (b_next != -1) { dG += I.getS(u_prev, b_next); dE += I.getR(u_prev, b_next); }
                        }
                        double lin = fast_delta_screen(I, inv_QG, cost, dG, dE, dcost, pen_mult);
                        if (lin > best_lin - 1e-4) {
                            double nval = calc_pen_obj(I, G + dG, E + dE, cost + dcost, pen_mult);
                            if (nval > best_val) { best_val = nval; best_lin = lin; best_a = a; best_p = p; }
                        }
                    }
                }
            }

            if (best_a != -1) {
                apply_oropt(pi, best_a, b, best_p);
                sync_ls_state(pi, cost, G, E);
                cur_obj = calc_pen_obj(I, G, E, cost, pen_mult);
                st.moves_accepted++;
                any_improved = true;
            }
        }
        return any_improved;
    }

    // N4: Short Block Swap (k1, k2 in {1, 2, 3}) with linearized screening
    bool vnd_block_swap(std::vector<int>& pi, int64_t& cost, double& G, double& E, double& cur_obj) {
        int N = I.N;
        bool any_improved = false;
        const int MAX_DIST = 48;

        for (int i = 0; i < N; ++i) {
            if ((i & 31) == 0 && time_up()) break;
            double inv_QG = (I.U == 0.0) ? 0.0 : (1.0 / (I.Q_sum + G));
            for (int k1 = 1; k1 <= 3; ++k1) {
                if (i + k1 >= N) break;
                int64_t Ox = prefO[i + k1] - prefO[i];
                int64_t Px = prefP[i + k1] - prefP[i];
                Bitset desc_X;
                int x_min_r_slack = 1000000;
                if (I.has_dag) desc_X.clear();
                for (int t = 0; t < k1; ++t) {
                    int u = pi[i + t];
                    if (I.has_dag) desc_X.or_with(I.desc_bits[u]);
                    if (I.has_win) x_min_r_slack = std::min(x_min_r_slack, I.win_r[u] - (i + t));
                }

                int best_j = -1, best_k2 = -1;
                double best_val = cur_obj + 1e-12;
                double best_lin = 0.0;

                Bitset mid_bits;
                if (I.has_dag) mid_bits.clear();
                int m_min_l_slack = 1000000, m_min_r_slack = 1000000;

                int j_lim = std::min(N - 1, i + k1 + MAX_DIST);
                for (int j = i + k1; j <= j_lim; ++j) {
                    if (j > i + k1) {
                        int mv = pi[j - 1];
                        if (I.has_dag && desc_X.test(mv)) break;
                        if (I.has_dag) mid_bits.set(mv);
                        if (I.has_win) {
                            m_min_l_slack = std::min(m_min_l_slack, (j - 1) - I.win_l[mv]);
                            m_min_r_slack = std::min(m_min_r_slack, I.win_r[mv] - (j - 1));
                        }
                    }

                    for (int k2 = 1; k2 <= 3; ++k2) {
                        if (k1 == 1 && k2 == 1) continue;
                        if (j + k2 > N) break;

                        int shift_X = (j - i) + (k2 - k1);
                        int shift_M = k2 - k1;
                        int shift_Y = j - i;

                        if (I.has_win) {
                            if (shift_X > x_min_r_slack) continue;
                            if (j > i + k1) {
                                if (shift_M > 0 && shift_M > m_min_r_slack) continue;
                                if (shift_M < 0 && -shift_M > m_min_l_slack) continue;
                            }
                            bool y_ok = true;
                            for (int t = 0; t < k2; ++t) {
                                if ((j + t) - shift_Y < I.win_l[pi[j + t]]) { y_ok = false; break; }
                            }
                            if (!y_ok) continue;
                        }
                        if (I.has_dag) {
                            bool dag_ok = true;
                            for (int t = 0; t < k2; ++t) {
                                int v = pi[j + t];
                                if (desc_X.test(v)) { dag_ok = false; break; }
                                if (j > i + k1 && I.anc_bits[v].intersects(mid_bits)) { dag_ok = false; break; }
                            }
                            if (!dag_ok) continue;
                        }

                        st.moves_checked++;
                        int64_t Oy = prefO[j + k2] - prefO[j];
                        int64_t Py = prefP[j + k2] - prefP[j];
                        int64_t Om = prefO[j] - prefO[i + k1];
                        int64_t Pm = prefP[j] - prefP[i + k1];
                        int64_t dcost = (Oy - Ox) * Pm - (Py - Px) * Om + Oy * Px - Ox * Py;

                        int x0 = pi[i], x1 = pi[i + k1 - 1];
                        int y0 = pi[j], y1 = pi[j + k2 - 1];
                        int prev_x = (i > 0) ? pi[i - 1] : -1;
                        int next_y = (j + k2 < N) ? pi[j + k2] : -1;
                        double dG = 0.0, dE = 0.0;
                        if (j == i + k1) {
                            dG += I.getS(y1, x0) - I.getS(x1, y0);
                            dE += I.getR(y1, x0) - I.getR(x1, y0);
                            if (prev_x != -1) {
                                dG += I.getS(prev_x, y0) - I.getS(prev_x, x0);
                                dE += I.getR(prev_x, y0) - I.getR(prev_x, x0);
                            }
                            if (next_y != -1) {
                                dG += I.getS(x1, next_y) - I.getS(y1, next_y);
                                dE += I.getR(x1, next_y) - I.getR(y1, next_y);
                            }
                        } else {
                            int m0 = pi[i + k1], m1 = pi[j - 1];
                            if (prev_x != -1) {
                                dG += I.getS(prev_x, y0) - I.getS(prev_x, x0);
                                dE += I.getR(prev_x, y0) - I.getR(prev_x, x0);
                            }
                            dG += I.getS(y1, m0) - I.getS(x1, m0);
                            dE += I.getR(y1, m0) - I.getR(x1, m0);
                            dG += I.getS(m1, x0) - I.getS(m1, y0);
                            dE += I.getR(m1, x0) - I.getR(m1, y0);
                            if (next_y != -1) {
                                dG += I.getS(x1, next_y) - I.getS(y1, next_y);
                                dE += I.getR(x1, next_y) - I.getR(y1, next_y);
                            }
                        }
                        double lin = fast_delta_screen(I, inv_QG, cost, dG, dE, dcost, pen_mult);
                        if (lin > best_lin - 1e-4) {
                            double nval = calc_pen_obj(I, G + dG, E + dE, cost + dcost, pen_mult);
                            if (nval > best_val) { best_val = nval; best_lin = lin; best_j = j; best_k2 = k2; }
                        }
                    }
                }

                if (best_j != -1) {
                    std::vector<int> seg;
                    seg.reserve(best_j + best_k2 - i);
                    for (int t = best_j; t < best_j + best_k2; ++t) seg.push_back(pi[t]);
                    for (int t = i + k1; t < best_j; ++t) seg.push_back(pi[t]);
                    for (int t = i; t < i + k1; ++t) seg.push_back(pi[t]);
                    std::copy(seg.begin(), seg.end(), pi.begin() + i);
                    sync_ls_state(pi, cost, G, E);
                    cur_obj = calc_pen_obj(I, G, E, cost, pen_mult);
                    st.moves_accepted++;
                    any_improved = true;
                    break;
                }
            }
        }
        return any_improved;
    }

    // N5: Exact Sliding-Window Bitmask DP (W = 9)
    bool vnd_window_dp(std::vector<int>& pi, int64_t& cost, double& G, double& E, double& cur_obj) {
        int N = I.N;
        const int W = std::min(N, 9);
        if (W < 3) return false;
        bool any_improved = false;

        int states = 1 << W;
        std::vector<double> dp(states * W);
        std::vector<int8_t> par(states * W);
        std::vector<int64_t> maskO(states);

        int nodes[10];
        int req_mask[10];

        for (int start = 0; start <= N - W; start += 4) {
            if (time_up()) break;
            for (int k = 0; k < W; ++k) nodes[k] = pi[start + k];

            double dG_w = (I.U == 0.0) ? 0.0 : (1.0 / (I.Q_sum + G));
            double dE_w = -0.002;
            double dC_w = -(1.0 + (cost > I.B ? pen_mult : 0.0)) * I.inv_B;

            for (int k = 0; k < W; ++k) {
                int rm = 0;
                if (I.has_dag) {
                    for (int j = 0; j < W; ++j) {
                        if (j != k && I.anc_bits[nodes[k]].test(nodes[j])) rm |= (1 << j);
                    }
                }
                req_mask[k] = rm;
            }

            int64_t base_ctx = I.L0 + prefO[start];
            maskO[0] = base_ctx;
            for (int mask = 1; mask < states; ++mask) {
                int lsb = __builtin_ctz(mask);
                maskO[mask] = maskO[mask ^ (1 << lsb)] + I.O[nodes[lsb]];
            }

            const double NEG = -1e100;
            std::fill(dp.begin(), dp.end(), NEG);

            int prev_node = (start > 0) ? pi[start - 1] : -1;
            int next_node = (start + W < N) ? pi[start + W] : -1;

            for (int k = 0; k < W; ++k) {
                if (req_mask[k] != 0) continue;
                int u = nodes[k];
                if (I.has_win && (start < I.win_l[u] || start > I.win_r[u])) continue;
                double val = dC_w * (double)(I.Pin[u] * base_ctx);
                if (prev_node != -1) val += dG_w * I.getS(prev_node, u) + dE_w * I.getR(prev_node, u);
                dp[(1 << k) * W + k] = val;
                par[(1 << k) * W + k] = -1;
            }

            for (int mask = 1; mask < states - 1; ++mask) {
                int pc = __builtin_popcount(mask);
                int pos = start + pc;
                int64_t ctx = maskO[mask];
                int rem = ((states - 1) ^ mask);

                int valid_next = 0;
                for (int m = rem; m; m &= m - 1) {
                    int nxt = __builtin_ctz(m);
                    if ((mask & req_mask[nxt]) != req_mask[nxt]) continue;
                    int v = nodes[nxt];
                    if (I.has_win && (pos < I.win_l[v] || pos > I.win_r[v])) continue;
                    valid_next |= (1 << nxt);
                }
                if (!valid_next) continue;

                for (int m1 = mask; m1; m1 &= m1 - 1) {
                    int last = __builtin_ctz(m1);
                    double cur = dp[mask * W + last];
                    if (cur <= NEG * 0.5) continue;
                    int u = nodes[last];
                    for (int m2 = valid_next; m2; m2 &= m2 - 1) {
                        int nxt = __builtin_ctz(m2);
                        int v = nodes[nxt];
                        double nval = cur + dG_w * I.getS(u, v) + dE_w * I.getR(u, v)
                                    + dC_w * (double)(I.Pin[v] * ctx);
                        int nidx = (mask | (1 << nxt)) * W + nxt;
                        if (nval > dp[nidx]) { dp[nidx] = nval; par[nidx] = (int8_t)last; }
                    }
                }
            }

            int full = states - 1;
            int best_last = -1;
            double best_sc = NEG;
            for (int last = 0; last < W; ++last) {
                double val = dp[full * W + last];
                if (val <= NEG * 0.5) continue;
                if (next_node != -1) {
                    val += dG_w * I.getS(nodes[last], next_node) + dE_w * I.getR(nodes[last], next_node);
                }
                if (val > best_sc) { best_sc = val; best_last = last; }
            }
            if (best_last == -1) continue;

            int new_seg[10];
            int mask = full, cur = best_last;
            for (int k = W - 1; k >= 0; --k) {
                new_seg[k] = nodes[cur];
                int p = par[mask * W + cur];
                mask ^= (1 << cur);
                cur = p;
            }
            bool diff = false;
            for (int k = 0; k < W; ++k) if (new_seg[k] != nodes[k]) { diff = true; break; }
            if (!diff) continue;

            std::vector<int> cand = pi;
            for (int k = 0; k < W; ++k) cand[start + k] = new_seg[k];
            EvalResult ev = full_eval(I, cand);
            if (ev.valid_struct) {
                double nobj = calc_pen_obj(I, ev.G, ev.E, ev.cost, pen_mult);
                if (nobj > cur_obj + 1e-12) {
                    pi.swap(cand);
                    sync_ls_state(pi, cost, G, E);
                    cur_obj = nobj;
                    any_improved = true;
                }
            }
        }
        return any_improved;
    }

    // N6: Exact K-Slot Non-Adjacent Independent-Set Assignment (Hungarian O(K^3))
    bool vnd_indep_assign(std::vector<int>& pi, int64_t& cost, double& G, double& E, double& cur_obj) {
        int N = I.N;
        if (N < 10) return false;
        bool any_improved = false;
        const int K_TARGET = std::min(24, N / 3);
        const int TRIALS = 4;

        for (int tr = 0; tr < TRIALS && !time_up(); ++tr) {
            // Pick K non-adjacent positions forming a DAG independent set
            // Focus on a window of size ~80 (to keep Smith ratios compatible) or global
            int win_span = (tr % 2 == 0) ? std::min(N, 90) : N;
            int win_start = (win_span < N) ? (int)(rng() % (N - win_span + 1)) : 0;

            std::vector<int> cand_pos;
            cand_pos.reserve(win_span);
            for (int p = win_start; p < win_start + win_span; ++p) cand_pos.push_back(p);
            std::shuffle(cand_pos.begin(), cand_pos.end(), rng);

            std::vector<int> slots;
            slots.reserve(K_TARGET);
            std::vector<uint8_t> forbid_pos(N, 0);
            Bitset chosen_anc, chosen_desc;
            chosen_anc.clear();
            chosen_desc.clear();

            for (int p : cand_pos) {
                if ((int)slots.size() >= K_TARGET) break;
                if (forbid_pos[p]) continue;
                int u = pi[p];
                if (I.has_dag) {
                    if (chosen_anc.test(u) || chosen_desc.test(u)) continue;
                    chosen_anc.or_with(I.anc_bits[u]);
                    chosen_desc.or_with(I.desc_bits[u]);
                }
                slots.push_back(p);
                forbid_pos[p] = 1;
                if (p > 0) forbid_pos[p - 1] = 1;
                if (p + 1 < N) forbid_pos[p + 1] = 1;
            }
            int K = (int)slots.size();
            if (K < 4) continue;
            std::sort(slots.begin(), slots.end());

            std::vector<int> agents(K);
            for (int i = 0; i < K; ++i) agents[i] = pi[slots[i]];

            // Precompute prefix O (excluding chosen slots) and suffix Pin (excluding chosen slots)
            std::vector<uint8_t> is_slot(N, 0);
            for (int p : slots) is_slot[p] = 1;
            std::vector<int64_t> fixed_pO(N + 1, 0), fixed_sP(N + 1, 0);
            for (int i = 0; i < N; ++i) fixed_pO[i + 1] = fixed_pO[i] + (is_slot[i] ? 0 : I.O[pi[i]]);
            for (int i = N - 1; i >= 0; --i) fixed_sP[i] = fixed_sP[i + 1] + (is_slot[i] ? 0 : I.Pin[pi[i]]);

            // Average O and Pin of chosen agents for approximating pairwise chosen-chosen cost
            double avgO = 0.0, avgP = 0.0;
            for (int u : agents) { avgO += (double)I.O[u]; avgP += (double)I.Pin[u]; }
            avgO /= K; avgP /= K;

            double dG_w = (I.U == 0.0) ? 0.0 : (1.0 / (I.Q_sum + G));
            double dE_w = -0.002;
            double dC_w = -(1.0 + (cost > I.B ? pen_mult : 0.0)) * I.inv_B;

            // Build K x K minimization cost matrix (Hungarian minimizes!)
            const double BIG = 1e15;
            std::vector<std::vector<double>> mat(K + 1, std::vector<double>(K + 1, BIG));
            for (int i = 0; i < K; ++i) {
                int u = agents[i];
                // Find valid position bounds for u wrt fixed nodes
                int lo = I.win_l[u], hi = I.win_r[u];
                if (I.has_dag) {
                    for (int k = 0; k < N; ++k) {
                        if (is_slot[k]) continue;
                        if (I.anc_bits[u].test(pi[k])) lo = std::max(lo, k + 1);
                        if (I.desc_bits[u].test(pi[k])) hi = std::min(hi, k - 1);
                    }
                }
                for (int t = 0; t < K; ++t) {
                    int p = slots[t];
                    if (p < lo || p > hi) continue;
                    double g_val = 0.0, r_val = 0.0;
                    if (p > 0) { g_val += I.getS(pi[p - 1], u); r_val += I.getR(pi[p - 1], u); }
                    if (p + 1 < N) { g_val += I.getS(u, pi[p + 1]); r_val += I.getR(u, pi[p + 1]); }
                    double c_val = (double)I.Pin[u] * ((double)I.L0 + (double)fixed_pO[p] + t * avgO)
                                 + (double)I.O[u] * ((double)fixed_sP[p + 1] + (K - 1 - t) * avgP);
                    double profit = dG_w * g_val + dE_w * r_val + dC_w * c_val;
                    mat[i + 1][t + 1] = -profit;
                }
            }

            // Standard O(K^3) Hungarian algorithm (1-based)
            std::vector<double> u_pot(K + 1, 0.0), v_pot(K + 1, 0.0);
            std::vector<int> p_match(K + 1, 0), way(K + 1, 0);
            for (int i = 1; i <= K; ++i) {
                p_match[0] = i;
                int j0 = 0;
                std::vector<double> minv(K + 1, 1e30);
                std::vector<uint8_t> used(K + 1, 0);
                do {
                    used[j0] = 1;
                    int i0 = p_match[j0], j1 = 0;
                    double delta = 1e30;
                    for (int j = 1; j <= K; ++j) {
                        if (!used[j]) {
                            double cur = mat[i0][j] - u_pot[i0] - v_pot[j];
                            if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                            if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                        }
                    }
                    for (int j = 0; j <= K; ++j) {
                        if (used[j]) { u_pot[p_match[j]] += delta; v_pot[j] -= delta; }
                        else { minv[j] -= delta; }
                    }
                    j0 = j1;
                } while (p_match[j0] != 0);
                do {
                    int j1 = way[j0];
                    p_match[j0] = p_match[j1];
                    j0 = j1;
                } while (j0);
            }

            // Reconstruct candidate permutation
            std::vector<int> cand = pi;
            bool diff = false;
            bool ok = true;
            for (int t = 1; t <= K; ++t) {
                int i = p_match[t];
                if (i < 1 || i > K || mat[i][t] >= BIG * 0.5) { ok = false; break; }
                int u = agents[i - 1];
                if (cand[slots[t - 1]] != u) { cand[slots[t - 1]] = u; diff = true; }
            }
            if (!ok || !diff) continue;

            EvalResult ev = full_eval(I, cand);
            if (ev.valid_struct) {
                double nobj = calc_pen_obj(I, ev.G, ev.E, ev.cost, pen_mult);
                if (nobj > cur_obj + 1e-12) {
                    pi.swap(cand);
                    sync_ls_state(pi, cost, G, E);
                    cur_obj = nobj;
                    st.moves_accepted++;
                    any_improved = true;
                }
            }
        }
        return any_improved;
    }

    // Full VND polish
    void local_search(std::vector<int>& pi, const std::string& origin_tag, bool deep = false) {
        int64_t cost;
        double G, E;
        sync_ls_state(pi, cost, G, E);

        if (cost > I.B) {
            double dummy = 0.0;
            for (int iter = 0; iter < 6 && cost > I.B && !time_up(); ++iter) {
                bool imp = vnd_oropt(pi, cost, G, E, dummy, 6, true);
                if (cost > I.B) imp |= vnd_swap(pi, cost, G, E, dummy, true);
                if (!imp) break;
            }
        }

        double cur_obj = calc_pen_obj(I, G, E, cost, pen_mult);
        int oropt_max = deep ? 8 : 4;

        for (int round = 0; round < (deep ? 10 : 5) && !time_up(); ++round) {
            bool imp = false;
            if (vnd_oropt(pi, cost, G, E, cur_obj, oropt_max, false)) {
                imp = true;
                record_candidate(pi, origin_tag == "init" ? "vnd_oropt" : origin_tag);
            }
            if (time_up()) break;
            if (vnd_swap(pi, cost, G, E, cur_obj, false)) {
                imp = true;
                record_candidate(pi, origin_tag == "init" ? "vnd_swap" : origin_tag);
            }
            if (time_up()) break;
            if (vnd_cand_3opt(pi, cost, G, E, cur_obj)) {
                imp = true;
                record_candidate(pi, origin_tag == "init" ? "vnd_3opt" : origin_tag);
            }
            if (time_up()) break;
            if (deep && vnd_block_swap(pi, cost, G, E, cur_obj)) {
                imp = true;
                record_candidate(pi, origin_tag == "init" ? "vnd_bswap" : origin_tag);
            }
            if (time_up()) break;
            if (deep && vnd_indep_assign(pi, cost, G, E, cur_obj)) {
                imp = true;
                record_candidate(pi, origin_tag == "init" ? "vnd_assign" : origin_tag);
            }
            if (!imp) break;
        }
        if (deep && !time_up()) {
            if (vnd_window_dp(pi, cost, G, E, cur_obj)) {
                record_candidate(pi, origin_tag == "init" ? "vnd_dp" : origin_tag);
            }
        }
    }

    // -----------------------------------------------------------------------
    // 3. Crossover Operator A: True Sentinel-Node Directed EAX with Subtour Splicing
    // -----------------------------------------------------------------------
    std::vector<int> crossover_eax(const Individual& A, const Individual& B) {
        st.eax.calls++;
        int N = I.N;
        int NN = N + 1; // sentinel node N connects tail -> N -> head
        std::vector<int> nextA(NN), nextB(NN), prevA(NN), prevB(NN);
        for (int i = 0; i + 1 < N; ++i) {
            nextA[A.pi[i]] = A.pi[i + 1];
            nextB[B.pi[i]] = B.pi[i + 1];
        }
        nextA[A.pi[N - 1]] = N; nextA[N] = A.pi[0];
        nextB[B.pi[N - 1]] = N; nextB[N] = B.pi[0];
        for (int u = 0; u < NN; ++u) {
            prevA[nextA[u]] = u;
            prevB[nextB[u]] = u;
        }

        std::vector<int> posA(NN, 0), posB(NN, 0);
        for (int i = 0; i < N; ++i) { posA[A.pi[i]] = i; posB[B.pi[i]] = i; }

        double rw = (I.U == 0.0) ? I.risk_w_est : (0.002 * (I.Q_sum + A.G));
        auto edge_w = [&](int u, int v) -> double {
            if (u == N || v == N) return 0.0;
            return I.getS(u, v) - rw * I.getR(u, v);
        };

        // Exact decomposition of E_A \triangle E_B into pure alternating AB-cycles!
        // Since both A and B are Hamiltonian cycles on NN vertices, every differing A-edge
        // belongs to a unique closed AB-cycle: u --A--> v <--B-- w --A--> ...
        std::vector<uint8_t> usedA(NN, 0);
        for (int u = 0; u < NN; ++u) {
            if (nextA[u] == nextB[u]) usedA[u] = 1;
        }

        struct ABCycle {
            std::vector<std::pair<int, int>> remA;
            std::vector<std::pair<int, int>> addB;
            double gain_delta = 0.0;
            double avg_pos = 0.0;
        };
        std::vector<ABCycle> cycles;

        for (int start = 0; start < NN; ++start) {
            if (usedA[start]) continue;
            ABCycle cyc;
            int u = start;
            double pos_sum = 0.0;
            int cnt = 0;
            while (!usedA[u]) {
                usedA[u] = 1;
                int v = nextA[u];
                cyc.remA.push_back({u, v});
                cyc.gain_delta -= edge_w(u, v);
                if (u < N) { pos_sum += posA[u]; cnt++; }

                int w = prevB[v];
                cyc.addB.push_back({w, v});
                cyc.gain_delta += edge_w(w, v);
                u = w;
            }
            if (!cyc.remA.empty()) {
                cyc.avg_pos = (cnt > 0) ? (pos_sum / cnt) : 0.0;
                cycles.push_back(std::move(cyc));
            }
        }

        if (cycles.empty()) return A.pi;

        // Select subset of AB-cycles
        std::vector<uint8_t> sel(cycles.size(), 0);
        int strat = rng() % 3;
        int sel_cnt = 0;
        if (strat == 0) {
            // EAX-Single: 1 random AB-cycle (classic surgical EAX-1AB!)
            int idx = rng() % cycles.size();
            sel[idx] = 1; sel_cnt = 1;
        } else if (strat == 1) {
            // EAX-Greedy: positive gain AB-cycles
            for (size_t i = 0; i < cycles.size(); ++i) {
                if (cycles[i].gain_delta > 0.0) { sel[i] = 1; sel_cnt++; }
            }
            if (sel_cnt == 0 || sel_cnt == (int)cycles.size()) {
                std::fill(sel.begin(), sel.end(), 0);
                sel_cnt = 0;
                int idx = rng() % cycles.size();
                sel[idx] = 1; sel_cnt = 1;
            }
        } else {
            // EAX-Block: cycles near a random position
            double center = (double)(rng() % N);
            double rad = 0.12 * N + (rng() % std::max(1, N / 5));
            for (size_t i = 0; i < cycles.size(); ++i) {
                if (std::fabs(cycles[i].avg_pos - center) <= rad) { sel[i] = 1; sel_cnt++; }
            }
            if (sel_cnt == 0 || sel_cnt == (int)cycles.size()) {
                std::fill(sel.begin(), sel.end(), 0);
                sel[rng() % cycles.size()] = 1;
            }
        }

        // Apply selected AB-cycles: 100% degree-preserving (every vertex has in_deg=1, out_deg=1!)
        std::vector<int> nxt = nextA;
        for (size_t i = 0; i < cycles.size(); ++i) {
            if (!sel[i]) continue;
            for (auto [w, v] : cycles[i].addB) nxt[w] = v;
        }

        // Extract all directed subtours on 0..NN-1
        std::vector<int> comp(NN, -1);
        std::vector<std::vector<int>> subtours;
        for (int i = 0; i < NN; ++i) {
            if (comp[i] != -1) continue;
            int cid = (int)subtours.size();
            std::vector<int> tour;
            int u = i;
            while (comp[u] == -1) {
                comp[u] = cid;
                tour.push_back(u);
                u = nxt[u];
            }
            subtours.push_back(std::move(tour));
        }

        if (!I.has_dag && !I.has_win) {
            // True EAX Subtour Merging!
            // Merge smallest subtour into another subtour by best 2-edge splice:
            // Cut (u -> nxt[u]) in small tour and (x -> nxt[x]) in target tour,
            // reconnect u -> nxt[x] and x -> nxt[u]!
            // Wait: we want the merged subtour to respect Smith cost too!
            double cost_w = 0.0;
            if (A.cost > (int64_t)(I.B * 0.25)) {
                cost_w = 30.0 * ((double)A.cost * I.inv_B);
            }
            int num_active = (int)subtours.size();
            while (num_active > 1) {
                // Find smallest active subtour (preferring one without sentinel N)
                int small_id = -1;
                size_t small_sz = (size_t)NN + 1;
                for (int c = 0; c < (int)subtours.size(); ++c) {
                    if (subtours[c].empty()) continue;
                    if (subtours[c].size() < small_sz) {
                        small_sz = subtours[c].size();
                        small_id = c;
                    }
                }
                if (small_id == -1) break;

                int best_u = -1, best_x = -1;
                double best_delta = -1e100;

                // Maintain prv for O(1) lookup
                std::vector<int> prv(NN);
                for (int i = 0; i < NN; ++i) prv[nxt[i]] = i;

                for (int u : subtours[small_id]) {
                    int nu = nxt[u];
                    double rem_u = edge_w(u, nu);
                    auto try_x = [&](int x) {
                        if (comp[x] == small_id) return;
                        int nx = nxt[x];
                        double d = edge_w(u, nx) + edge_w(x, nu) - rem_u - edge_w(x, nx);
                        if (cost_w > 0.0 && u < N && nx < N && x < N && nu < N) {
                            d -= cost_w * (std::fabs(I.smith_rank[u] - I.smith_rank[nx])
                                         + std::fabs(I.smith_rank[x] - I.smith_rank[nu])
                                         - std::fabs(I.smith_rank[u] - I.smith_rank[nu])
                                         - std::fabs(I.smith_rank[x] - I.smith_rank[nx]));
                        }
                        if (d > best_delta) { best_delta = d; best_u = u; best_x = x; }
                    };

                    if (u < N) {
                        for (int y : I.top_out[u]) try_x(prv[y]);
                    }
                    if (nu < N) {
                        for (int x : I.top_in[nu]) try_x(x);
                    }
                    // Also try sentinel N!
                    try_x(N);
                    try_x(prv[N]);
                }

                // Fallback if candidate lists didn't hit another subtour
                if (best_u == -1) {
                    for (int u : subtours[small_id]) {
                        int nu = nxt[u];
                        double rem_u = edge_w(u, nu);
                        for (int x = 0; x < NN; ++x) {
                            if (comp[x] == small_id) continue;
                            int nx = nxt[x];
                            double d = edge_w(u, nx) + edge_w(x, nu) - rem_u - edge_w(x, nx);
                            if (d > best_delta) { best_delta = d; best_u = u; best_x = x; }
                        }
                    }
                }

                if (best_u == -1) break;
                int target_id = comp[best_x];
                int nu = nxt[best_u];
                int nx = nxt[best_x];
                nxt[best_u] = nx;
                nxt[best_x] = nu;

                // Merge small_id into target_id
                for (int v : subtours[small_id]) {
                    comp[v] = target_id;
                    subtours[target_id].push_back(v);
                }
                subtours[small_id].clear();
                num_active--;
            }

            // Unpack single tour starting from nxt[N]
            std::vector<int> pi;
            pi.reserve(N);
            int cur = nxt[N];
            while (cur != N && (int)pi.size() < N) {
                pi.push_back(cur);
                cur = nxt[cur];
            }
            if ((int)pi.size() == N) return pi;
            return A.pi;
        } else {
            // Constrained EAX (DAG and/or Windows):
            // Break sentinel N and any subtour cycles at weakest edge, then run EDF builder
            // that strongly follows EAX edges `nxt[prev]`!
            for (int c = 0; c < (int)subtours.size(); ++c) {
                if (comp[N] == c) continue;
                int worst_u = subtours[c][0];
                double worst_sc = 1e100;
                for (int u : subtours[c]) {
                    double sc = edge_w(u, nxt[u]);
                    if (sc < worst_sc) { worst_sc = sc; worst_u = u; }
                }
                nxt[worst_u] = -1;
            }
            // Remove sentinel N edges
            for (int i = 0; i < N; ++i) if (nxt[i] == N) nxt[i] = -1;

            std::vector<int> indeg(N, 0);
            for (const auto& e : I.edges) indeg[e.second]++;
            std::vector<int> avail;
            avail.reserve(N);
            for (int i = 0; i < N; ++i) if (indeg[i] == 0) avail.push_back(i);

            std::vector<int> cnt_r(N, 0);
            if (I.has_win) for (int i = 0; i < N; ++i) cnt_r[I.win_r[i]]++;

            std::vector<int> pi;
            pi.reserve(N);
            for (int pos = 0; pos < N; ++pos) {
                int max_allowed_r = N - 1;
                if (I.has_win) {
                    int cum = 0;
                    for (int r = pos; r < N; ++r) {
                        cum += cnt_r[r];
                        if (cum >= r - pos + 1) { max_allowed_r = r; break; }
                    }
                }
                int prev = pi.empty() ? -1 : pi.back();
                int pref_next = (prev != -1) ? nxt[prev] : -1;

                int best_idx = -1;
                double best_sc = -1e100;
                for (int idx = 0; idx < (int)avail.size(); ++idx) {
                    int u = avail[idx];
                    if (I.has_win && (I.win_l[u] > pos || I.win_r[u] > max_allowed_r)) continue;
                    double sc = 0.0;
                    if (u == pref_next) {
                        sc += 1e6;
                    } else if (prev != -1) {
                        sc += I.getS(prev, u) - rw * I.getR(prev, u);
                        if (u == A.next_v[prev] || u == B.next_v[prev]) sc += 40.0;
                    }
                    double avg_p = 0.5 * (posA[u] + posB[u]);
                    sc -= 0.15 * std::fabs(avg_p - pos);
                    if (sc > best_sc) { best_sc = sc; best_idx = idx; }
                }
                if (best_idx == -1) {
                    int best_r = N + 1;
                    for (int idx = 0; idx < (int)avail.size(); ++idx) {
                        int u = avail[idx];
                        if (I.win_l[u] <= pos && I.win_r[u] < best_r) { best_r = I.win_r[u]; best_idx = idx; }
                    }
                    if (best_idx == -1) {
                        for (int idx = 0; idx < (int)avail.size(); ++idx) {
                            if (I.win_r[avail[idx]] < best_r) { best_r = I.win_r[avail[idx]]; best_idx = idx; }
                        }
                    }
                }
                int chosen = avail[best_idx];
                avail[best_idx] = avail.back();
                avail.pop_back();
                pi.push_back(chosen);
                if (I.has_win) cnt_r[I.win_r[chosen]]--;
                for (int v : I.adj_out[chosen]) {
                    if (--indeg[v] == 0) avail.push_back(v);
                }
            }
            return pi;
        }
    }

    // -----------------------------------------------------------------------
    // 4. Crossover Operator B: Directed Path Relinking (PR) with Block Moves + Swaps
    // -----------------------------------------------------------------------
    std::vector<int> crossover_pr(const Individual& A, const Individual& B) {
        st.pr.calls++;
        int N = I.N;
        int init_dist = edge_distance(A, B, N);
        if (init_dist < 4) return A.pi;

        std::vector<int> cur = A.pi;
        int64_t cost;
        double G, E;
        sync_ls_state(cur, cost, G, E);

        std::vector<int> best_mid = cur;
        double best_mid_obj = -1e100;
        bool found_mid = false;

        int min_d = std::max(2, init_dist / 5);
        int max_d = std::max(min_d + 1, (init_dist * 4) / 5);

        int max_steps = std::min(N, init_dist);
        for (int step = 0; step < max_steps && !time_up(); ++step) {
            std::vector<int> missing_u;
            missing_u.reserve(N);
            for (int i = 0; i < N - 1; ++i) {
                int u = cur[i];
                int bv = B.next_v[u];
                if (bv != -1 && cur[i + 1] != bv) missing_u.push_back(u);
            }
            if (B.next_v[cur[N - 1]] != -1) missing_u.push_back(cur[N - 1]);
            if (missing_u.empty()) break;

            if (missing_u.size() > 40) {
                std::shuffle(missing_u.begin(), missing_u.end(), rng);
                missing_u.resize(40);
            }

            int best_type = 0; // 1 = oropt, 2 = swap
            int best_l = -1, best_r = -1, best_p = -1;
            double best_sc = -1e100;

            for (int u : missing_u) {
                int v = B.next_v[u];
                int pu = pos_buf[u];
                int pv = pos_buf[v];
                if (pv == pu + 1) continue;

                // Try moving maximal B-aligned block starting at v, or just v, right after u
                int bl = pv, br = pv;
                while (br + 1 < N && B.next_v[cur[br]] == cur[br + 1] && br + 1 != pu) br++;

                for (int try_len = 0; try_len < 2; ++try_len) {
                    int l = bl;
                    int r = (try_len == 0) ? br : bl;
                    if (try_len == 1 && br == bl) break;
                    if (l <= pu && pu <= r) continue;

                    int p = (l > pu) ? (pu + 1) : pu;
                    bool ok = true;
                    int len = r - l + 1;
                    if (p > r) {
                        int shift = p - r;
                        if (I.has_win) {
                            for (int k = l; k <= r; ++k) if (k + shift > I.win_r[cur[k]]) { ok = false; break; }
                            if (ok) for (int k = r + 1; k <= p; ++k) if (k - len < I.win_l[cur[k]]) { ok = false; break; }
                        }
                        if (ok && I.has_dag) {
                            Bitset dX; dX.clear();
                            for (int k = l; k <= r; ++k) dX.or_with(I.desc_bits[cur[k]]);
                            for (int k = r + 1; k <= p; ++k) if (dX.test(cur[k])) { ok = false; break; }
                        }
                        if (ok) {
                            int64_t Ox = prefO[r + 1] - prefO[l], Px = prefP[r + 1] - prefP[l];
                            int64_t Oy = prefO[p + 1] - prefO[r + 1], Py = prefP[p + 1] - prefP[r + 1];
                            int64_t ncost = cost + Oy * Px - Ox * Py;
                            int u_first = cur[l], u_last = cur[r];
                            int u_prev = (l > 0) ? cur[l - 1] : -1;
                            int u_next = (r + 1 < N) ? cur[r + 1] : -1;
                            int vp = cur[p], vp_next = (p + 1 < N) ? cur[p + 1] : -1;
                            double dG = I.getS(vp, u_first), dE = I.getR(vp, u_first);
                            if (u_prev != -1) { dG -= I.getS(u_prev, u_first); dE -= I.getR(u_prev, u_first); }
                            if (u_next != -1) { dG -= I.getS(u_last, u_next); dE -= I.getR(u_last, u_next); }
                            if (u_prev != -1 && u_next != -1) { dG += I.getS(u_prev, u_next); dE += I.getR(u_prev, u_next); }
                            if (vp_next != -1) {
                                dG += I.getS(u_last, vp_next) - I.getS(vp, vp_next);
                                dE += I.getR(u_last, vp_next) - I.getR(vp, vp_next);
                            }
                            double sc = calc_pen_obj(I, G + dG, E + dE, ncost, pen_mult);
                            if (sc > best_sc) { best_sc = sc; best_type = 1; best_l = l; best_r = r; best_p = p; }
                        }
                    } else if (p < l) {
                        int shift = l - p;
                        if (I.has_win) {
                            for (int k = l; k <= r; ++k) if (k - shift < I.win_l[cur[k]]) { ok = false; break; }
                            if (ok) for (int k = p; k < l; ++k) if (k + len > I.win_r[cur[k]]) { ok = false; break; }
                        }
                        if (ok && I.has_dag) {
                            Bitset aX; aX.clear();
                            for (int k = l; k <= r; ++k) aX.or_with(I.anc_bits[cur[k]]);
                            for (int k = p; k < l; ++k) if (aX.test(cur[k])) { ok = false; break; }
                        }
                        if (ok) {
                            int64_t Ox = prefO[r + 1] - prefO[l], Px = prefP[r + 1] - prefP[l];
                            int64_t Oy = prefO[l] - prefO[p], Py = prefP[l] - prefP[p];
                            int64_t ncost = cost + Ox * Py - Oy * Px;
                            int u_first = cur[l], u_last = cur[r];
                            int u_prev = (l > 0) ? cur[l - 1] : -1;
                            int u_next = (r + 1 < N) ? cur[r + 1] : -1;
                            int vp = cur[p], vp_prev = (p > 0) ? cur[p - 1] : -1;
                            double dG = I.getS(u_last, vp), dE = I.getR(u_last, vp);
                            if (u_prev != -1) { dG -= I.getS(u_prev, u_first); dE -= I.getR(u_prev, u_first); }
                            if (u_next != -1) { dG -= I.getS(u_last, u_next); dE -= I.getR(u_last, u_next); }
                            if (u_prev != -1 && u_next != -1) { dG += I.getS(u_prev, u_next); dE += I.getR(u_prev, u_next); }
                            if (vp_prev != -1) {
                                dG += I.getS(vp_prev, u_first) - I.getS(vp_prev, vp);
                                dE += I.getR(vp_prev, u_first) - I.getR(vp_prev, vp);
                            }
                            double sc = calc_pen_obj(I, G + dG, E + dE, ncost, pen_mult);
                            if (sc > best_sc) { best_sc = sc; best_type = 1; best_l = l; best_r = r; best_p = p; }
                        }
                    }
                }

                // Also try swapping cur[pu+1] with cur[pv] (creates u -> v cleanly!)
                if (pu + 1 < N && pu + 1 != pv) {
                    int i = std::min(pu + 1, pv);
                    int j = std::max(pu + 1, pv);
                    int ni = cur[i], nj = cur[j];
                    bool ok = true;
                    if (I.has_win && (j > I.win_r[ni] || i < I.win_l[nj])) ok = false;
                    if (ok && I.has_dag) {
                        for (int k = i + 1; k <= j; ++k) if (I.desc_bits[ni].test(cur[k])) { ok = false; break; }
                        if (ok) for (int k = i; k < j; ++k) if (I.anc_bits[nj].test(cur[k])) { ok = false; break; }
                    }
                    if (ok) {
                        int64_t Oi = I.O[ni], Pi = I.Pin[ni], Oj = I.O[nj], Pj = I.Pin[nj];
                        int64_t Om = prefO[j] - prefO[i + 1], Pm = prefP[j] - prefP[i + 1];
                        int64_t ncost = cost + (Oj - Oi) * Pm - (Pj - Pi) * Om + Oj * Pi - Oi * Pj;
                        double dG = 0.0, dE = 0.0;
                        int ip = (i > 0) ? cur[i - 1] : -1, jn = (j + 1 < N) ? cur[j + 1] : -1;
                        if (j == i + 1) {
                            dG += I.getS(nj, ni) - I.getS(ni, nj);
                            dE += I.getR(nj, ni) - I.getR(ni, nj);
                            if (ip != -1) { dG += I.getS(ip, nj) - I.getS(ip, ni); dE += I.getR(ip, nj) - I.getR(ip, ni); }
                            if (jn != -1) { dG += I.getS(ni, jn) - I.getS(nj, jn); dE += I.getR(ni, jn) - I.getR(nj, jn); }
                        } else {
                            int inxt = cur[i + 1], jprv = cur[j - 1];
                            if (ip != -1) { dG += I.getS(ip, nj) - I.getS(ip, ni); dE += I.getR(ip, nj) - I.getR(ip, ni); }
                            dG += I.getS(nj, inxt) - I.getS(ni, inxt) + I.getS(jprv, ni) - I.getS(jprv, nj);
                            dE += I.getR(nj, inxt) - I.getR(ni, inxt) + I.getR(jprv, ni) - I.getR(jprv, nj);
                            if (jn != -1) { dG += I.getS(ni, jn) - I.getS(nj, jn); dE += I.getR(ni, jn) - I.getR(nj, jn); }
                        }
                        double sc = calc_pen_obj(I, G + dG, E + dE, ncost, pen_mult);
                        if (sc > best_sc) { best_sc = sc; best_type = 2; best_l = i; best_r = j; best_p = 0; }
                    }
                }
            }

            if (best_type == 0) break;
            if (best_type == 1) apply_oropt(cur, best_l, best_r, best_p);
            else std::swap(cur[best_l], cur[best_r]);
            sync_ls_state(cur, cost, G, E);

            int commonA = 0, commonB = 0;
            for (int i = 0; i + 1 < N; ++i) {
                int u = cur[i], v = cur[i + 1];
                if (A.next_v[u] == v) commonA++;
                if (B.next_v[u] == v) commonB++;
            }
            int dA = (N - 1) - commonA;
            int dB = (N - 1) - commonB;
            if (dA >= min_d && dB >= min_d && dA <= max_d) {
                double sc = calc_pen_obj(I, G, E, cost, pen_mult);
                if (sc > best_mid_obj) {
                    best_mid_obj = sc;
                    best_mid = cur;
                    found_mid = true;
                }
            }
            if (dB <= min_d) break;
        }
        return found_mid ? best_mid : cur;
    }

    // -----------------------------------------------------------------------
    // 5. Crossover Operator C: Edge-Union Constructive Crossover (EUX)
    // -----------------------------------------------------------------------
    std::vector<int> crossover_eux(const Individual& A, const Individual& B) {
        st.eux.calls++;
        int N = I.N;
        std::vector<int> posA(N), posB(N);
        for (int i = 0; i < N; ++i) { posA[A.pi[i]] = i; posB[B.pi[i]] = i; }
        double rw = (I.U == 0.0) ? I.risk_w_est : (0.002 * (I.Q_sum + A.G));
        double wA = 0.3 + 0.4 * ((double)(rng() % 1000) / 1000.0);
        double wB = 1.0 - wA;
        double noise = 4.0 + (rng() % 12);
        std::uniform_real_distribution<double> u01(0.0, 1.0);

        std::vector<int> indeg(N, 0);
        for (const auto& e : I.edges) indeg[e.second]++;
        std::vector<int> avail;
        avail.reserve(N);
        for (int i = 0; i < N; ++i) if (indeg[i] == 0) avail.push_back(i);

        std::vector<int> cnt_r(N, 0);
        if (I.has_win) for (int i = 0; i < N; ++i) cnt_r[I.win_r[i]]++;

        std::vector<int> pi;
        pi.reserve(N);
        for (int pos = 0; pos < N; ++pos) {
            int max_allowed_r = N - 1;
            if (I.has_win) {
                int cum = 0;
                for (int r = pos; r < N; ++r) {
                    cum += cnt_r[r];
                    if (cum >= r - pos + 1) { max_allowed_r = r; break; }
                }
            }
            int prev = pi.empty() ? -1 : pi.back();
            int nA = (prev != -1) ? A.next_v[prev] : -1;
            int nB = (prev != -1) ? B.next_v[prev] : -1;

            int best_idx = -1;
            double best_sc = -1e100;
            for (int idx = 0; idx < (int)avail.size(); ++idx) {
                int u = avail[idx];
                if (I.has_win && (I.win_l[u] > pos || I.win_r[u] > max_allowed_r)) continue;
                double sc = 0.0;
                if (prev != -1) {
                    sc += I.getS(prev, u) - rw * I.getR(prev, u);
                    if (u == nA && u == nB) sc += 150.0;
                    else if (u == nA) sc += 85.0 * wA + 20.0;
                    else if (u == nB) sc += 85.0 * wB + 20.0;
                }
                double target_p = wA * posA[u] + wB * posB[u];
                sc -= 0.20 * std::fabs(target_p - pos);
                sc += noise * (u01(rng) - 0.5);
                if (sc > best_sc) { best_sc = sc; best_idx = idx; }
            }
            if (best_idx == -1) {
                int best_r = N + 1;
                for (int idx = 0; idx < (int)avail.size(); ++idx) {
                    int u = avail[idx];
                    if (I.win_l[u] <= pos && I.win_r[u] < best_r) { best_r = I.win_r[u]; best_idx = idx; }
                }
                if (best_idx == -1) {
                    for (int idx = 0; idx < (int)avail.size(); ++idx) {
                        if (I.win_r[avail[idx]] < best_r) { best_r = I.win_r[avail[idx]]; best_idx = idx; }
                    }
                }
            }
            int chosen = avail[best_idx];
            avail[best_idx] = avail.back();
            avail.pop_back();
            pi.push_back(chosen);
            if (I.has_win) cnt_r[I.win_r[chosen]]--;
            for (int v : I.adj_out[chosen]) {
                if (--indeg[v] == 0) avail.push_back(v);
            }
        }
        return pi;
    }

    // -----------------------------------------------------------------------
    // 6. Operator D: Perturbation (Double-Bridge / Worst-Edge Ruin & Reinsert / Kicks)
    // -----------------------------------------------------------------------
    std::vector<int> perturb_solution(const Individual& A) {
        st.perturb.calls++;
        int N = I.N;
        std::vector<int> pi = A.pi;

        int mode = rng() % 3;
        if (mode == 0 && !I.has_dag && !I.has_win && N >= 16) {
            // Double-Bridge 4-opt kick
            int c1 = 1 + (rng() % (N / 4));
            int c2 = c1 + 1 + (rng() % (N / 4));
            int c3 = c2 + 1 + (rng() % (N / 4));
            std::vector<int> npi;
            npi.reserve(N);
            for (int i = 0; i < c1; ++i) npi.push_back(pi[i]);
            for (int i = c2; i < c3; ++i) npi.push_back(pi[i]);
            for (int i = c1; i < c2; ++i) npi.push_back(pi[i]);
            for (int i = c3; i < N; ++i) npi.push_back(pi[i]);
            return npi;
        }

        if (mode == 1 && !I.has_win && N >= 20) {
            // Worst-edge Ruin & Greedy-Best-Reinsert (works with M=0 or DAG!)
            int K = std::min(N / 6, 8 + (int)(rng() % 14));
            double rw = (I.U == 0.0) ? I.risk_w_est : (0.002 * (I.Q_sum + A.G));
            std::vector<std::pair<double, int>> badness;
            badness.reserve(N);
            for (int i = 0; i < N; ++i) {
                double sc = 0.0;
                if (i > 0) sc += I.getS(pi[i - 1], pi[i]) - rw * I.getR(pi[i - 1], pi[i]);
                if (i + 1 < N) sc += I.getS(pi[i], pi[i + 1]) - rw * I.getR(pi[i], pi[i + 1]);
                sc += (double)(rng() % 60); // randomize selection
                badness.push_back({sc, pi[i]});
            }
            std::nth_element(badness.begin(), badness.begin() + K, badness.end());
            std::vector<uint8_t> removed(N, 0);
            std::vector<int> rem_nodes;
            rem_nodes.reserve(K);
            for (int i = 0; i < K; ++i) {
                removed[badness[i].second] = 1;
                rem_nodes.push_back(badness[i].second);
            }
            std::vector<int> cur;
            cur.reserve(N);
            for (int u : pi) if (!removed[u]) cur.push_back(u);
            std::shuffle(rem_nodes.begin(), rem_nodes.end(), rng);

            // Reinsert each removed node at best feasible position (respecting DAG + exact cost/gain/risk)
            for (int u : rem_nodes) {
                int sz = (int)cur.size();
                int lo = 0, hi = sz;
                if (I.has_dag) {
                    for (int i = 0; i < sz; ++i) {
                        if (I.anc_bits[u].test(cur[i])) lo = std::max(lo, i + 1);
                        if (I.desc_bits[u].test(cur[i])) hi = std::min(hi, i);
                    }
                }
                if (lo > hi) { lo = hi; } // fallback shouldn't happen since pi was valid

                // Compute prefix O and suffix P on cur
                std::vector<int64_t> pO(sz + 1, 0), sP(sz + 1, 0);
                for (int i = 0; i < sz; ++i) pO[i + 1] = pO[i] + I.O[cur[i]];
                for (int i = sz - 1; i >= 0; --i) sP[i] = sP[i + 1] + I.Pin[cur[i]];

                double inv_QG = (I.U == 0.0) ? 0.0 : (1.0 / (I.Q_sum + A.G));
                int best_pos = lo;
                double best_sc = -1e100;
                for (int p = lo; p <= hi; ++p) {
                    double dG = 0.0, dE = 0.0;
                    if (p > 0) { dG += I.getS(cur[p - 1], u); dE += I.getR(cur[p - 1], u); }
                    if (p < sz) { dG += I.getS(u, cur[p]); dE += I.getR(u, cur[p]); }
                    if (p > 0 && p < sz) { dG -= I.getS(cur[p - 1], cur[p]); dE -= I.getR(cur[p - 1], cur[p]); }
                    // Cost of inserting u at p: Pin[u]*(L0 + pO[p]) + O[u]*sP[p]
                    int64_t addC = I.Pin[u] * (I.L0 + pO[p]) + I.O[u] * sP[p];
                    double sc = dG * inv_QG - 0.002 * dE - (double)addC * I.inv_B;
                    if (sc > best_sc) { best_sc = sc; best_pos = p; }
                }
                cur.insert(cur.begin() + best_pos, u);
            }
            return cur;
        }

        // Constrained-safe perturbation: apply K random feasible block moves
        int kicks = 4 + (rng() % 8);
        for (int k = 0; k < kicks; ++k) {
            int len = 1 + (rng() % std::min(8, N / 4 + 1));
            int l = rng() % (N - len + 1);
            int r = l + len - 1;

            int max_r = N - 1 - r, max_l = l;
            Bitset dX, aX;
            if (I.has_dag) { dX.clear(); aX.clear(); }
            for (int t = l; t <= r; ++t) {
                int u = pi[t];
                if (I.has_win) {
                    max_r = std::min(max_r, I.win_r[u] - t);
                    max_l = std::min(max_l, t - I.win_l[u]);
                }
                if (I.has_dag) {
                    dX.or_with(I.desc_bits[u]);
                    aX.or_with(I.anc_bits[u]);
                }
            }
            std::vector<int> valid_p;
            for (int p = r + 1; p <= std::min(N - 1, r + max_r); ++p) {
                int vp = pi[p];
                if (I.has_win && (p - I.win_l[vp] < len)) break;
                if (I.has_dag && dX.test(vp)) break;
                valid_p.push_back(p);
            }
            for (int p = l - 1; p >= std::max(0, l - max_l); --p) {
                int vp = pi[p];
                if (I.has_win && (I.win_r[vp] - p < len)) break;
                if (I.has_dag && aX.test(vp)) break;
                valid_p.push_back(p);
            }
            if (!valid_p.empty()) {
                int p = valid_p[rng() % valid_p.size()];
                apply_oropt(pi, l, r, p);
            }
        }
        return pi;
    }

    // -----------------------------------------------------------------------
    // 7. Population Management
    // -----------------------------------------------------------------------
    void add_to_population(Individual&& cand, int pop_size) {
        int N = I.N;
        int min_dist = std::max(3, N / 35);

        int closest_idx = -1;
        int closest_d = N + 1;
        for (int i = 0; i < (int)pop.size(); ++i) {
            int d = edge_distance(cand, pop[i], N);
            if (d < closest_d) { closest_d = d; closest_idx = i; }
        }

        if (closest_d < min_dist) {
            if (cand.obj > pop[closest_idx].obj + 1e-12) {
                pop[closest_idx] = std::move(cand);
            }
            return;
        }

        if ((int)pop.size() < pop_size) {
            pop.push_back(std::move(cand));
            return;
        }

        int worst_idx = -1;
        double worst_obj = 1e100;
        for (int i = 0; i < (int)pop.size(); ++i) {
            if (pop[i].obj < worst_obj) { worst_obj = pop[i].obj; worst_idx = i; }
        }
        if (cand.obj > worst_obj + 1e-12) {
            pop[worst_idx] = std::move(cand);
        }
    }

    std::pair<int, int> select_parents() {
        int P = (int)pop.size();
        auto tourney = [&]() {
            int a = rng() % P;
            int b = rng() % P;
            return (pop[a].obj >= pop[b].obj) ? a : b;
        };
        int p1 = tourney();
        int p2 = tourney();
        for (int t = 0; t < 8 && p2 == p1; ++t) p2 = tourney();
        if (p2 == p1) p2 = (p1 + 1) % P;
        return {p1, p2};
    }

    // -----------------------------------------------------------------------
    // 8. Main Memetic Search Loop
    // -----------------------------------------------------------------------
    void run(const std::vector<int>* init_pi) {
        int N = I.N;
        int POP_SIZE = (N <= 200) ? 32 : 24;

        if (init_pi != nullptr) {
            EvalResult ev = full_eval(I, *init_pi);
            if (ev.valid_struct) {
                if (ev.feasible) {
                    best_pi = *init_pi;
                    best_pts = ev.pts;
                    best_eval = ev;
                    has_feasible = true;
                    std::cerr << std::fixed << std::setprecision(6)
                              << "[0.00s] WARM INIT: " << best_pts
                              << " cost=" << ev.cost << "/" << I.B
                              << " G=" << std::setprecision(1) << ev.G
                              << " E=" << ev.E << "\n";
                }
                Individual ind = make_individual(*init_pi, "init");
                pop.push_back(ind);

                std::vector<int> pol = *init_pi;
                local_search(pol, "init", true);
                add_to_population(make_individual(pol, "init"), POP_SIZE);
            }
        }

        struct InitCfg { double wg, wr, wc, noise; bool sid; };
        std::vector<InitCfg> cfgs = {
            {0.0, 0.0, 100.0, 0.0, true},
            {0.0, 0.0, 100.0, 0.0, false},
            {1.0, I.risk_w_est, 120.0, 2.0, true},
            {1.0, I.risk_w_est, 80.0,  4.0, true},
            {1.0, I.risk_w_est, 50.0,  6.0, false},
            {1.0, I.risk_w_est, 25.0,  8.0, false},
            {1.0, I.risk_w_est, 10.0,  10.0, false},
            {1.0, I.risk_w_est, 0.0,   5.0, false},
            {1.0, I.risk_w_est * 0.5, 60.0, 12.0, true},
            {1.0, I.risk_w_est * 2.0, 60.0, 12.0, false},
        };

        for (int i = 0; i < POP_SIZE && !time_up(time_limit * 0.72); ++i) {
            st.init.calls++;
            std::vector<int> pi;
            if (init_pi != nullptr && i < 12) {
                Individual tmp = pop[0];
                pi = perturb_solution(tmp);
            } else {
                const auto& c = cfgs[i % cfgs.size()];
                double extra_noise = (i >= (int)cfgs.size()) ? (8.0 + (rng() % 25)) : c.noise;
                pi = construct_solution(c.wg, c.wr, c.wc, extra_noise, c.sid);
            }
            local_search(pi, "init", (i < 4));
            add_to_population(make_individual(pi, "init"), POP_SIZE);
        }

        while (pop.size() < 2 && !time_up()) {
            auto pi = construct_solution(1.0, I.risk_w_est, 50.0, 20.0, false);
            local_search(pi, "init", false);
            pop.push_back(make_individual(pi, "init"));
        }

        std::cerr << std::fixed << std::setprecision(2)
                  << "[" << elapsed() << "s] Init pop=" << pop.size()
                  << " best_pts=" << std::setprecision(6) << (has_feasible ? best_pts : 0.0) << "\n";

        int stag = 0;
        double last_best = best_pts;

        while (!time_up(0.15)) {
            st.generations++;
            auto [i1, i2] = select_parents();
            int op_roll = rng() % 100;

            std::vector<int> child_pi;
            std::string op_name;

            if (stag >= 25 && (rng() % 3 == 0)) {
                std::sort(pop.begin(), pop.end(),
                          [](const Individual& a, const Individual& b) { return a.obj > b.obj; });
                int top_idx = rng() % std::min((int)pop.size(), 6);
                child_pi = perturb_solution(pop[top_idx]);
                op_name = "perturb";
            } else if (op_roll < 42) {
                child_pi = crossover_eax(pop[i1], pop[i2]);
                op_name = "eax";
            } else if (op_roll < 78) {
                child_pi = crossover_pr(pop[i1], pop[i2]);
                op_name = "pr";
            } else if (op_roll < 90) {
                child_pi = crossover_eux(pop[i1], pop[i2]);
                op_name = "eux";
            } else {
                child_pi = perturb_solution(pop[i1]);
                op_name = "perturb";
            }

            if (time_up(0.10)) break;

            bool do_deep = (st.generations % 6 == 0);
            local_search(child_pi, op_name, do_deep);
            Individual child = make_individual(child_pi, op_name);
            add_to_population(std::move(child), POP_SIZE);

            if (best_pts > last_best + 1e-11) {
                last_best = best_pts;
                stag = 0;
            } else {
                stag++;
            }

            if (stag > 0 && stag % 40 == 0 && !time_up(0.5)) {
                if (has_feasible) {
                    std::vector<int> bp = best_pi;
                    local_search(bp, "vnd_dp", true);
                    add_to_population(make_individual(bp, "vnd_dp"), POP_SIZE);
                }
                std::sort(pop.begin(), pop.end(),
                          [](const Individual& a, const Individual& b) { return a.obj > b.obj; });
                for (int r = 0; r < 2 && !time_up(0.5); ++r) {
                    const auto& c = cfgs[rng() % cfgs.size()];
                    auto pi = construct_solution(c.wg, c.wr, c.wc, 15.0 + (rng() % 30), (rng() & 1));
                    local_search(pi, "init", false);
                    if ((int)pop.size() >= POP_SIZE) pop.pop_back();
                    pop.push_back(make_individual(pi, "init"));
                }
            }
        }

        std::cerr << std::fixed << std::setprecision(6)
                  << "SUMMARY gens=" << st.generations
                  << " moves_chk=" << st.moves_checked
                  << " moves_acc=" << st.moves_accepted
                  << " best_pts=" << (has_feasible ? best_pts : 0.0)
                  << " | gain_by_op:"
                  << " init=" << st.init.gain_pts << "(" << st.init.improvements << ")"
                  << " oropt=" << st.vnd_oropt.gain_pts << "(" << st.vnd_oropt.improvements << ")"
                  << " swap=" << st.vnd_swap.gain_pts << "(" << st.vnd_swap.improvements << ")"
                  << " 3opt=" << st.vnd_3opt.gain_pts << "(" << st.vnd_3opt.improvements << ")"
                  << " bswap=" << st.vnd_bswap.gain_pts << "(" << st.vnd_bswap.improvements << ")"
                  << " dp=" << st.vnd_dp.gain_pts << "(" << st.vnd_dp.improvements << ")"
                  << " assign=" << st.vnd_assign.gain_pts << "(" << st.vnd_assign.improvements << ")"
                  << " eax=" << st.eax.gain_pts << "(" << st.eax.improvements << "/" << st.eax.calls << ")"
                  << " pr=" << st.pr.gain_pts << "(" << st.pr.improvements << "/" << st.pr.calls << ")"
                  << " eux=" << st.eux.gain_pts << "(" << st.eux.improvements << "/" << st.eux.calls << ")"
                  << " perturb=" << st.perturb.gain_pts << "(" << st.perturb.improvements << "/" << st.perturb.calls << ")"
                  << "\n";
    }
};

} // namespace oracle

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: ./oracle INPUT SECONDS [INIT_SOLUTION_FILE]\n";
        return 1;
    }
    std::string input_path = argv[1];
    double seconds = std::atof(argv[2]);
    if (seconds <= 0.0) seconds = 1.0;

    oracle::Instance inst;
    if (!inst.load(input_path)) {
        std::cerr << "Failed to load instance: " << input_path << "\n";
        return 1;
    }

    std::vector<int> init_pi;
    const std::vector<int>* init_ptr = nullptr;
    if (argc >= 4) {
        std::ifstream fin(argv[3]);
        if (fin.is_open()) {
            int x;
            while (fin >> x) init_pi.push_back(x - 1);
            if ((int)init_pi.size() == inst.N) {
                init_ptr = &init_pi;
            }
        }
    }

    oracle::Solver solver(inst, seconds);
    solver.run(init_ptr);

    std::vector<int> out_pi;
    if (solver.has_feasible) {
        out_pi = solver.best_pi;
    } else if (init_ptr != nullptr) {
        out_pi = *init_ptr;
    } else if (!solver.pop.empty()) {
        int best_i = 0;
        for (int i = 1; i < (int)solver.pop.size(); ++i) {
            if (solver.pop[i].cost < solver.pop[best_i].cost) best_i = i;
        }
        out_pi = solver.pop[best_i].pi;
    } else {
        out_pi = solver.construct_solution(0.0, 0.0, 100.0, 0.0, true);
    }

    for (int i = 0; i < inst.N; ++i) {
        if (i) std::cout << ' ';
        std::cout << (out_pi[i] + 1);
    }
    std::cout << '\n';
    return 0;
}
