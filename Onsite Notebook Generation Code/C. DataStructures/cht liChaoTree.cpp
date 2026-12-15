// Li Chao tree: min of lines m*x+c over integer x in [lo,hi]. For max: insert (-m,-c), negate answer.
const ll LCINF = 4e18;
struct Line { ll m = 0, c = LCINF; ll eval(ll x) const { return c >= LCINF ? LCINF : m * x + c; } };
struct LiChao {
  struct Nd { Line ln; int l = 0, r = 0; }; vector<Nd> t; ll lo, hi;
  LiChao(ll lo, ll hi) : t(2), lo(lo), hi(hi) {}
  void add(Line nw) { add(1, lo, hi, nw); }
  void add(int x, ll l, ll r, Line nw) {
    ll m = l + (r - l) / 2;
    bool lf = nw.eval(l) < t[x].ln.eval(l), md = nw.eval(m) < t[x].ln.eval(m);
    if (md) swap(t[x].ln, nw);
    if (l == r || nw.c >= LCINF) return;
    if (lf != md) { int c = t[x].l; if (!c) { c = t.size(); t.emplace_back(); t[x].l = c; } add(c, l, m, nw); }
    else          { int c = t[x].r; if (!c) { c = t.size(); t.emplace_back(); t[x].r = c; } add(c, m + 1, r, nw); }
  }
  ll query(ll p) { return query(1, lo, hi, p); }
  ll query(int x, ll l, ll r, ll p) {
    if (!x) return LCINF;
    ll res = t[x].ln.eval(p); if (l == r) return res;
    ll m = l + (r - l) / 2;
    return min(res, p <= m ? query(t[x].l, l, m, p) : query(t[x].r, m + 1, r, p));
  }
};
// CHT use: dp[i] = min_j dp[j] + b[j]*a[i]  -> add Line{b[j],dp[j]}, query(a[i])
