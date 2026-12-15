struct DSU { // plain DSU (path compression)
  vi p, siz;
  DSU(int n) : p(n + 1), siz(n + 1, 1) { iota(all(p), 0); }
  int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
  bool unite(int a, int b) {                 // true if merged
    a = find(a); b = find(b); if (a == b) return 0;
    if (siz[a] < siz[b]) swap(a, b);
    p[b] = a; siz[a] += siz[b]; return 1;
  }
};

struct RDSU { // rollback + parity (bipartite) DSU
  vi p, siz, w;   // w[u] = parity of edge u -> p[u]
  vector<array<int, 3>> op; // {child root or -1, old w, old ok}
  bool ok = true; // false once an odd cycle exists
  RDSU(int n = 0) : p(n + 1), siz(n + 1, 1), w(n + 1) { iota(all(p), 0); }
  pii find(int u) { // {root, parity of u to root}
    int x = 0;
    while (p[u] != u) x ^= w[u], u = p[u];
    return {u, x};
  }
  void merge(int u, int v) { // add edge u-v (always pushes exactly 1 op)
    auto [a, x] = find(u);
    auto [b, y] = find(v);
    op.pb({-1, 0, ok});
    if (a == b) { if (x == y) ok = false; return; } // same color -> odd cycle
    if (siz[a] > siz[b]) swap(a, b);
    op.back() = {a, w[a], ok};
    p[a] = b; w[a] = x ^ y ^ 1; siz[b] += siz[a];
  }
  void undo() { // remove last added edge
    auto [a, ow, f] = op.back();
    op.pop_back();
    ok = f;
    if (a < 0) return;
    siz[p[a]] -= siz[a]; p[a] = a; w[a] = ow;
  }
  int snap() { return op.size(); }
  void rollback(int s) { while ((int)op.size() > s) undo(); }
  bool same(int u, int v) { return find(u).first == find(v).first; }
  // for plain (non-parity) connectivity just ignore ok / parity
};

struct DSUQueue { // queue of edges: push back, pop oldest front
  RDSU D; // amortized O(log m) DSU ops per operation
  vector<array<int, 3>> S; // {x, y, type}
  DSUQueue(int n) : D(n) {}
  void push(array<int, 3> e) { D.merge(e[0], e[1]); S.pb(e); }
  void push(int x, int y) { push({x, y, 0}); }
  void pop() {
    vector<array<int, 3>> t[2];
    do {
      t[S.back()[2]].pb(S.back());
      S.pop_back(); D.undo();
    } while (t[1].size() < t[0].size() && !S.empty());
    if (t[1].empty()) {
      for (auto e : t[0]) { e[2] = 1; push(e); }
    } else {
      for (int i : {0, 1}) {
        reverse(all(t[i]));
        for (auto e : t[i]) push(e);
      }
    }
    S.pop_back(); D.undo(); // oldest edge is now on top
  }
  bool ok() { return D.ok; } // is current window bipartite?
  bool same(int u, int v) { return D.same(u, v); }
};
// Usage:
//   DSU d(n); d.unite(u, v); d.find(u);
//   RDSU r(n); int s = r.snap(); r.merge(u, v); r.rollback(s); r.ok;
//   DSUQueue q(n); q.push(u, v); q.pop(); q.ok();
// Offline dynamic connectivity: segment tree over time, add edge to O(log) nodes,
// DFS with snap()/rollback().