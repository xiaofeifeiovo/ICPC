bool partition_crossover(const int* pA, const int* pB, double alpha);
// Main optimizer: threshold annealing over 3-cut block exchanges, then a
// large-step chain (small double bridge, local repair, accept or undo).
// Arc weights are int16 multiples of 1/sc after a Sinkhorn dual shift, which
// leaves the order of permutations intact and keeps the scans inside L2.
struct Arc { int w, v; };
static int16_t WS[MAXN + 1][MAXN + 3];
static Arc cands[2][MAXN + 1][24];
static int cand_n[2][MAXN + 1];
static float log_tab[4096];
struct Eng {
  struct Pre { double o, p; };
  int pi[MAXN + 2], pos[MAXN + 1], sv[MAXN + 1]; Pre pre[MAXN + 2];
  i64 cost = 0, es = 0; double al = 0, h0 = 0, pen = 1.0, sc = 0, ib = 0, th = 0;
  int pb[24], sl = 0, cnt = 0, ba = 0, bb = 0, bc = 0, qh = 0, qt = 0, jn = -1;
  bool best_mode = false, sw = false, pc = false, inq[MAXN + 1];
  int q[2048], jr[3000];
  Rng& rng;
  explicit Eng(Rng& r) : rng(r) { memset(inq, 0, sizeof(inq)); memset(pb, 0, sizeof(pb)); for (int i = 0; i < 4096; ++i) log_tab[i] = (float)log((i + 0.5) / 4096); }
  inline double lgr() { return log_tab[rng.u64n() >> 52]; }
  // Branch-free: near the budget the sign of c - sc is a coin flip.
  inline double h(double c) const { c *= ib; double x = c - sc; return c + (x + fabs(x)) * 0.5 * pen; }
  inline double val() const { return (double)es - h((double)cost); }

