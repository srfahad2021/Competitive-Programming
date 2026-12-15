// dp[k][i] = min_{j<i} dp[k-1][j] + cost(j+1,i), when opt(i) is monotone. O(K n log n)
// example cost: sum of squares of segment sums (pre = prefix sums). Replace cost() for your problem.
vector<ll> pre, prv, cur_;
ll cost(int l, int r) { ll s = pre[r] - pre[l-1]; return s * s; }
void dc(int l, int r, int optl, int optr) {
  if (l > r) return;
  int m = (l + r) / 2; pair<ll,int> best = {INF, optl};
  for (int k = optl; k <= min(m - 1, optr); k++) if (prv[k] < INF) best = min(best, {prv[k] + cost(k + 1, m), k});
  cur_[m] = best.ff; int o = best.ss;
  dc(l, m - 1, optl, o); dc(m + 1, r, o, optr);
}
// usage: prv[0]=0, prv[i>0]=INF (layer 0). for k=1..K: cur_.assign(n+1,INF); dc(1,n,0,n-1); prv=cur_;  answer prv[n]
