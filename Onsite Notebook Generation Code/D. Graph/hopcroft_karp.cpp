struct HK {                                  // left 0..n-1, right 0..m-1
  int n, m; vector<vi> g; vi mu, mv, d;
  HK(int n, int m) : n(n), m(m), g(n), mu(n, -1), mv(m, -1), d(n) {}
  void add(int u, int v) { g[u].pb(v); }
  bool bfs() {
    queue<int> q; bool f = 0;
    for (int i = 0; i < n; i++) if (mu[i] < 0) d[i] = 0, q.push(i); else d[i] = -1;
    while (!q.empty()) {
      int u = q.front(); q.pop();
      for (int v : g[u]) { int w = mv[v]; if (w < 0) f = 1; else if (d[w] < 0) { d[w] = d[u] + 1; q.push(w); } }
    }
    return f;
  }
  bool dfs(int u) {
    for (int v : g[u]) { int w = mv[v]; if (w < 0 || (d[w] == d[u] + 1 && dfs(w))) { mu[u] = v; mv[v] = u; return 1; } }
    d[u] = -1; return 0;
  }
  int run() { int r = 0; while (bfs()) for (int i = 0; i < n; i++) if (mu[i] < 0 && dfs(i)) r++; return r; }
  // min vertex cover (Koenig) after run(): Z = vertices reachable from unmatched left via alternating paths;
  // cover = (left not in Z) + (right in Z)
  pair<vi, vi> cover() {
    vector<char> zl(n, 0), zr(m, 0); queue<int> q;
    for (int i = 0; i < n; i++) if (mu[i] < 0) zl[i] = 1, q.push(i);
    while (!q.empty()) {
      int u = q.front(); q.pop();
      for (int v : g[u]) if (!zr[v] && mu[u] != v) { zr[v] = 1; int w = mv[v]; if (w >= 0 && !zl[w]) zl[w] = 1, q.push(w); }
    }
    vi L, R; for (int i = 0; i < n; i++) if (!zl[i]) L.pb(i); for (int j = 0; j < m; j++) if (zr[j]) R.pb(j);
    return {L, R};
  }
};
