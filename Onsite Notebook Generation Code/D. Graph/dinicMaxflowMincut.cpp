// O(V^2 E)
struct Dinic {
  struct E { int to; ll cap; };
  vector<E> e; vector<vi> g; vi lvl, it; int n, s, t;
  Dinic(int n) : g(n), lvl(n), it(n), n(n) {}
  // Adds a directed edge u -> v with capacity c and its reverse residual edge v -> u with capacity rc.
  void add(int u, int v, ll c, ll rc = 0) {   // rc = reverse cap (undirected edge: rc = c)
    g[u].pb(e.size()); e.pb({v, c}); g[v].pb(e.size()); e.pb({u, rc});
  }
  // Builds shortest-path levels lvl[] from source s along positive-capacity edges and reports if t is reachable.
  bool bfs() {
    fill(all(lvl), -1); queue<int> q; q.push(s); lvl[s] = 0;
    while (!q.empty()) {
      int u = q.front(); q.pop();
      for (int id : g[u]) if (e[id].cap > 0 && lvl[e[id].to] < 0) { lvl[e[id].to] = lvl[u] + 1; q.push(e[id].to); }
    }
    return lvl[t] >= 0;
  }
  // Pushes blocking flow along level-increasing edges from u to t while advancing current-arc index it[u].
  ll dfs(int u, ll f) {
    if (u == t) return f;
    for (int &i = it[u]; i < (int)g[u].size(); i++) {
      int id = g[u][i], v = e[id].to;
      if (e[id].cap > 0 && lvl[v] == lvl[u] + 1) {
        ll d = dfs(v, min(f, e[id].cap));
        if (d > 0) { e[id].cap -= d; e[id ^ 1].cap += d; return d; }
      }
    }
    return 0;
  }
  // Repeatedly runs BFS level construction and DFS blocking flow until t is unreachable from s.
  ll maxflow(int s_, int t_) {
    s = s_; t = t_; ll fl = 0;
    while (bfs()) { fill(all(it), 0); while (ll f = dfs(s, INF)) fl += f; }
    return fl;
  }
  // min cut: after maxflow, S side = {v : lvl[v] >= 0}; cut edges go S->T with cap 0 (original cap > 0)
};
// Koenig: bipartite max matching = min vertex cover; max independent set = V - matching
// Min path cover (DAG, vertex-disjoint) = n - max matching on split graph
