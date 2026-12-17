// array a, blocks of size B: range add, count of elements >= x in [l,r]  (0-indexed)
struct Sqrt {
  int n, B; vector<ll> a, lz; vector<vector<ll>> sorted_;
  Sqrt(vector<ll> v) : n(v.size()), a(v) {
    B = max(1, (int)sqrt(n)); int nb = (n + B - 1) / B; lz.assign(nb, 0); sorted_.resize(nb);
    for (int b = 0; b < nb; b++) rebuild(b);
  }
  // Refreshes and sorts the elements belonging to block b.
  void rebuild(int b) {
    sorted_[b].assign(a.begin() + b * B, a.begin() + min(n, (b + 1) * B)); sort(all(sorted_[b]));
  }
  // Adds v to range [l, r] using direct updates on edge blocks and lazy tags on full blocks.
  void add(int l, int r, ll v) {
    int bl = l / B, br = r / B;
    if (bl == br) { for (int i = l; i <= r; i++) a[i] += v; rebuild(bl); return; }
    for (int i = l; i < (bl + 1) * B; i++) a[i] += v; rebuild(bl);
    for (int i = br * B; i <= r; i++) a[i] += v; rebuild(br);
    for (int b = bl + 1; b < br; b++) lz[b] += v;
  }
  // Counts elements in [l, r] with effective value at least x.
  int count_ge(int l, int r, ll x) {
    int bl = l / B, br = r / B, c = 0;
    if (bl == br) { for (int i = l; i <= r; i++) c += a[i] + lz[bl] >= x; return c; }
    for (int i = l; i < (bl + 1) * B; i++) c += a[i] + lz[bl] >= x;
    for (int i = br * B; i <= r; i++) c += a[i] + lz[br] >= x;
    for (int b = bl + 1; b < br; b++) c += sorted_[b].end() - lower_bound(all(sorted_[b]), x - lz[b]);
    return c;
  }
};
