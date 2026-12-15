// NTT: mod prime with 2^k | mod-1. (998244353,3) (167772161,3) (469762049,3)
// ntt: in-place Number Theoretic Transform (forward or inverse) modulo prime mod with primitive root g
void ntt(vi &a, bool inv, int mod = 998244353, int g = 3) {
  int n = a.size();
  for (int i = 1, j = 0; i < n; i++) {
    int b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b;
    if (i < j) swap(a[i], a[j]);
  }
  for (int len = 2; len <= n; len <<= 1) {
    ll w = pw(g, (mod - 1) / len, mod); if (inv) w = pw(w, mod - 2, mod);
    vector<ll> ws(len / 2); ws[0] = 1;
    for (int i = 1; i < len / 2; i++) ws[i] = ws[i-1] * w % mod;
    for (int i = 0; i < n; i += len) for (int j = 0; j < len / 2; j++) {
      int u = a[i+j], v = a[i+j+len/2] * ws[j] % mod;
      a[i+j] = u + v >= mod ? u + v - mod : u + v;
      a[i+j+len/2] = u - v < 0 ? u - v + mod : u - v;
    }
  }
  if (inv) { ll ni = pw(n, mod - 2, mod); for (int &x : a) x = x * ni % mod; }
}
// multiply: returns polynomial product of a and b modulo 998244353 in O(n log n) via NTT
vi multiply(vi a, vi b) { // mod 998244353
  if (a.empty() || b.empty()) return {};
  int need = sz(a) + sz(b) - 1, n = 1; while (n < need) n <<= 1;
  a.resize(n); b.resize(n); ntt(a, 0); ntt(b, 0);
  for (int i = 0; i < n; i++) a[i] = (ll)a[i] * b[i] % 998244353;
  ntt(a, 1); a.resize(need); return a;
}
// multiply_any: returns polynomial product of a and b modulo arbitrary m using 3 NTT primes and Garner's CRT
vi multiply_any(const vi &a, const vi &b, int m) { // any mod m (<=~1e9+7), inputs in [0,m)
  const int P[3] = {998244353, 167772161, 469762049};
  int need = sz(a) + sz(b) - 1, n = 1; while (n < need) n <<= 1;
  vi r[3];
  for (int k = 0; k < 3; k++) {
    vi x(a), y(b); x.resize(n); y.resize(n); ntt(x, 0, P[k]); ntt(y, 0, P[k]);
    for (int i = 0; i < n; i++) x[i] = (ll)x[i] * y[i] % P[k];
    ntt(x, 1, P[k]); r[k] = x;
  }
  ll i01 = pw(P[0], P[1] - 2, P[1]), i012 = pw((ll)P[0] * P[1] % P[2], P[2] - 2, P[2]);
  vi res(need);
  for (int i = 0; i < need; i++) { // Garner
    ll x0 = r[0][i];
    ll x1 = ((r[1][i] - x0) % P[1] + P[1]) % P[1] * i01 % P[1];
    ll x2 = (((r[2][i] - x0 - x1 * P[0]) % P[2] + P[2]) % P[2]) * i012 % P[2];
    res[i] = (x0 + x1 * P[0] % m + x2 * ((ll)P[0] * P[1] % m)) % m;
  }
  return res;
}
// poly inverse / exp etc: not included (add only if pages remain)
