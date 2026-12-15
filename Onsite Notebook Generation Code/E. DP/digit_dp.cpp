// count x in [1,n] with digit sum == S (customize state + final check). memo by REMAINING digits -> reusable.
vi dg; int S_; ll memo[20][200];             // memo[remaining][sum], init -1
ll go(int pos, int sum, bool tight, bool started) {
  if (sum > S_) return 0;
  int rem = sz(dg) - pos;
  if (rem == 0) return started && sum == S_;
  if (!tight && started && memo[rem][sum] != -1) return memo[rem][sum];
  ll r = 0; int lim = tight ? dg[pos] : 9;
  for (int d = 0; d <= lim; d++) r += go(pos + 1, sum + d, tight && d == lim, started || d);
  if (!tight && started) memo[rem][sum] = r;
  return r;
}
ll count_upto(ll n) {                        // set S_ and memset(memo,-1) once before; n >= 0
  dg.clear(); if (n == 0) return 0;
  for (ll x = n; x; x /= 10) dg.pb(x % 10);
  reverse(all(dg)); return go(0, 0, 1, 0);
}
// answer in [L,R] = count_upto(R) - count_upto(L-1).  Add 'last digit', 'mod k', etc. to state as needed.
