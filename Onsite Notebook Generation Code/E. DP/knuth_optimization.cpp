// dp[i][j] = min_{i<=k<j} dp[i][k] + dp[k+1][j] + w(i,j), quadrangle inequality. O(n^2)
// example: merge stones (w = range sum). 1-indexed, pre[] prefix sums.
const int NK2 = 2005;
ll dpk[NK2][NK2], pre_k[NK2]; int optk[NK2][NK2];
ll knuth(int n) {
  for (int i = 1; i <= n; i++) { dpk[i][i] = 0; optk[i][i] = i; }
  for (int len = 2; len <= n; len++) for (int i = 1; i + len - 1 <= n; i++) {
    int j = i + len - 1; dpk[i][j] = INF;
    for (int k = optk[i][j-1]; k <= min(j - 1, optk[i+1][j]); k++) {
      ll v = dpk[i][k] + dpk[k+1][j] + pre_k[j] - pre_k[i-1];
      if (v < dpk[i][j]) dpk[i][j] = v, optk[i][j] = k;
    }
  }
  return dpk[1][n];
}
