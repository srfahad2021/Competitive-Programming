// k-th smallest in a[l..r]: compress values to [0,m), version i = first i elements. O(log m) per query
const int PN = 20 * 200005;
int lc[PN], rc[PN], cntp[PN], ptot = 0;
int pins(int prev, int l, int r, int pos) {
  int x = ++ptot; lc[x] = lc[prev]; rc[x] = rc[prev]; cntp[x] = cntp[prev] + 1;
  if (l == r) return x;
  int m = (l + r) / 2;
  if (pos <= m) lc[x] = pins(lc[prev], l, m, pos); else rc[x] = pins(rc[prev], m + 1, r, pos);
  return x;
}
int pkth(int u, int v, int l, int r, int k) {  // u = root[l-1], v = root[r]; k 1-indexed
  if (l == r) return l;
  int m = (l + r) / 2, c = cntp[lc[v]] - cntp[lc[u]];
  return k <= c ? pkth(lc[u], lc[v], l, m, k) : pkth(rc[u], rc[v], m + 1, r, k - c);
}
// root[0]=0; for i=1..n: root[i]=pins(root[i-1],0,m-1,comp(a[i])); answer: vals[pkth(root[l-1],root[r],0,m-1,k)]
