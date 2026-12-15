struct SegTree { // point update, range query [l,r). change comb/E for min/max/gcd
  int n; vector<ll> t; ll E = 0;
  ll comb(ll a, ll b) { return a + b; }
  SegTree(int n = 0) : n(n), t(2 * n, 0) {}
  void set(int i, ll v) { for (t[i += n] = v; i > 1; i >>= 1) t[i >> 1] = comb(t[i & ~1], t[i | 1]); }
  ll qry(int l, int r) {
    ll a = E, b = E;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) { if (l & 1) a = comb(a, t[l++]); if (r & 1) b = comb(t[--r], b); }
    return comb(a, b);
  }
};
struct Lazy { // range add, range sum, 0-indexed, [a,b]. For min/max: s[x]+=v, comb=min/max
  int n; vector<ll> s, lz;
  Lazy(int n) : n(n), s(4 * n), lz(4 * n) {}
  void build(const vector<ll> &a, int x, int l, int r) {
    if (l == r) { s[x] = a[l]; return; }
    int m = (l + r) / 2; build(a, 2*x, l, m); build(a, 2*x+1, m+1, r); s[x] = s[2*x] + s[2*x+1];
  }
  void app(int x, int l, int r, ll v) { s[x] += v * (r - l + 1); lz[x] += v; }
  void push(int x, int l, int r) { if (lz[x]) { int m = (l + r) / 2; app(2*x, l, m, lz[x]); app(2*x+1, m+1, r, lz[x]); lz[x] = 0; } }
  void upd(int x, int l, int r, int a, int b, ll v) {
    if (b < l || r < a) return;
    if (a <= l && r <= b) { app(x, l, r, v); return; }
    push(x, l, r); int m = (l + r) / 2;
    upd(2*x, l, m, a, b, v); upd(2*x+1, m+1, r, a, b, v); s[x] = s[2*x] + s[2*x+1];
  }
  ll qry(int x, int l, int r, int a, int b) {
    if (b < l || r < a) return 0;
    if (a <= l && r <= b) return s[x];
    push(x, l, r); int m = (l + r) / 2;
    return qry(2*x, l, m, a, b) + qry(2*x+1, m+1, r, a, b);
  }
  // usage: build(a,1,0,n-1); upd(1,0,n-1,l,r,v); qry(1,0,n-1,l,r)
};
