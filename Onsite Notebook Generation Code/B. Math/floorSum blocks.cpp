// sum_{i=0}^{n-1} floor((a*i+b)/m), a,b>=0, m>=1.  (answer must fit in ll)
// computes sum_{i=0}^{n-1} floor((a*i+b)/m) in O(log m) via Euclidean floor-sum reduction
ll floor_sum(ll n, ll m, ll a, ll b) {
  ll ans = 0;
  while (1) {
    if (a >= m) { ans += n * (n - 1) / 2 * (a / m); a %= m; }
    if (b >= m) { ans += n * (b / m); b %= m; }
    ll y = a * n + b; if (y < m) break;
    n = y / m; b = y % m; swap(m, a);
  }
  return ans;
}
// floor-division blocks: iterates ranges [l, r] in O(sqrt(n)) where floor(n / i) is constant and equals n / l
// floor-division blocks: iterate distinct values of n/i
// for (ll l = 1, r; l <= n; l = r + 1) { r = n / (n / l); /* n/i == n/l for i in [l,r] */ }
