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


// Segment Tree by nahif
struct Node {
  ll val, lazy;
  Node(ll _val = 0, ll _lazy = 0) : val(_val), lazy(_lazy) {}
};
class SegmentTree {
  public:
    int n;
    vector<Node> tree;
    vector<ll> a;
    SegmentTree(int _n, const vector<ll>& _a) {
      n = _n; a = _a; tree.assign(4 * n + 1, Node()); build(1, 1, n);
    }
    void apply(int node, int l, int r, ll add) {
      tree[node].val  += add * (r - l + 1);
      tree[node].lazy += add;
    }
    void push(int node, int l, int r) {
      if (tree[node].lazy == 0) return;
      int mid = (l + r) / 2;
      apply(2 * node, l, mid, tree[node].lazy);
      apply(2 * node + 1, mid + 1, r, tree[node].lazy);
      tree[node].lazy = 0;
    }
    void merge_node(int node, int left, int right) {
      tree[node].val = tree[left].val + tree[right].val;
    }
    ll query_node(ll a, ll b) {return a + b;}
    void build(int node, int l, int r) {
      if (l == r) { tree[node] = Node(a[l], 0); return;}
      int mid = (l + r) / 2;
      build(2 * node, l, mid);
      build(2 * node + 1, mid + 1, r);
      merge_node(node, 2 * node, 2 * node + 1);
    }
    void update_range(int node, int l, int r, int b, int e, ll add) {
      if (l > e || r < b) return;
      if (l >= b && r <= e) apply(node, l, r, add); return;
      push(node, l, r); int mid = (l + r) / 2;
      update_range(2 * node, l, mid, b, e, add);
      update_range(2 * node + 1, mid + 1, r, b, e, add);
      merge_node(node, 2 * node, 2 * node + 1);
    }
    ll query(int node, int l, int r, int b, int e) {
      if (l > e || r < b) return 0;
      if (l >= b && r <= e) return tree[node].val;
      push(node, l, r); int mid = (l + r) / 2;
      return query_node(query(2 * node, l, mid, b, e), query(2 * node + 1, mid + 1, r, b, e));
    }
};