// O(n^2) tables mod MOD. S2[n][k] 2nd kind, S1[n][k] unsigned 1st kind
// builds (n+1)x(n+1) table mod MOD of Stirling numbers of the 2nd kind (ways to partition i items into k non-empty subsets)
vector<vector<ll>> stirling2(int n) {
  vector<vector<ll>> S(n+1, vector<ll>(n+1)); S[0][0] = 1;
  for (int i = 1; i <= n; i++) for (int k = 1; k <= i; k++) S[i][k] = (S[i-1][k-1] + (ll)k * S[i-1][k]) % MOD;
  return S;
}
// builds (n+1)x(n+1) table mod MOD of unsigned Stirling numbers of the 1st kind (permutations of i items with k cycles)
vector<vector<ll>> stirling1(int n) {
  vector<vector<ll>> S(n+1, vector<ll>(n+1)); S[0][0] = 1;
  for (int i = 1; i <= n; i++) for (int k = 1; k <= i; k++) S[i][k] = (S[i-1][k-1] + (ll)(i-1) * S[i-1][k]) % MOD;
  return S;
}
// Bell[n] = sum_k S2[n][k].   Derangements: d[0]=1,d[1]=0,d[n]=(n-1)(d[n-1]+d[n-2])
// Catalan: C(2n,n)/(n+1).   Surjections n->k: sum_i (-1)^i C(k,i)(k-i)^n

// counts distinct n-bead k-color necklaces under rotations mod prime MOD via Burnside's lemma and phi1
// Burnside: #orbits = (1/|G|) sum_g fix(g).  Necklaces (rotations only), n beads, k colors:
ll necklaces(ll n, ll k) { // needs phi1() from 03_sieve
  ll r = 0;
  for (ll d = 1; d * d <= n; d++) if (n % d == 0) {
    r = (r + phi1(d) % MOD * pw(k, n / d)) % MOD;
    if (d * d != n) r = (r + phi1(n / d) % MOD * pw(k, d)) % MOD;
  }
  return r * pw(n, MOD - 2) % MOD;
}
// Inclusion-exclusion over subsets: for (mask=1; mask<(1<<m); mask++) sign = (popcount(mask)&1) ? +1 : -1;
