// rerooting: sum of distances from every node, and eccentricity (max distance) of every node.
const int NR = 2e5 + 5;
vi rg[NR]; int rsz[NR], n_;
ll sd[NR], resum[NR]; int down1[NR], down2[NR], upd_[NR], ecc[NR];
void r1(int u, int p) {
  rsz[u] = 1; sd[u] = 0; down1[u] = down2[u] = 0;
  for (int v : rg[u]) if (v != p) {
    r1(v, u); rsz[u] += rsz[v]; sd[u] += sd[v] + rsz[v];
    int d = down1[v] + 1;                    // top-two depths through children
    if (d > down1[u]) down2[u] = down1[u], down1[u] = d; else if (d > down2[u]) down2[u] = d;
  }
}
void r2(int u, int p) { // r1(root,-1); resum[root]=sd[root]; upd_[root]=0; r2(root,-1)
  ecc[u] = max(down1[u], upd_[u]);
  for (int v : rg[u]) if (v != p) {
    resum[v] = resum[u] - rsz[v] + (n_ - rsz[v]);
    int other = (down1[v] + 1 == down1[u]) ? down2[u] : down1[u];
    upd_[v] = max(upd_[u], other) + 1;
    r2(v, u);
  }
}
// general pattern: res[v] = merge(down[v], up[v]); up[child] = f(up[u] combined with siblings' down) via prefix/suffix or top-2.
