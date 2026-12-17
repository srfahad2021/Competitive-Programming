const int NT = 2e5 + 5, LG = 18;             // LG: 2^LG > n
vi tg[NT]; int up[NT][LG], dep[NT], tin[NT], tout[NT], Tt;
// Precomputes binary-lifting ancestors up[][], depths dep[], and Euler intervals [tin, tout) in O(n log n) total time.
void dfs0(int u, int p) {                    // call dfs0(root, root)
  up[u][0] = p; tin[u] = Tt++;
  for (int k = 1; k < LG; k++) up[u][k] = up[up[u][k-1]][k-1];
  for (int v : tg[u]) if (v != p) { dep[v] = dep[u] + 1; dfs0(v, u); }
  tout[u] = Tt;
}
// Returns true if node a is an ancestor of node b in the rooted tree in O(1) time.
bool anc(int a, int b) { return tin[a] <= tin[b] && tout[b] <= tout[a]; }   // a ancestor of b
// Finds the lowest common ancestor of nodes a and b using binary lifting and ancestry checks in O(log n) time.
int lca(int a, int b) {
  if (anc(a, b)) return a; if (anc(b, a)) return b;
  for (int k = LG - 1; k >= 0; k--) if (!anc(up[a][k], b)) a = up[a][k];
  return up[a][0];
}
// Jumps up k ancestors from node u using the binary representation of k in O(log k) time.
int kth_anc(int u, int k) { for (int i = 0; i < LG; i++) if (k >> i & 1) u = up[u][i]; return u; }
// Computes the shortest simple-path distance between nodes a and b in a tree in O(log n) time.
int tdist(int a, int b) { return dep[a] + dep[b] - 2 * dep[lca(a, b)]; }
// diameter: BFS/DFS from any node -> farthest a; from a -> farthest b; diameter = dist(a,b).
// Computes shortest hop distances from source s to all n nodes in an unweighted tree/graph in O(n) time.
vi bfs_dist(int s, int n) {
  vi d(n, -1); queue<int> q; q.push(s); d[s] = 0;
  while (!q.empty()) { int u = q.front(); q.pop(); for (int v : tg[u]) if (d[v] < 0) d[v] = d[u] + 1, q.push(v); }
  return d;
}
