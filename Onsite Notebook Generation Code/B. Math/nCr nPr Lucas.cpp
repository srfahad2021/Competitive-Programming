// needs pw() and MOD from template. Factorials mod MOD (prime).
const int MX = 1e6 + 5;
ll fct[MX], ifct[MX];
void init_fact() {
  fct[0] = 1; for (int i = 1; i < MX; i++) fct[i] = fct[i-1] * i % MOD;
  ifct[MX-1] = pw(fct[MX-1], MOD - 2);
  for (int i = MX - 1; i > 0; i--) ifct[i-1] = ifct[i] * i % MOD;
}
ll C(int n, int r) { return (r < 0 || r > n || n < 0) ? 0 : fct[n] * ifct[r] % MOD * ifct[n-r] % MOD; }
ll P(int n, int r) { return (r < 0 || r > n || n < 0) ? 0 : fct[n] * ifct[n-r] % MOD; }
// Lucas: C(n,r) mod p, p small prime (<=1e6), n,r huge(up to 1e18)
vector<ll> lf, lif;
void lucas_init(int p) {
  lf.assign(p, 1); lif.assign(p, 1);
  for (int i = 1; i < p; i++) lf[i] = lf[i-1] * i % p;
  lif[p-1] = pw(lf[p-1], p - 2, p);
  for (int i = p - 1; i > 0; i--) lif[i-1] = lif[i] * i % p;
}
ll lucas(ll n, ll r, int p) {
  if (r < 0 || r > n) return 0;
  ll res = 1;
  while (n || r) {
    int a = n % p, b = r % p;
    if (b > a) return 0;
    res = res * lf[a] % p * lif[b] % p * lif[a-b] % p;
    n /= p; r /= p;
  }
  return res;
}
