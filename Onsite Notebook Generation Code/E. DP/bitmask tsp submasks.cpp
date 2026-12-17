// TSP: dp[mask][i] = min cost, visited mask, at i, start at 0. O(2^n n^2). d = distance matrix
ll tsp(const vector<vector<ll>> &d) {
  int n = d.size(); vector<vector<ll>> dp(1 << n, vector<ll>(n, INF)); dp[1][0] = 0;
  for (int m = 1; m < (1 << n); m++) for (int i = 0; i < n; i++) if (dp[m][i] < INF && (m >> i & 1))
    for (int j = 0; j < n; j++) if (!(m >> j & 1)) dp[m | 1 << j][j] = min(dp[m | 1 << j][j], dp[m][i] + d[i][j]);
  ll r = INF; for (int i = 0; i < n; i++) r = min(r, dp[(1 << n) - 1][i] + d[i][0]);
  return r;
}
// submasks of m (nonempty): for (int s = m; s; s = (s - 1) & m)   -> all pairs: O(3^n)
// partition dp: f[m] = best over submask s containing lowest bit of m of f[m^s] + cost[s]
