// Quick minimum-feasible-cost estimator (purely minimizes Cost subject to DAG + windows)
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using i64 = int64_t;
static constexpr int MAXN = 505;
int N, M, L[MAXN], R[MAXN];
i64 L0, B, O[MAXN], P[MAXN], Po[MAXN];
std::vector<int> aout[MAXN], ain[MAXN];
int main(int argc, char** argv) {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    if (!(std::cin >> N >> L0 >> B)) return 1;
    std::string s;
    for (int i = 0; i < N; ++i) std::cin >> s >> O[i] >> P[i] >> Po[i];
    for (int i = 0; i < N * N * 2; ++i) std::cin >> s;
    std::cin >> M;
    for (int i = 0; i < M; ++i) { int u, v; std::cin >> u >> v; --u; --v; aout[u].push_back(v); ain[v].push_back(u); }
    for (int i = 0; i < N; ++i) std::cin >> L[i] >> R[i];
    auto eval_c = [&](const std::vector<int>& pi){
        i64 x = L0, c = 0;
        for (int a : pi) { c += P[a]*x + Po[a]*O[a]; x += O[a]; }
        return c;
    };
    std::vector<int> pi(N), best_pi; i64 best_c = (1LL<<62);
    if (argc >= 2) {
        FILE* f = fopen(argv[1], "r");
        if (f) {
            for (int k = 0; k < N; ++k) { int x; if (fscanf(f, "%d", &x) != 1) break; pi[k] = x - 1; }
            fclose(f);
            std::vector<int> pos(N);
            for (int k = 0; k < N; ++k) pos[pi[k]] = k + 1;
            i64 cur_c = eval_c(pi);
            bool imp = true;
            while (imp) {
                imp = false;
                std::vector<i64> pO(N+1,0), pP(N+1,0);
                for (int k = 1; k <= N; ++k) { pO[k] = pO[k-1] + O[pi[k-1]]; pP[k] = pP[k-1] + P[pi[k-1]]; }
                for (int a = 1; a <= N; ++a) {
                    int u = pi[a-1], lo = L[u], hi = R[u];
                    for (int p : ain[u]) lo = std::max(lo, pos[p]+1);
                    for (int v : aout[u]) hi = std::min(hi, pos[v]-1);
                    int bc = a; i64 bdc = 0;
                    for (int c = lo; c <= hi; ++c) if (c != a) {
                        int x = c>a?a:c, y = c>a?a:a-1, z = c>a?c:a;
                        bool okw = true; int lB = z-y, lA = y-x+1;
                        for (int k=x; k<=y; ++k) if (k+lB<L[pi[k-1]] || k+lB>R[pi[k-1]]) { okw=false; break; }
                        if (!okw) continue;
                        for (int k=y+1; k<=z; ++k) if (k-lA<L[pi[k-1]] || k-lA>R[pi[k-1]]) { okw=false; break; }
                        if (!okw) continue;
                        i64 dc = (pO[z]-pO[y])*(pP[y]-pP[x-1]) - (pO[y]-pO[x-1])*(pP[z]-pP[y]);
                        if (dc < bdc) { bdc = dc; bc = c; }
                    }
                    if (bc != a) {
                        int x = bc>a?a:bc, y = bc>a?a:a-1, z = bc>a?bc:a;
                        std::rotate(pi.begin()+x-1, pi.begin()+y, pi.begin()+z);
                        for (int k = x; k <= z; ++k) { pos[pi[k-1]] = k; pO[k]=pO[k-1]+O[pi[k-1]]; pP[k]=pP[k-1]+P[pi[k-1]]; }
                        cur_c += bdc; imp = true;
                    }
                }
                for (int a = 1; a <= N; ++a) {
                    int u = pi[a-1], hi = R[u];
                    for (int v : aout[u]) hi = std::min(hi, pos[v]-1);
                    for (int b = a+1; b <= hi; ++b) {
                        int v = pi[b-1];
                        if (b > R[u] || a < L[v]) continue;
                        bool okd = true;
                        for (int w : aout[u]) if (pos[w] <= b) { okd=false; break; }
                        if (!okd) continue;
                        for (int w : ain[v]) if (pos[w] >= a) { okd=false; break; }
                        if (!okd) continue;
                        i64 oM = pO[b-1]-pO[a], pM = pP[b-1]-pP[a];
                        i64 dc = (O[v]-O[u])*pM + (P[u]-P[v])*oM + O[v]*P[u] - O[u]*P[v];
                        if (dc < 0) {
                            std::swap(pi[a-1], pi[b-1]); pos[pi[a-1]]=a; pos[pi[b-1]]=b;
                            for (int k=a; k<=b; ++k) { pO[k]=pO[k-1]+O[pi[k-1]]; pP[k]=pP[k-1]+P[pi[k-1]]; }
                            cur_c += dc; imp = true; u = pi[a-1];
                        }
                    }
                }
            }
            std::cout << std::fixed << std::setprecision(4) << (double)cur_c / B << "\n";
            return 0;
        }
    }
    return 1;
}
