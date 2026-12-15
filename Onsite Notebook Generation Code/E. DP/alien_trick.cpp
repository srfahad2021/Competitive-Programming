// Aliens / lambda optimization. f(K) concave (max) -> binary search penalty lambda per used item.
// Example: max sum of exactly K disjoint (non-empty) subarrays of a. pair = (value, count), tie -> MAX count.
pair<ll,int> alien_solve(const vector<ll> &a, ll lam) {
  const pair<ll,int> NEG = {-INF, 0};
  auto mx = [](pair<ll,int> x, pair<ll,int> y) { return x < y ? y : x; };
  auto addp = [](pair<ll,int> x, ll v, int c) { return pair<ll,int>(x.ff + v, x.ss + c); };
  pair<ll,int> d0 = {0, 0}, d1 = NEG;        // d0: not inside a segment, d1: inside
  for (ll x : a) {
    pair<ll,int> best = mx(d0, d1);
    pair<ll,int> n1 = addp(mx(d1, addp(best, -lam, 1)), x, 0);
    d0 = best; d1 = n1;
  }
  return mx(d0, d1);
}
ll alien(const vector<ll> &a, int K) {       // largest lam with cnt(lam) >= K ; answer = val + lam*K
  ll lo = -1e15, hi = 1e15;
  while (lo < hi) { ll mid = lo + (hi - lo + 1) / 2; if (alien_solve(a, mid).ss >= K) lo = mid; else hi = mid - 1; }
  return alien_solve(a, lo).ff + lo * K;
}
// min version: negate. If cnt(lam) never reaches K for lam range => K infeasible.