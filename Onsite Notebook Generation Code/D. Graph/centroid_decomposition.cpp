const int NC = 2e5 + 5;
vi cg[NC]; int csz[NC], cpar[NC]; bool dead[NC];
int calc(int u, int p) { csz[u] = 1; for (int v : cg[u]) if (v != p && !dead[v]) csz[u] += calc(v, u); return csz[u]; }
int find_c(int u, int p, int tot) {
  for (int v : cg[u]) if (v != p && !dead[v] && csz[v] * 2 > tot) return find_c(v, u, tot);
  return u;
}
void decomp(int u, int p) { // decomp(0,-1); cpar = parent in centroid tree
  int c = find_c(u, -1, calc(u, -1)); dead[c] = 1; cpar[c] = p;
  // ---- process all paths through c here: for each child subtree gather (depth, ...), combine with
  //      data of earlier subtrees (count with array indexed by depth), then clear ----
  for (int v : cg[c]) if (!dead[v]) decomp(v, c);
}
// centroid-tree queries: walk c = v, cpar[c], ... (O(log n) ancestors), store dist(v, c) via LCA or per-level arrays
