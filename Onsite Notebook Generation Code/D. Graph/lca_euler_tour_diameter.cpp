const int NT = 2e5 + 5, LG = 18;             // LG: 2^LG > n
vi tg[NT]; int up[NT][LG], dep[NT], tin[NT], tout[NT], Tt;
void dfs0(int u, int p) {                    // call dfs0(root, root)
  up[u][0] = p; tin[u] = Tt++;
  for (int k = 1; k < LG; k++) up[u][k] = up[up[u][k-1]][k-1];
  for (int v : tg[u]) if (v != p) { dep[v] = dep[u] + 1; dfs0(v, u); }
  tout[u] = Tt;
}
bool anc(int a, int b) { return tin[a] <= tin[b] && tout[b] <= tout[a]; }   // a ancestor of b
int lca(int a, int b) {
  if (anc(a, b)) return a; if (anc(b, a)) return b;
  for (int k = LG - 1; k >= 0; k--) if (!anc(up[a][k], b)) a = up[a][k];
  return up[a][0];
}
int kth_anc(int u, int k) { for (int i = 0; i < LG; i++) if (k >> i & 1) u = up[u][i]; return u; }
int tdist(int a, int b) { return dep[a] + dep[b] - 2 * dep[lca(a, b)]; }
// diameter: BFS/DFS from any node -> farthest a; from a -> farthest b; diameter = dist(a,b).
vi bfs_dist(int s, int n) {
  vi d(n, -1); queue<int> q; q.push(s); d[s] = 0;
  while (!q.empty()) { int u = q.front(); q.pop(); for (int v : tg[u]) if (d[v] < 0) d[v] = d[u] + 1, q.push(v); }
  return d;
}
