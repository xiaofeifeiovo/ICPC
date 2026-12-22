
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <vector>
using namespace std;
using i64 = long long;
bool hungarian_rect(int nr, int nc, const vector<double>& ad, vector<int>& r2c, vector<double>& du, vector<double>& dv) {
  double mn = 1e30, mx = -1e30;
  for (double x : ad) if (x < 1e16) { mn = min(mn, x); mx = max(mx, x); }
  double sp = max(1e-12, mx - mn); constexpr i64 SC = 10000000000LL, FB = 100000000000000LL, IF = 1LL << 60;
  vector<i64> a(nr * nc), u(nr + 1, 0), v(nc + 1, 0), mv(nc + 1);
  for (int i = 0; i < (int)ad.size(); ++i) a[i] = (ad[i] >= 1e16) ? FB : (i64)llround((ad[i] - mn) / sp * SC);
  vector<int> p(nc + 1, 0), wy(nc + 1, 0); vector<char> us(nc + 1);
  for (int i = 1; i <= nr; ++i) {
    p[0] = i; int j0 = 0; fill(mv.begin(), mv.end(), IF); fill(us.begin(), us.end(), 0);
    do {
      us[j0] = 1; int i0 = p[j0], j1 = 0; i64 dl = IF, ui = u[i0]; const i64* rw = &a[(i0 - 1) * nc];
      for (int j = 1; j <= nc; ++j) if (!us[j]) {
        i64 c = rw[j - 1] - ui - v[j];
        if (c < mv[j]) { mv[j] = c; wy[j] = j0; }
        if (mv[j] < dl) { dl = mv[j]; j1 = j; }
      }
      if (!j1) return false;
      for (int j = 0; j <= nc; ++j) { if (us[j]) { u[p[j]] += dl; v[j] -= dl; } else mv[j] -= dl; }
      j0 = j1;
    } while (p[j0]);
    do { int j1 = wy[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
  }
  r2c.assign(nr, -1); for (int j = 1; j <= nc; ++j) if (p[j] >= 1 && p[j] <= nr) r2c[p[j] - 1] = j - 1;
  du.resize(nr); for (int i = 0; i < nr; ++i) du[i] = mn + (double)u[i + 1] / SC * sp;
  dv.resize(nc); for (int j = 0; j < nc; ++j) dv[j] = (double)v[j + 1] / SC * sp;
  return true;
}
int main() {
  int N; if (fread(&N, sizeof(int), 1, stdin) != 1) return 1;
  int s = N + 1;
  vector<double> ad(s * s);
  if ((int)fread(ad.data(), sizeof(double), s * s, stdin) != s * s) return 2;
  vector<int> r2c; vector<double> du, dv;
  auto t0 = chrono::steady_clock::now();
  bool ok = hungarian_rect(s, s, ad, r2c, du, dv);
  double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
  int iok = ok ? 1 : 0;
  fwrite(&iok, sizeof(int), 1, stdout);
  fwrite(&ms, sizeof(double), 1, stdout);
  fwrite(du.data(), sizeof(double), s, stdout);
  fwrite(dv.data(), sizeof(double), s, stdout);
  return 0;
}
