// polynomial hash mod 2^61-1 with random base. substring [l,r) hash in O(1)
const ull HM = (1ULL << 61) - 1;
ull hmul(ull a, ull b) { __uint128_t t = (__uint128_t)a * b; ull r = (ull)(t & HM) + (ull)(t >> 61); return r >= HM ? r - HM : r; }
const ull HB = rng() % (HM - 1000) + 500;
struct Hs {
  vector<ull> h, p;
  Hs(const string &s) {
    int n = s.size(); h.assign(n + 1, 0); p.assign(n + 1, 1);
    for (int i = 0; i < n; i++) {
      h[i+1] = hmul(h[i], HB) + (ull)s[i]; if (h[i+1] >= HM) h[i+1] -= HM;
      p[i+1] = hmul(p[i], HB);
    }
  }
  ull get(int l, int r) { ull x = h[r] + HM - hmul(h[l], p[r - l]); return x >= HM ? x - HM : x; }
};


// String Hashing Youkn0wWho
int power(ll n, ll k, const int mod){} // binary exponentiation
const int MOD1 = 127657753, MOD2 = 987654319;
const int p1 = 137, p2 = 277; int ip1, ip2;
pii pw[N], ipw[N];
void prec() {
  pw[0] =  {1, 1};
  for (int i = 1; i < N; i++) {
    pw[i].ff = 1LL * pw[i - 1].ff * p1 % MOD1;
    pw[i].ss = 1LL * pw[i - 1].ss * p2 % MOD2;
  }
  ip1 = power(p1, MOD1 - 2, MOD1);
  ip2 = power(p2, MOD2 - 2, MOD2);
  ipw[0] =  {1, 1};
  for (int i = 1; i < N; i++) {
    ipw[i].ff = 1LL * ipw[i - 1].ff * ip1 % MOD1;
    ipw[i].ss = 1LL * ipw[i - 1].ss * ip2 % MOD2;
  }
}
struct Hashing {
  int n;
  string s; // 0 - indexed
  vector<pii> hs; // 1 - indexed
  Hashing() {}
  Hashing(string _s) {
    n = _s.size();s = _s; hs.emplace_back(0, 0);
    for (int i = 0; i < n; i++) {
      pii p; p.ff = (hs[i].ff + 1LL * pw[i].ff * s[i] % MOD1) % MOD1;
      p.ss = (hs[i].ss + 1LL * pw[i].ss * s[i] % MOD2) % MOD2; hs.push_back(p);
    }
  }
  pii get_hash(int l, int r) { // 1 - indexed
    assert(1 <= l && l <= r && r <= n);
    pii ans; ans.ff = (hs[r].ff - hs[l - 1].ff + MOD1) * 1LL * ipw[l - 1].ff % MOD1;
    ans.ss = (hs[r].ss - hs[l - 1].ss + MOD2) * 1LL * ipw[l - 1].ss % MOD2; return ans;
  }
  pii get_hash() {
    return get_hash(1, n);
  }
};