struct SCC { // Tarjan. comp ids in REVERSE topological order (comp 0 = sink)
  int n, T = 0, C = 0; vector<vi> g; vi tin, low, comp, st; vector<char> on;
  SCC(int n) : n(n), g(n), tin(n, -1), low(n), comp(n, -1), on(n) {}
  void add(int u, int v) { g[u].pb(v); }
  void dfs(int u) {
    tin[u] = low[u] = T++; st.pb(u); on[u] = 1;
    for (int v : g[u]) {
      if (tin[v] < 0) { dfs(v); low[u] = min(low[u], low[v]); }
      else if (on[v]) low[u] = min(low[u], tin[v]);
    }
    if (low[u] == tin[u]) { while (1) { int v = st.back(); st.pop_back(); on[v] = 0; comp[v] = C; if (v == u) break; } C++; }
  }
  void run() { for (int i = 0; i < n; i++) if (tin[i] < 0) dfs(i); }
};
struct TwoSat {                              // variable i: literal 2i = x_i, 2i+1 = !x_i
  int n; SCC s;
  TwoSat(int n) : n(n), s(2 * n) {}
  void clause(int a, int b) { s.add(a ^ 1, b); s.add(b ^ 1, a); }   // (a OR b)
  // implications: a -> b is clause(a^1, b);  force a true: clause(a, a)
  bool solve(vector<bool> &val) {
    s.run(); val.assign(n, 0);
    for (int i = 0; i < n; i++) { if (s.comp[2*i] == s.comp[2*i+1]) return 0; val[i] = s.comp[2*i] < s.comp[2*i+1]; }
    return 1;
  }
};
