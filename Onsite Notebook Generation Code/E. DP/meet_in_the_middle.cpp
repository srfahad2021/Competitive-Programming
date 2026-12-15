// count subsets of a (n<=40) with sum == T : split in halves, enumerate 2^(n/2) sums each, sort + two pointers/binary search
ll mitm_count(const vector<ll> &a, ll T) {
  int n = a.size(), h = n / 2;
  auto gen = [&](int l, int r) {
    vector<ll> s{0};
    for (int i = l; i < r; i++) { int m = s.size(); for (int j = 0; j < m; j++) s.pb(s[j] + a[i]); }
    return s;
  };
  vector<ll> A = gen(0, h), B = gen(h, n); sort(all(B)); ll c = 0;
  for (ll x : A) c += upper_bound(all(B), T - x) - lower_bound(all(B), T - x);
  return c;
}
// LIS O(n log n): vector<int> d; for x: it=lower_bound(all(d),x) (strict) / upper_bound (non-decreasing); if end push else *it=x;
