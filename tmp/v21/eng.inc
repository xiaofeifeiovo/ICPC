double sa_bt(State& st, Rng& rng) {
  const int *pi = st.pi, *pos = st.pos; VD ng;
  auto pci = [&](int u) { return pos[cand_in[u][rng.pick_cand(cand_in_cnt[u])]]; };
  auto pco = [&](int u) { return pos[cand_out[u][rng.pick_cand(cand_out_cnt[u])]]; };
  double bt = max(top_edge_gain * 0.55, w_spread * 0.7), f0 = fast_obj(st.G, st.E, st.cost);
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
  return clamp(bt, 8e-5, 0.04);
}
// Candidate 3-cut engine: threshold scans for annealing, best-improvement scans for the large-step chain.
// Arc weights are int16 multiples of 1/sc, so everything the scans touch stays in L2.
struct CE { int w, v; };
static int16_t WS[MAXN + 1][MAXN + 3];
static CE cc[2][MAXN + 1][13];
static int nc[2][MAXN + 1];
static float LG[4096];
struct Eng {
  int pi[MAXN + 2], pos[MAXN + 1], kk;
  struct PP { double o, p; } pp[MAXN + 2]; i64 cost = 0, es = 0; double al = 0, h0 = 0, pen = 1.0, sc = 0, ib = 0; int sv[MAXN + 1], pb[16], ru[MAXN + 1], cv[MAXN + 1];
  double th = 0; int cnt = 0, ba = 0, bb = 0, bc = 0, xn = 3, sl = 0; double bf = 0; bool grd = envd("GRD", 0) > 0, fi = envd("FI", 0) > 0; bool bst = false, sw = false; int wl = 3, wls = 0;
  int q[2048], qh = 0, qt = 0; bool inq[MAXN + 1]; int jr[3000], jn = -1;
  Rng& rng; u64 evals = 0, moves = 0;
  explicit Eng(Rng& r) : rng(r) { memset(inq, 0, sizeof(inq)); if (LG[0] == 0.0f) for (int i = 0; i < 4096; ++i) LG[i] = (float)log((i + 0.5) / 4096); }
  inline double lgr() { return LG[rng.u64n() >> 52]; }
  inline double h(double c) const { c *= invB; return (c + max(0.0, c - 1.0) * pen) * sc; }
  inline double val() const { return (double)es - h((double)cost); }
  // Sinkhorn duals shift every arc weight; the total over a Hamiltonian path stays constant.
  NOINL void weights(double a, bool full) {
    static double du[MAXN + 1], dv[MAXN + 1];
    al = a;
    if (full) {
      static double km[MAXN + 1][MAXN + 1], rmx[MAXN + 1];
      double cb = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb) * invB;
      double cp = (cb > 0.10) ? min(3.5, sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))) : 0.02;
      double s1 = 0, s2 = 0; int cn = 0;
      for (int u = 0; u < N; ++u) {
        double mx = -1e30;
        for (int v = 0; v < N; ++v) if (!forbid_adj[u][v]) { double w = e_val(u, v, al) - cp * cmix[u][v]; km[u][v] = w; mx = max(mx, w); s1 += w; s2 += w * w; ++cn; }
        else km[u][v] = -1e30;
        rmx[u] = mx;
      }
      if (!sinkhorn_duals(N, km, rmx, s1, s2, cn, du, dv, false)) for (int i = 0; i < N; ++i) du[i] = dv[i] = 0;
      du[N] = accumulate(du, du + N, 0.0) / N; dv[N] = accumulate(dv, dv + N, 0.0) / N;
      double m = 1e-9;
      for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v) if (!forbid_adj[u][v]) m = max(m, fabs(e_val(u, v, al) - du[u] - dv[v]));
      sc = 16000.0 / m;
    }
    for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v)
      WS[u][v] = (int16_t)lrint(max(-32000.0, (((u == N || v == N) ? 0.0 : (forbid_adj[u][v] ? -1.0 : e_val(u, v, al))) - du[u] - dv[v]) * sc));
    for (int d = 0; d < 2; ++d) for (int u = 0; u < N; ++u) {
      int m = min(kk, d ? cand_in_cnt[u] : cand_out_cnt[u]), k = 0; CE* c = cc[d][u];
      for (; k < m; ++k) { int v = (d ? cand_in : cand_out)[u][k]; c[k] = {d ? WS[v][u] : WS[u][v], v}; }
      c[k++] = {d ? WS[N][u] : WS[u][N], N}; nc[d][u] = k;
    }
    resv();
  }
  void resv() { es = 0; for (int k = 0; k <= N; ++k) es += sv[pi[k]] = WS[pi[k]][pi[k + 1]]; }
  NOINL void load(const int* a) {
    copy_pi(pi, a); i64 g, e; eval_raw(pi, g, e, cost); pp[0] = {0, 0}; pos[N] = 0; fix(1, N); resv();
  }
  inline void fix(int lo, int hi) { double x = pp[lo - 1].o, y = pp[lo - 1].p; for (int k = lo; k <= hi; ++k) { int a = pi[k]; pos[a] = k; pp[k] = {x += (double)O[a], y += (double)P[a]}; } }
  inline void push(int u) { if (u < N && !inq[u]) { inq[u] = true; q[qt++ & 2047] = u; } }
  bool can(int a, int b, int c) const {
    if (no_constraints) return true;
    int lx = b - a + 1, ly = c - b;
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    if (lx <= ly) { for (int k = a; k <= b; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw > b && pw <= c) return false; } }
    else { for (int k = b + 1; k <= c; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= a && pw <= b) return false; } }
    return true;
  }
  inline double dc(int i, int j, int k) const { const PP &a = pp[i], &b = pp[j], &c = pp[k]; return (c.o - b.o) * (b.p - a.p) - (b.o - a.o) * (c.p - b.p); }
  NOINL void app(int a, int b, int c, bool ps) {
    int x = pi[a - 1], y = pi[a], z = pi[b], w = pi[b + 1], p = pi[c], r = pi[c + 1];
    cost += (i64)dc(a - 1, b, c);
    es -= sv[x] + sv[p] + sv[z]; sv[x] = WS[x][w]; sv[p] = WS[p][y]; sv[z] = WS[z][r]; es += sv[x] + sv[p] + sv[z];
    rotate(pi + a, pi + b + 1, pi + c + 1); fix(a, c); ++moves;
    if (ps) { push(x); push(y); push(z); push(w); push(p); push(r); }
    if (jn >= 0 && jn < 2997) { jr[jn++] = a; jr[jn++] = a + c - b - 1; jr[jn++] = c; }
  }
  // Total gain of cutting after i < j < k; g holds the arc part.
  inline void ev(int g, int i, int j, int k, bool ok) {
    double f = g + h0 - h((double)cost + dc(i, j, k));
    if ((f > th) & ok) { if ((!grd || !cnt || f > bf) && can(i + 1, j, k)) { if (bst || grd || !cnt || !rng.ri(cnt + 1)) { ba = i + 1; bb = j; bc = k; sw = false; bf = f; if (bst) th = f; } ++cnt; } }
  }
  // d = 0: new arc u -> y; d = 1: new arc y -> u. sl bounds the partial sums.
  inline void scan(int u, int d) {
    int p1 = pos[u] - d, a = pi[p1], z = pi[p1 + 1], o1 = sv[a] + sl, s1[16], n1 = 0;
    const CE* c = cc[d][u];
    for (int k = 0, n = nc[d][u]; k < n; ++k) { s1[n1] = k; n1 += c[k].w - pb[k] > o1; }
    for (int x = 0; x < n1; ++x) {
      int k = s1[x], y = c[k].v, p2 = d ? pos[y] : (y == N ? N : pos[y] - 1); // cut after p2
      int t = pi[p2 + d]; if (p2 == p1 || t == N) continue;
      int g2 = c[k].w - pb[k] - sv[a] - sv[pi[p2]], o2 = sl - g2, s2[16], n2 = 0, lo = min(p1, p2), hi = max(p1, p2); bool out = (p1 < p2) != (d == 1);
      const CE* e = cc[d][t];
      for (int m = 0, n = nc[d][t]; m < n; ++m) { s2[n2] = m; n2 += e[m].w - pb[m] > o2; }
      for (int r = 0; r < n2; ++r) {
        int m = s2[r], w = e[m].v, p3 = d ? pos[w] : (w == N ? N : pos[w] - 1), v = pi[p3], i = min(lo, p3), j = max(hi, p3);
        bool ok = out ? (p3 < lo) | (p3 > hi) : (p3 > lo) & (p3 < hi);
        ev(g2 + e[m].w - pb[m] - sv[v] + (d ? WS[a][pi[p3 + 1]] : WS[v][z]), i, p1 + p2 + p3 - i - j, j, ok);
      }
      evals += n2 + 2 * xn;
      // third cuts next to the first two
      const int16_t* wr = WS[d ? a : t]; int cl = d ? t : z;
      auto one = [&](int p3, int i, int j, int l) { int v = pi[p3]; ev(g2 + wr[pi[p3 + 1]] + WS[v][cl] - sv[v], i, j, l, true); };
      if (out) {
        for (int l = hi + 1, f = min(N, hi + xn); l <= f; ++l) one(l, lo, hi, l);
        for (int l = lo - 1, f = max(0, lo - xn); l >= f; --l) one(l, l, lo, hi);
      } else {
        int f = min(hi - 1, lo + xn); for (int l = lo + 1; l <= f; ++l) one(l, lo, l, hi);
        for (int l = hi - 1, f2 = max(f + 1, hi - xn); l >= f2; --l) one(l, lo, l, hi);
      }
    }
  }
  // Exchange equal-length blocks [a, a+l-1] and [c, c+l-1]: everything between keeps its position.
  bool cans(int a, int l, int c) const {
    if (no_constraints) return true;
    int f = c + l - 1, s = c - a;
    for (int k = 0; k < l; ++k) if (pi[a + k] == N || a + k + s > R[pi[a + k]] || a + k < L[pi[c + k]]) return false;
    for (int k = a; k < a + l; ++k) for (int w : tout[pi[k]]) { int pw = pos[w]; if (pw >= a + l && pw <= f) return false; }
    for (int k = c; k <= f; ++k) for (int w : tin[pi[k]]) { int pw = pos[w]; if (pw >= a && pw < c) return false; }
    return true;
  }
  inline void swp(int u, int d) {
    const CE* e = cc[d][u]; int x = d ? pos[u] - 1 : pos[u] + 1, o1 = (d ? sv[pi[x]] : sv[u]) + sl;
    if (x < 1 || x > N) return;
    for (int k = 0, n = nc[d][u]; k < n; ++k) if (e[k].w - pb[k] > o1 && e[k].v != N) {
      int y = pos[e[k].v], a0 = min(x, y), c0 = max(x, y);
      for (int l = 1; l <= wl; ++l) {
        int a = d ? a0 - l + 1 : a0, c = d ? c0 - l + 1 : c0; if (c - a <= l || a < 1 || c + l - 1 > N) break;
        int p = pi[a - 1], f = pi[a], g = pi[a + l - 1], m = pi[a + l], q2 = pi[c - 1], r = pi[c], t = pi[c + l - 1], z = pi[c + l];
        int w = WS[p][r] + WS[t][m] + WS[q2][f] + WS[g][z] - sv[p] - sv[g] - sv[q2] - sv[t] - pb[k];
        const PP &A = pp[a - 1], &B = pp[a + l - 1], &C = pp[c - 1], &D = pp[c + l - 1];
        double oa = B.o - A.o, pa = B.p - A.p, om = C.o - B.o, pm = C.p - B.p, oc = D.o - C.o, pc = D.p - C.p;
        double v = w + h0 - h((double)cost + oc * (pm + pa) + om * pa - oa * (pm + pc) - om * pc); ++evals;
        if (v > th && (bst || !cnt || !rng.ri(cnt + 1)) && cans(a, l, c)) { ba = a; bb = l; bc = c; ++cnt; sw = true; if (bst) th = v; }
      }
    }
  }
  void go(bool ps) { // apply the chosen move
    if (sw) { app(ba, ba + bb - 1, bc + bb - 1, ps); app(ba, bc - 1 - bb, bc + bb - 1 - bb, ps); sw = false; }
    else app(ba, bb, bc, ps);
  }
  bool rot(double t, int hm) { // random local rotation
    int l = rng.rr(2, min(N, hm)), p = rng.rr(1, N - l + 1), b = rng.rr(p, p + l - 2), c = p + l - 1, x = pi[p - 1], z = pi[b], y = pi[c];
    double g = WS[x][pi[b + 1]] + WS[y][pi[p]] + WS[z][pi[c + 1]] - sv[x] - sv[z] - sv[y] - (h((double)cost + dc(p - 1, b, c)) - h((double)cost));
    if (g <= t || !can(p, b, c)) return false;
    app(p, b, c, false); return true;
  }
  void ls() {
    bst = true; sl = 0;
    while (qh != qt) {
      int u = q[qh++ & 2047]; inq[u] = false;
      for (int g = 0; g < 50; ++g) { th = 1e-3; ba = 0; h0 = h((double)cost); scan(u, 0); if (!fi || !ba) scan(u, 1); if (wls) { swp(u, 0); swp(u, 1); } if (!ba) break; go(true); }
    }
    bst = false;
  }
  void undo() { int n = jn; jn = -1; while (n > 0) { n -= 3; app(jr[n], jr[n + 1], jr[n + 2], false); } }
};
static double EV_[32];
NOINL void run_eng(State& st, double t1, double t2, Rng& rng) {
  static double KK = envd("TK", 6), MG = envd("TMG", 0.25), T0 = envd("TT0", 0.3), T1 = envd("TT1", 0.1), HM = envd("THM", 32), VERB = envd("VERB", 0), RN = envd("TRN", 1), XR = envd("TXR", 6), RB = envd("TRB", 1), LK = envd("LK", 6), LXR = envd("LXR", 6), LT0 = envd("LT0", 0.1), LT1 = envd("LT1", 0.03), LEN = envd("OLEN", 4);
  double ts = elapsed_sec(), dur = t1 - ts, bt = sa_bt(st, rng);
  static Eng o(rng); o.kk = (int)KK; o.xn = (int)XR / 2; o.pen = st.cost > B ? 8.0 : 1.0 + mu_lam;
  copy_pi(o.pi, st.pi); o.weights(g_alpha(st.G), true); o.load(st.pi);
  static double TRG = envd("TRG", 3), LB = envd("LB", 1), KB = envd("KB", 1); int wp = (int)(1000 * (dense_pins ? envd("PSD", 0.8) : envd("PS", 0))); o.wl = (int)envd("WL", 3); o.wls = (int)(dense_pins ? envd("WLSD", 1) : envd("WLS", 0));
  double T = 0, lb = -1e30; int gs = 0, gc = 0, rn = (int)RN; i64 og = st.G; u64 it = 0, ac = 0, tot = 0; int seg = 0;
  Arr sn; bool sd = false;
  auto flush = [&]() { if (sd) { sd = false; i64 g, e, c; eval_raw(sn.data(), g, e, c); try_best(sn.data(), g, e, c); } };
  auto snap = [&]() { if (o.cost <= B) { double f = (double)o.es - invB * o.sc * o.cost; if (f > lb) { lb = f; copy_pi(sn.data(), o.pi); sd = true; } } };
  auto chk = [&]() { // follow the drift of 1/(Q+G)
    flush(); i64 g, e, c; eval_raw(o.pi, g, e, c); double a = g_alpha(g);
    static double AF = envd("AF", 0.12), AC = envd("AC", 0.02), AL = envd("AL", 0.02); static int nf = 0, nl = 0; static struct Z { ~Z() { if (envd("VERB", 0) > 0) fprintf(stderr, "full=%d cheap=%d\n", nf, nl); } } zz;
    if (llabs(g - og) > max(5000LL, (i64)((Q_s + og) * AF))) { ++nf; og = g; rebuild_candidates(a); o.weights(a, true); lb = -1e30; }
    else if (fabs(a / o.al - 1) > (ts > t1 - 1e-9 ? AL : AC)) { ++nl; o.weights(a, false); lb = -1e30; }
    else o.resv();
  };
  if (dur > 0.01) for (;; ++it) {
    if ((it & 127) == 0) {
      double nw = elapsed_sec(); if (nw >= t1) break;
      static double GAM = envd("GAM", 1); double pr = (nw - ts) / dur; T = bt * T0 * pow(T1 / T0, pow(pr, GAM)); flush();
      for (int k = 0; k < 16; ++k) o.pb[k] = (int)(T * o.sc * RB * log(1.0 + k));
      if (VERB && pr >= (seg + 1) * 0.1) { ++seg; i64 g, e, c; eval_raw(o.pi, g, e, c); fprintf(stderr, "pr%.2f T=%.2e it=%llu acc%%=%.2f ev/it=%.1f pen=%.2f cur=%.4f best=%.4f\n", pr, T, it - tot, 100.0 * ac / (it - tot), (double)o.evals / (it - tot), o.pen, (double)compute_pts(g, e, c), (double)best_pts); tot = it; o.evals = 0; ac = 0; }
      if (gc >= 64) {
        double fr = (double)gs / gc; gs = gc = 0;
        if (pr > 0.88 ? (fr > 0.0 || o.cost > B) : fr > 0.3) o.pen = min(1e6, o.pen * (pr > 0.88 ? 1.6 : 1.25));
        else if (fr < 0.08 && o.cost >= fB(0.97)) o.pen = max(0.25, o.pen * 0.85);
      }
      if ((it & 1023) == 0) chk();
    }
    ++gc; gs += o.cost > B;
    double t = T * o.sc * o.lgr(); o.th = t; o.cnt = o.ba = 0; o.h0 = o.h((double)o.cost); o.sl = (int)(t - MG * T * o.sc);
    int uu = rng.ri(N); for (int q = 0; q < TRG; ++q) { int u2 = rng.ri(N), dd = it & 1; auto rg = [&](int x) { return cc[dd][x][0].w - o.sv[dd ? o.pi[o.pos[x] - 1] : x]; }; if (rg(u2) > rg(uu)) uu = u2; }
    if (rng.ri(1000) < wp) o.swp(uu, it & 1); else o.scan(uu, it & 1);
    bool mv = o.ba > 0; if (mv) { o.go(false); ++ac; }
    for (int k = 0; k < rn; ++k) mv |= o.rot(T * o.sc * o.lgr(), (int)HM);
    if (mv) snap();
  }
  chk();
  if (VERB) fprintf(stderr, "th end %.3f its=%.0fK/s best=%.4f val=%.6f\n", elapsed_sec(), it / max(1e-9, dur) / 1e3, (double)best_pts, o.val());
  // Large-step chain: swap two short blocks around a third, repair locally, accept or undo.
  ts = elapsed_sec(); dur = t2 - ts;
  if (dur > 0.01) {
    if ((LB > 0 || o.cost > B) && has_best) o.load(best_pi.data());
    { i64 g, e, c; eval_raw(o.pi, g, e, c); og = g; static double LSF = envd("LSF", 0); if (LSF > 0) rebuild_candidates(g_alpha(g)); o.kk = (int)LK; o.weights(g_alpha(g), LSF > 0); }
    o.xn = (int)LXR / 2; memset(o.pb, 0, sizeof(o.pb)); if (o.cost <= B) o.pen = max(o.pen, 4.0);
    for (int k = 1; k <= N; ++k) o.push(o.pi[k]);
    o.ls(); lb = -1e30; snap(); flush();
    if (has_best && o.val() < -1e29) o.load(best_pi.data());
    if (VERB) fprintf(stderr, "ls %.3f best=%.4f\n", elapsed_sec(), (double)best_pts);
    double cf = o.val(); u64 na = 0, nz = 0; o.evals = o.moves = 0; seg = 0;
    for (it = 0;; ++it) {
      if ((it & 31) == 0) {
        double nw = elapsed_sec(); if (nw >= t2) break;
        T = bt * LT0 * pow(LT1 / LT0, (nw - ts) / dur); flush();
        if ((it & 1023) == 0) { chk(); cf = o.val(); }
        if (VERB && nw - ts >= (seg + 1) * 0.2 * dur) { ++seg; i64 g, e, c; eval_raw(o.pi, g, e, c); fprintf(stderr, "ls T=%.2e it=%llu acc%%=%.2f nz%%=%.2f ev/it=%.1f mv/it=%.2f cur=%.4f best=%.4f\n", T, it, 100.0 * na / it, 100.0 * nz / it, (double)o.evals / it, (double)o.moves / it, (double)compute_pts(g, e, c), (double)best_pts); }
      }
      int l1 = rng.rr(1, (int)LEN), l2 = rng.rr(1, (int)LEN), l3 = rng.rr(1, (int)LEN), n = l1 + l2 + l3; if (n > N) continue;
      int a = rng.rr(1, N - n + 1);
      for (int q = 0; q < KB; ++q) { int a2 = rng.rr(1, N - n + 1); auto rg = [&](int x) { auto r1 = [&](int p) { int v = o.pi[p]; return v == N ? 0 : cc[0][v][0].w - o.sv[v]; }; return r1(x - 1) + r1(x + l1 - 1) + r1(x + l1 + l2 - 1) + r1(x + n - 1); }; if (rg(a2) > rg(a)) a = a2; }
      int c = a + n - 1;
      if (!o.can(a, a + l1 - 1, c)) continue;
      o.jn = 0; o.app(a, a + l1 - 1, c, true);
      if (!o.can(a, a + l2 - 1, a + l2 + l3 - 1)) { o.undo(); while (o.qh != o.qt) o.inq[o.q[o.qh++ & 2047]] = false; continue; }
      o.app(a, a + l2 - 1, a + l2 + l3 - 1, true);
      o.ls();
      double nf = o.val(), d = nf - cf; nz += fabs(d) > 1e-3;
      if (o.jn >= 2997 || d >= 0 || d > T * o.sc * o.lgr()) { cf = nf; ++na; o.jn = -1; snap(); }
      else o.undo();
    }
    flush();
    if (VERB) fprintf(stderr, "ls end it=%.1fK/s best=%.4f\n", it / dur / 1e3, (double)best_pts);
  }
  if (has_best && best_cost >= fB(0.94)) mu_lam = clamp(0.5 * mu_lam + 0.5 * o.pen, 0.0, 200.0); else mu_lam *= 0.5;
  (void)EV_;
}
