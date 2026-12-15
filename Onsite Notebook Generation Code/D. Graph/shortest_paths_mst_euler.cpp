vector<ll> dijkstra(int s, const vector<vector<pair<int,ll>>> &g) {
  vector<ll> d(g.size(), INF); priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
  d[s] = 0; pq.push({0, s});
  while (!pq.empty()) {
    auto [du, u] = pq.top(); pq.pop(); if (du > d[u]) continue;
    for (auto [v, w] : g[u]) if (du + w < d[v]) { d[v] = du + w; pq.push({d[v], v}); }
  }
  return d;                                  // parent array: store par[v]=u on relaxation
}
// 0-1 BFS: deque; w==0 -> push_front, w==1 -> push_back; relax if d[v]+w<d[u].
// Floyd: for k for i for j d[i][j]=min(d[i][j], d[i][k]+d[k][j])   (INF = 1e18/4 in ll matrix)
// Bellman-Ford: n-1 rounds over edge list; an extra relaxing round => negative cycle.
// Topological sort (Kahn): indeg[], queue of 0-indeg nodes (priority_queue for lexicographically smallest).
// Kruskal: sort edges by w; DSU unite; add w if merged.
struct Edge { int u, v; ll w; };
ll kruskal(int n, vector<Edge> es, vector<Edge> *mst = nullptr) {   // needs DSU (02_DataStructures/02)
  sort(all(es), [](const Edge &a, const Edge &b) { return a.w < b.w; });
  DSU d(n); ll tot = 0;
  for (auto &e : es) if (d.unite(e.u, e.v)) { tot += e.w; if (mst) mst->pb(e); }
  return tot;
}
// Euler path/circuit (Hierholzer, iterative). eg[u] = {v, edge id}; for undirected add both directions with same id.
// existence: undirected: 0 or 2 odd-degree vertices (start at an odd one); directed: out-in=1 start, in-out=1 end, rest equal.
// always check path.size() == m+1 (connectivity).
const int NE = 2e5 + 5;
vector<pii> eg[NE]; int eit[NE]; vector<char> eused;   // eused.assign(m,0)
vi euler(int s) {
  vi st{s}, path;
  while (!st.empty()) {
    int u = st.back();
    while (eit[u] < (int)eg[u].size() && eused[eg[u][eit[u]].ss]) eit[u]++;
    if (eit[u] == (int)eg[u].size()) { path.pb(u); st.pop_back(); }
    else { auto [v, id] = eg[u][eit[u]++]; eused[id] = 1; st.pb(v); }
  }
  reverse(all(path)); return path;
}
// Matrix-tree theorem: #spanning trees = det(Laplacian with one row & col removed)  (det_mod in 01_Math/07)
