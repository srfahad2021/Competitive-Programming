// bridges, articulation points, vertex-BCCs. g[u] = {v, edge id}; ids 0..m-1 (multi-edge safe). call dfs(root,-1)
// Computes discovery/low-link values, bridges, articulation points, and vertex-BCCs in O(V + E) total time.
void dfs(int u, int pe) { ... }
const int NL = 2e5 + 5;
vector<pii> g[NL]; int tin_[NL], low_[NL], Tm; bool isAP[NL];
vi bridges, stk; vector<vi> bcc;
void dfs(int u, int pe) {
  tin_[u] = low_[u] = ++Tm; stk.pb(u); int ch = 0;
  for (auto [v, id] : g[u]) {
    if (id == pe) continue;
    if (tin_[v]) low_[u] = min(low_[u], tin_[v]);
    else {
      dfs(v, id); low_[u] = min(low_[u], low_[v]); ch++;
      if (low_[v] > tin_[u]) bridges.pb(id);
      if (low_[v] >= tin_[u]) {
        if (pe != -1) isAP[u] = 1;
        bcc.pb({u}); while (1) { int x = stk.back(); stk.pop_back(); bcc.back().pb(x); if (x == v) break; }
      }
    }
  }
  if (pe == -1 && ch > 1) isAP[u] = 1;
}
// 2-edge-connected components: remove bridges, take connected components (or DFS stack trick).
// block-cut tree: one node per BCC + one per articulation point.
