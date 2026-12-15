// HLD (vertex weights) + SegTree from 02_DataStructures/03 (point set, range query [l,r) -- commutative comb)
const int NH = 2e5 + 5;
vi hg[NH]; int hpar[NH], hdep[NH], hsiz[NH], heavy[NH], head[NH], pos_[NH], hcur; SegTree seg(0);
void hdfs1(int u, int p) {
  hpar[u] = p; hsiz[u] = 1; heavy[u] = -1;
  for (int v : hg[u]) if (v != p) {
    hdep[v] = hdep[u] + 1; hdfs1(v, u); hsiz[u] += hsiz[v];
    if (heavy[u] < 0 || hsiz[v] > hsiz[heavy[u]]) heavy[u] = v;
  }
}
void hdfs2(int u, int h) {
  head[u] = h; pos_[u] = hcur++;
  if (heavy[u] >= 0) hdfs2(heavy[u], h);
  for (int v : hg[u]) if (v != hpar[u] && v != heavy[u]) hdfs2(v, v);
}
// init: hdfs1(root,-1); hcur=0; hdfs2(root,root); seg=SegTree(n); seg.set(pos_[u],w[u]) for all u
ll path_query(int u, int v) {
  ll r = seg.E;
  while (head[u] != head[v]) {
    if (hdep[head[u]] < hdep[head[v]]) swap(u, v);
    r = seg.comb(r, seg.qry(pos_[head[u]], pos_[u] + 1)); u = hpar[head[u]];
  }
  if (hdep[u] > hdep[v]) swap(u, v);         // u is now the LCA
  return seg.comb(r, seg.qry(pos_[u], pos_[v] + 1));
}
// subtree of u = positions [pos_[u], pos_[u]+hsiz[u]).  Edge weights: store on child vertex, query pos_[u]+1 on last step.
