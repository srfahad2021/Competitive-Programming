struct SCC { // Tarjan. comp ids in REVERSE topological order (comp 0 = sink)
  int n, T = 0, C = 0; vector<vi> g; vi tin, low, comp, st; vector<char> on;
  SCC(int n) : n(n), g(n), tin(n, -1), low(n), comp(n, -1), on(n) {}
  // Adds a directed edge u -> v to the graph in O(1) amortized time.
  void add(int u, int v) { g[u].pb(v); }
  // Computes discovery/low-link values and extracts SCCs on the active stack in O(V + E) total time.
  void dfs(int u) {
    tin[u] = low[u] = T++; st.pb(u); on[u] = 1;
    for (int v : g[u]) {
      if (tin[v] < 0) { dfs(v); low[u] = min(low[u], low[v]); }
      else if (on[v]) low[u] = min(low[u], tin[v]);
    }
    if (low[u] == tin[u]) { while (1) { int v = st.back(); st.pop_back(); on[v] = 0; comp[v] = C; if (v == u) break; } C++; }
  }
  // Runs Tarjan DFS over all unvisited vertices to assign SCC IDs in O(V + E) time.
  void run() { for (int i = 0; i < n; i++) if (tin[i] < 0) dfs(i); }
};
struct TwoSat {// variable i: literal 2i = x_i, 2i+1 = !x_i
  int n; SCC s;
  TwoSat(int n) : n(n), s(2 * n) {}
  // Adds two-literal disjunction (a OR b) as implications (!a -> b) and (!b -> a) in O(1) time.
  void clause(int a, int b) { s.add(a ^ 1, b); s.add(b ^ 1, a); }// (a OR b)
  // implications: a -> b is clause(a^1, b);  force a true: clause(a, a)
  // Checks satisfiability and assigns boolean values val[0..n-1] from SCC order in O(n + m) time (m = clauses).
  bool solve(vector<bool> &val) {
    s.run(); val.assign(n, 0);
    for (int i = 0; i < n; i++) { if (s.comp[2*i] == s.comp[2*i+1]) return 0; val[i] = s.comp[2*i] < s.comp[2*i+1]; }
    return 1;
  }
};

// Kosaraju SCC + condensation graph in O(V + E) time; nodes 0..n-1.
struct SCC {
  int n; vector<vi> g, rg, comps, dag;
  vi ord, root; vector<bool> vis;
  // Initializes SCC solver for n vertices in O(n) time.
  SCC(int n) : n(n), g(n), rg(n), root(n, -1), vis(n, false) {}
  // Adds directed edge u -> v to original and reversed graphs in O(1) amortized time.
  void add(int u, int v) { g[u].pb(v); rg[v].pb(u); }
  // Runs DFS and appends vertices in post-order (first pass) or collects an SCC (second pass) in O(V + E) total time.
  void dfs(int u, const vector<vi> &adj, vi &out) {
    vis[u] = true; for (int v : adj[u]) if (!vis[v]) dfs(v, adj, out); out.pb(u);
  }
  // Computes SCCs, root IDs, and condensation DAG adjacency lists in O(V + E) time.
  void build() {
    ord.clear(); comps.clear(); dag.assign(n, {});
    vis.assign(n, false);
    for (int i = 0; i < n; i++) if (!vis[i]) dfs(i, g, ord);
    reverse(all(ord)); vis.assign(n, false);
    for (int v : ord) if (!vis[v]) {
      vi c; dfs(v, rg, c);
      int r = *min_element(all(c));
      for (int u : c) root[u] = r;
      comps.pb(move(c));
    }
    for (int u = 0; u < n; u++)
      for (int v : g[u]) if (root[u] != root[v]) dag[root[u]].pb(root[v]);
  }
};
