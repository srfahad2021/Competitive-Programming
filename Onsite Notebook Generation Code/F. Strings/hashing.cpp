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
