// min-cost assignment. a is 1-indexed (n rows, m cols, n <= m). returns cost; ans[i] = column of row i
ll hungarian(const vector<vector<ll>> &a, int n, int m, vi &ans) {
  vector<ll> u(n + 1), v(m + 1); vi p(m + 1), way(m + 1);
  for (int i = 1; i <= n; i++) {
    p[0] = i; int j0 = 0; vector<ll> minv(m + 1, INF); vector<char> used(m + 1, 0);
    do {
      used[j0] = 1; int i0 = p[j0], j1 = 0; ll delta = INF;
      for (int j = 1; j <= m; j++) if (!used[j]) {
        ll cur = a[i0][j] - u[i0] - v[j];
        if (cur < minv[j]) minv[j] = cur, way[j] = j0;
        if (minv[j] < delta) delta = minv[j], j1 = j;
      }
      for (int j = 0; j <= m; j++) if (used[j]) u[p[j]] += delta, v[j] -= delta; else minv[j] -= delta;
      j0 = j1;
    } while (p[j0]);
    do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
  }
  ans.assign(n + 1, 0);
  for (int j = 1; j <= m; j++) if (p[j]) ans[p[j]] = j;
  return -v[0];
}
// max-cost: negate costs.
