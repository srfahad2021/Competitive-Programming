template<class T> struct BIT { // 1-indexed
  int n; vector<T> t;
  BIT(int n = 0) : n(n), t(n + 1) {}
  void add(int i, T v) { for (; i <= n; i += i & -i) t[i] += v; }
  T sum(int i) { T r = 0; for (; i > 0; i -= i & -i) r += t[i]; return r; }
  T sum(int l, int r) { return sum(r) - sum(l - 1); }
  int lower_bound(T v) { // smallest p with prefix(p) >= v (values >= 0); n+1 if none
    int pos = 0;
    for (int k = 1 << __lg(max(n, 1)); k; k >>= 1)
      if (pos + k <= n && t[pos + k] < v) { pos += k; v -= t[pos]; }
    return pos + 1;
  }
};
struct RangeBIT { // range add, range sum, 1-indexed
  BIT<ll> a, b; int n;
  RangeBIT(int n) : a(n), b(n), n(n) {}
  void add(int l, int r, ll v) { a.add(l, v); a.add(r + 1, -v); b.add(l, v * (l - 1)); b.add(r + 1, -v * r); }
  ll pre(int i) { return a.sum(i) * i - b.sum(i); }
  ll sum(int l, int r) { return pre(r) - pre(l - 1); }
};