  // The duals sum to a constant along any full route. They only rescale the
  // partial sums that the scans prune on.
  NOINL void weights(double a, bool full) {
    static double km[MAXN + 1][MAXN + 1], rmx[MAXN + 1], du[MAXN + 1], dv[MAXN + 1];
    al = a;
    auto ew = [&](int u, int v) { return pc ? 0.0 : e_val(u, v, al); };
    if (full) {
      double cb = max(dag_pair_lb, has_best ? best_cost : dag_pair_lb) * invB, s1 = 0, s2 = 0, m = 1e-9; int cn = 0;
      double cp = (cb > 0.10) ? min(3.5, sqrt(1.0 + max(mu_lam, cb > 0.85 ? 6.0 : 0.0))) : 0.02;
      for (int u = 0; u < N; ++u) {
        double mx = -1e30;
        for (int v = 0; v < N; ++v) if (!forbid_adj[u][v]) { double w = ew(u, v) - cp * cmix[u][v]; km[u][v] = w; mx = max(mx, w); s1 += w; s2 += w * w; ++cn; }
        else km[u][v] = -1e30;
        rmx[u] = mx;
      }
      du[N] = dv[N] = 0;
      if (pc || !sinkhorn_duals(N, km, rmx, s1, s2, cn, du, dv, false)) for (int i = 0; i < N; ++i) du[i] = dv[i] = 0;
      for (int i = 0; i < N; ++i) { du[N] += du[i] / N; dv[N] += dv[i] / N; }
      for (int u = 0; u < N; ++u) for (int v = 0; v < N; ++v) if (!forbid_adj[u][v]) m = max(m, fabs(ew(u, v) - du[u] - dv[v]));
      sc = 16000.0 / m; ib = invB * sc;
    }
    for (int u = 0; u <= N; ++u) for (int v = 0; v <= N; ++v)
      WS[u][v] = (int16_t)max(-32000.0, ((u == N || v == N ? 0.0 : (forbid_adj[u][v] ? -1.0 : ew(u, v))) - du[u] - dv[v]) * sc);
    for (int d = 0; d < 2; ++d) for (int u = 0; u < N; ++u) {
      int k = 0; Arc* c = cands[d][u];
      static int TK = (int)PRM(TK, 6); for (int m = min(TK, d ? cand_in_cnt[u] : cand_out_cnt[u]); k < m; ++k) { int v = (d ? cand_in : cand_out)[u][k]; c[k] = {d ? WS[v][u] : WS[u][v], v}; }
      c[k++] = {d ? WS[N][u] : WS[u][N], N}; cand_n[d][u] = k;
    }
    resv();
  }
  void resv() { es = 0; for (int k = 0; k <= N; ++k) es += sv[pi[k]] = WS[pi[k]][pi[k + 1]]; }
  NOINL void load(const int* a) { i64 g, e; copy_pi(pi, a); eval_raw(pi, g, e, cost); pre[0] = {0, 0}; pos[N] = 0; fix(1, N); resv(); }
  inline void fix(int lo, int hi) {
    double x = pre[lo - 1].o, y = pre[lo - 1].p;
    for (int k = lo; k <= hi; ++k) { int a = pi[k]; pos[a] = k; x += (double)O[a]; y += (double)P[a]; pre[k] = {x, y}; }
  }
  inline void push(int u) { if (u < N && !inq[u]) { inq[u] = true; q[qt++ & 2047] = u; } }
  // Some node of [a, b] precedes a node of [c, d], or the reverse for in-arcs.
  inline bool hit(const VI* t, int a, int b, int c, int d) const {
    for (int k = a; k <= b; ++k) for (int w : t[pi[k]]) if (pos[w] >= c && pos[w] <= d) return true;
    return false;
  }
  // Exchange the adjacent blocks [a, b] and [b + 1, c].
  bool can(int a, int b, int c) const {
    if (no_constraints) return true;
    int lx = b - a + 1, ly = c - b;
    for (int k = a; k <= b; ++k) if (k + ly > R[pi[k]]) return false;
    for (int k = b + 1; k <= c; ++k) if (k - lx < L[pi[k]]) return false;
    return lx <= ly ? !hit(tout, a, b, b + 1, c) : !hit(tin, b + 1, c, a, b);
  }
  // Exchange the equal-length blocks at a and c. Nothing between them moves.
  bool can_eq(int a, int l, int c) const {
    if (no_constraints) return true;
    for (int k = 0; k < l; ++k) if (c + k > R[pi[a + k]] || a + k < L[pi[c + k]]) return false;
    return !hit(tout, a, a + l - 1, a + l, c + l - 1) && !hit(tin, c, c + l - 1, a, c - 1);
  }
  inline double dc(int i, int j, int k) const { const Pre &a = pre[i], &b = pre[j], &c = pre[k]; return (c.o - b.o) * (b.p - a.p) - (b.o - a.o) * (c.p - b.p); }
  NOINL void app(int a, int b, int c, bool ps) {
    int x = pi[a - 1], y = pi[a], z = pi[b], w = pi[b + 1], p = pi[c], r = pi[c + 1];
    cost += (i64)dc(a - 1, b, c);
    es -= sv[x] + sv[p] + sv[z]; sv[x] = WS[x][w]; sv[p] = WS[p][y]; sv[z] = WS[z][r]; es += sv[x] + sv[p] + sv[z];
    rotate(pi + a, pi + b + 1, pi + c + 1); fix(a, c);
    if (ps) for (int v : {x, y, z, w, p, r}) push(v);
    if (jn >= 0 && jn < 2997) { jr[jn++] = a; jr[jn++] = a + c - b - 1; jr[jn++] = c; }
  }
  void undo() { int n = jn; jn = -1; while (n > 0) { n -= 3; app(jr[n], jr[n + 1], jr[n + 2], false); } }
  void go(bool ps) {
    app(ba, sw ? ba + bb - 1 : bb, sw ? bc + bb - 1 : bc, ps);
    if (sw) app(ba, bc - 1 - bb, bc - 1, ps);
  }
  // Keep one qualifying move: the best one, or a uniform pick while annealing.
  inline bool take(double f) { if (!best_mode && cnt && rng.ri(cnt + 1)) return false; if (best_mode) th = f; ++cnt; return true; }
  inline void ev(int g, int i, int j, int k, bool ok) {
    double f = g + h0 - h((double)cost + dc(i, j, k));
    if ((f > th) & ok) if (can(i + 1, j, k) && take(f)) { ba = i + 1; bb = j; bc = k; sw = false; }
  }
  // d = 0 adds an arc u -> y, d = 1 an arc y -> u. The end losing its
  // neighbour picks the next arc, or a third cut right beside the first two.
  inline void scan(int u, int d) {
    static int XR = (int)PRM(XR, 3);
    int p1 = pos[u] - d, a = pi[p1], z = pi[p1 + 1], o1 = sv[a] + sl, s1[24], n1 = 0;
    const Arc* c = cands[d][u];
    for (int k = 0, n = cand_n[d][u]; k < n; ++k) { s1[n1] = k; n1 += c[k].w - pb[k] > o1; }
    for (int x = 0; x < n1; ++x) {
      int k = s1[x], y = c[k].v, p2 = d ? pos[y] : (y == N ? N : pos[y] - 1), t = pi[p2 + d];
      if (p2 == p1 || t == N) continue;
      int g2 = c[k].w - pb[k] - sv[a] - sv[pi[p2]], o2 = sl - g2, s2[24], n2 = 0, lo = min(p1, p2), hi = max(p1, p2); bool out = (p1 < p2) != (d == 1);
      const Arc* e = cands[d][t];
      for (int m = 0, n = cand_n[d][t]; m < n; ++m) { s2[n2] = m; n2 += e[m].w - pb[m] > o2; }
      for (int r = 0; r < n2; ++r) {
        int m = s2[r], w = e[m].v, p3 = d ? pos[w] : (w == N ? N : pos[w] - 1), v = pi[p3], i = min(lo, p3), j = max(hi, p3);
        bool ok = out ? (p3 < lo) | (p3 > hi) : (p3 > lo) & (p3 < hi);
        ev(g2 + e[m].w - pb[m] - sv[v] + (d ? WS[a][pi[p3 + 1]] : WS[v][z]), i, p1 + p2 + p3 - i - j, j, ok);
      }
      const int16_t* wr = WS[d ? a : t]; int cl = d ? t : z;
      auto one = [&](int p3, int i, int j, int l) { int v = pi[p3]; ev(g2 + wr[pi[p3 + 1]] + WS[v][cl] - sv[v], i, j, l, true); };
      if (out) {
        for (int l = hi + 1, f = min(N, hi + XR); l <= f; ++l) one(l, lo, hi, l);
        for (int l = lo - 1, f = max(0, lo - XR); l >= f; --l) one(l, l, lo, hi);
      } else {
        int f = min(hi - 1, lo + XR); for (int l = lo + 1; l <= f; ++l) one(l, lo, l, hi);
        for (int l = hi - 1, m = max(f + 1, hi - XR); l >= m; --l) one(l, lo, l, hi);
      }
    }
  }
  // Same first arc, closed by exchanging two equal blocks of up to 3 nodes.
  // This is the move that works between fixed positions.
  void scan_eq(int u, int d) {
    int x = d ? pos[u] - 1 : pos[u] + 1; if (x < 1 || x > N) return;
    const Arc* e = cands[d][u]; int o1 = sv[d ? pi[x] : u] + sl;
    for (int k = 0, n = cand_n[d][u]; k < n; ++k) if (e[k].w - pb[k] > o1 && e[k].v != N) {
      int y = pos[e[k].v];
      for (int l = 1; l < 4; ++l) {
        int a = min(x, y) - d * (l - 1), c = max(x, y) - d * (l - 1), f = a + l - 1, i = c + l - 1; if (c - a <= l || a < 1 || i > N) break;
        int w = WS[pi[a - 1]][pi[c]] + WS[pi[i]][pi[f + 1]] + WS[pi[c - 1]][pi[a]] + WS[pi[f]][pi[i + 1]] - sv[pi[a - 1]] - sv[pi[f]] - sv[pi[c - 1]] - sv[pi[i]] - pb[k];
        const Pre &A = pre[a - 1], &E = pre[f], &C = pre[c - 1], &D = pre[i];
        double oa = E.o - A.o, pa = E.p - A.p, om = C.o - E.o, pm = C.p - E.p, oc = D.o - C.o, pd = D.p - C.p;
        double v = w + h0 - h((double)cost + oc * (pm + pa) + om * pa - oa * (pm + pd) - om * pd);
        if (v > th && can_eq(a, l, c) && take(v)) { ba = a; bb = l; bc = c; sw = true; }
      }
    }
  }
  // What the best candidate arc offers over the arc now in use.
  inline int regret(int u, int d) const { return cands[d][u][0].w - sv[d ? pi[pos[u] - 1] : u]; }
  bool rot(double t) { // random rotation of at most 32 consecutive nodes
    int l = rng.rr(2, min(N, 32)), p = rng.rr(1, N - l + 1), b = rng.rr(p, p + l - 2), c = p + l - 1, x = pi[p - 1], z = pi[b], y = pi[c];
    double g = WS[x][pi[b + 1]] + WS[y][pi[p]] + WS[z][pi[c + 1]] - sv[x] - sv[z] - sv[y] + h((double)cost) - h((double)cost + dc(p - 1, b, c));
    if (g <= t || !can(p, b, c)) return false;
    app(p, b, c, false); return true;
  }
  void ls() {
    best_mode = true; sl = 0;
    while (qh != qt) {
      int u = q[qh++ & 2047]; inq[u] = false;
      for (int g = 0; g < 50; ++g) {
        th = 1e-3; ba = 0; h0 = h((double)cost); scan(u, 0); scan(u, 1);
        static int EL = (int)PRM(EL, 0); if (dense_pins || EL) { scan_eq(u, 0); scan_eq(u, 1); }
        if (!ba) break;
        go(true);
      }
    }
    best_mode = false;
  }
};

