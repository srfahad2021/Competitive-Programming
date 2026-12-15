// FWHT: op '^' xor, '&' and, '|' or. Result of conv: fwht(a),fwht(b), pointwise, fwht(inv).
void fwht(vector<ll> &a, char op, bool inv) { // size must be power of 2 (add % MOD if needed)
  int n = a.size();
  for (int len = 1; len < n; len <<= 1)
    for (int i = 0; i < n; i += len << 1) for (int j = i; j < i + len; j++) {
      ll u = a[j], v = a[j+len];
      if (op == '^') { a[j] = u + v; a[j+len] = u - v; }
      else if (op == '|') a[j+len] = inv ? v - u : v + u;
      else a[j] = inv ? u - v : u + v;
    }
  if (op == '^' && inv) for (ll &x : a) x /= n;
}
// subset convolution: c[m] = sum_{s subset of m} a[s]*b[m^s], size 2^k, mod MOD, O(2^k k^2)
vector<ll> subset_conv(const vector<ll> &a, const vector<ll> &b, int k) {
  int n = 1 << k;
  vector<vector<ll>> A(k+1, vector<ll>(n)), B = A, Cc = A;
  for (int m = 0; m < n; m++) { int p = __builtin_popcount(m); A[p][m] = a[m]; B[p][m] = b[m]; }
  for (int p = 0; p <= k; p++) for (int i = 0; i < k; i++) for (int m = 0; m < n; m++) if (m >> i & 1) {
    A[p][m] = (A[p][m] + A[p][m ^ (1<<i)]) % MOD; B[p][m] = (B[p][m] + B[p][m ^ (1<<i)]) % MOD; }
  for (int m = 0; m < n; m++) for (int i = 0; i <= k; i++) {
    ll s = 0; for (int j = 0; j <= i; j++) s += A[j][m] * B[i-j][m] % MOD;
    Cc[i][m] = s % MOD; }
  for (int p = 0; p <= k; p++) for (int i = 0; i < k; i++) for (int m = 0; m < n; m++) if (m >> i & 1)
    Cc[p][m] = (Cc[p][m] - Cc[p][m ^ (1<<i)] + MOD) % MOD;
  vector<ll> c(n);
  for (int m = 0; m < n; m++) c[m] = Cc[__builtin_popcount(m)][m];
  return c;
}