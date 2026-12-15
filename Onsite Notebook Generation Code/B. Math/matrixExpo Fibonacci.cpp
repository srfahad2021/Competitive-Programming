typedef vector<vector<ll>> Mat;
// multiplies matrices A (n x k) and B (k x m) modulo MOD in O(n * k * m)
Mat mmul(const Mat &A, const Mat &B) {
  int n = A.size(), k = B.size(), m = B[0].size(); Mat C(n, vector<ll>(m));
  for (int i = 0; i < n; i++) for (int l = 0; l < k; l++) if (A[i][l])
    for (int j = 0; j < m; j++) C[i][j] = (C[i][j] + A[i][l] * B[l][j]) % MOD;
  return C;
}
// raises square matrix A to power p modulo MOD in O(n^3 log p) via binary exponentiation
Mat mpow(Mat A, ll p) {
  int n = A.size(); Mat R(n, vector<ll>(n)); for (int i = 0; i < n; i++) R[i][i] = 1;
  for (; p; p >>= 1, A = mmul(A, A)) if (p & 1) R = mmul(R, A);
  return R;
}
// returns {F(n), F(n+1)} mod MOD in O(log n) using Fibonacci fast doubling
// linear recurrence f(n)=c1 f(n-1)+...: build companion matrix T, state vector v: f(n)=(T^(n-k) * v)
pll fib(ll n) {  // fast doubling: returns (F(n), F(n+1)) mod MOD
  if (!n) return {0, 1};
  auto p = fib(n >> 1);
  ll c = p.ff * ((2 * p.ss - p.ff + MOD) % MOD) % MOD, d = (p.ff * p.ff + p.ss * p.ss) % MOD;
  return (n & 1) ? pll(d, (c + d) % MOD) : pll(c, d);
}