NOINL double temp_scale(State& st, Rng& rng) {
  const int *pi = st.pi, *pos = st.pos; VD ng;
  double bt = max(top_edge_gain * 0.55, w_spread * 0.7), f0 = fast_obj(st.G, st.E, st.cost);
  for (int t = 0; t < 350 && ng.size() < 180; ++t) {
    int a = rng.rr(1, N), u = pi[a], c;
    if (cand_in_cnt[u] && (t & 1)) { c = pos[cand_in[u][rng.pick_cand(cand_in_cnt[u])]]; if (c < a) ++c; }
    else if (cand_out_cnt[u]) { c = pos[cand_out[u][rng.pick_cand(cand_out_cnt[u])]]; if (c > a) --c; }
    else c = rng.rr(L[u], R[u]);
    if (c == a || c < L[u] || c > R[u]) continue;
    int x, y, z; sh_rng(a, a, c, x, y, z); i64 dg, de, dc; ev_shift_r(st, x, y, z, dg, de, dc);
    double df = fast_obj(st.G + dg, st.E + de, st.cost + dc) - f0;
    if (df < -1e-9 && df > -0.2) ng.push_back(-df);
  }
  if (ng.size() >= 16) { int q = vsz(ng) / 2; nth_element(ng.begin(), ng.begin() + q, ng.end()); bt = ng[q] * 0.55; }
  return clamp(bt, 8e-5, 0.04);
}

// Anneal until t1, run the large-step chain until t2. With a start over
// budget and nothing feasible known, only the cost counts and the first
// feasible route ends the run.
NOINL void run_eng(State& st, double t1, double t2, Rng& rng) {
  double ts = elapsed_sec(), dur = max(1e-3, t1 - ts), bt = temp_scale(st, rng), T = 0, lb = -1e30;
  static Eng o(rng); int gs = 0, gc = 0; i64 og = st.G, g, e, c; Arr sn; bool sd = false;
  o.pc = !has_best && st.cost > B; o.pen = o.pc ? 0.0 : (st.cost > B ? 8.0 : 1.0 + mu_lam);
  double Ta = bt * PRM(TA, 0.3), Tb = bt * PRM(TB, 0.13); if (o.pc) { Ta = 0.02 / N; Tb = 1e-9; }
  copy_pi(o.pi, st.pi); o.weights(g_alpha(st.G), true); o.load(st.pi);
  auto flush = [&]() { if (sd) { sd = false; eval_raw(sn.data(), g, e, c); try_best(sn.data(), g, e, c); } };
  auto snap = [&]() { if (o.cost <= B) { double f = (double)o.es - o.ib * o.cost; if (f > lb) { lb = f; copy_pi(sn.data(), o.pi); sd = true; } } };
  bool ls = false; u32 it = 0; double rl = PRM(RL, 0.2);
  auto chk = [&]() { // follow the drift of 1 / (Q + G)
    flush();
    // The current route is often better in some segments than the best one.
    if (has_best && (ls || (it & 8191) == 0) && partition_crossover(o.pi, best_pi.data(), g_alpha(best_G)) && ls) { o.load(best_pi.data()); lb = -1e30; }
    eval_raw(o.pi, g, e, c); double a = g_alpha(g);
    if (llabs(g - og) > max(5000LL, (Q_s + og) / 8)) { og = g; rebuild_candidates(a); o.weights(a, true); lb = -1e30; }
    else if (fabs(a / o.al - 1) > 0.02) { o.weights(a, false); lb = -1e30; }
  };
  for (;; ++it) {
    if ((it & 127) == 0) {
      double nw = elapsed_sec(); flush(); if (nw >= t1 || (o.pc && has_best)) break;
      double pr = (nw - ts) / dur; T = Ta * pow(Tb / Ta, pr) * o.sc;
      static double PB = PRM(PB, 1); for (int k = 0; k < 24; ++k) o.pb[k] = (int)(PB * T * log(1.0 + k));
      if (gc >= 64 && !o.pc) {
        double fr = (double)gs / gc; gs = gc = 0;
        if (pr > 0.88 ? (fr > 0.0 || o.cost > B) : fr > 0.3) o.pen = min(1e6, o.pen * (pr > 0.88 ? 1.6 : 1.25));
        else if (fr < 0.08 && o.cost >= fB(0.97)) o.pen = max(0.25, o.pen * 0.85);
      }
      if (pr > rl && has_best && !o.pc) { rl += PRM(RLS, 0.05); o.load(best_pi.data()); lb = -1e30; } // restart from the best route
      if ((it & 1023) == 0 && !o.pc) chk();
    }
    ++gc; gs += o.cost > B;
    o.th = T * o.lgr(); o.cnt = o.ba = 0; o.h0 = o.h((double)o.cost); o.sl = (int)(o.th - 0.25 * T);
    static int TQ = (int)PRM(TQ, 3); int u = rng.ri(N), d = it & 1; // look where arcs are poor first
    for (int q = 0; q < TQ; ++q) { int v = rng.ri(N); if (o.regret(v, d) > o.regret(u, d)) u = v; }
    static int EQ = (int)PRM(EQ, 0); if (dense_pins ? rng.ri(5) > 0 : rng.ri(100) < EQ) o.scan_eq(u, d); else o.scan(u, d);
    bool mv = o.ba > 0; if (mv) o.go(false);
    mv |= o.rot(T * o.lgr()); if (mv) snap();
  }
  if (!has_best || t2 <= t1) { st.init(o.pi); return; }
  // Chain: swap two short blocks around a third, repair around the six cuts.
  o.load(best_pi.data()); eval_raw(o.pi, g, e, c); o.weights(g_alpha(g), false);
  memset(o.pb, 0, sizeof(o.pb)); o.pen = max(o.pen, 4.0);
  for (int k = 1; k <= N; ++k) o.push(o.pi[k]);
  o.ls(); lb = -1e30; snap(); ts = elapsed_sec(); dur = max(1e-3, t2 - ts);
  double cf = o.val();
  ls = true;
  for (it = 0;; ++it) {
    if ((it & 31) == 0) {
      double nw = elapsed_sec(); flush(); if (nw >= t2) break;
      if ((it & 1023) == 0) { chk(); cf = o.val(); }
      T = Tb * PRM(TL0, 1) * pow(0.3, (nw - ts) / dur) * o.sc;
    }
    int x = rng.rr(1, 4), y = rng.rr(1, 4), z = rng.rr(1, 4), n = x + y + z; if (n > N) continue;
    int a = rng.rr(1, N - n + 1), a2 = rng.rr(1, N - n + 1);
    auto cut = [&](int k) { return (o.pi[k] == N ? 0 : o.regret(o.pi[k], 0)); };
    auto poor = [&](int k) { return cut(k - 1) + cut(k + x - 1) + cut(k + x + y - 1) + cut(k + n - 1); };
    if (poor(a2) > poor(a)) a = a2;
    int b = a + n - 1; if (!o.can(a, a + x - 1, b)) continue;
    o.jn = 0; o.app(a, a + x - 1, b, true); // x y z -> y z x -> z y x
    if (!o.can(a, a + y - 1, a + y + z - 1)) { o.undo(); while (o.qh != o.qt) o.inq[o.q[o.qh++ & 2047]] = false; continue; }
    o.app(a, a + y - 1, a + y + z - 1, true); o.ls();
    double nf = o.val();
    if (o.jn >= 2997 || nf >= cf || nf - cf > T * o.lgr()) { cf = nf; o.jn = -1; snap(); } else o.undo();
  }
}
