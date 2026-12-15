// small-to-large on tree (sack). Example: number of distinct colors in each subtree.
const int NK = 2e5 + 5;
vi sg[NK]; int col[NK], cntc[NK], ansk[NK], stin[NK], stout[NK], ver[NK], ssz[NK], sheavy[NK], Ts, distinct_;
void sdfs0(int u, int p) {
  ssz[u] = 1; stin[u] = Ts; ver[Ts++] = u; sheavy[u] = -1;
  for (int v : sg[u]) if (v != p) { sdfs0(v, u); ssz[u] += ssz[v]; if (sheavy[u] < 0 || ssz[v] > ssz[sheavy[u]]) sheavy[u] = v; }
  stout[u] = Ts;
}
void sadd(int x) { if (cntc[col[x]]++ == 0) distinct_++; }
void srem(int x) { if (--cntc[col[x]] == 0) distinct_--; }
void sack(int u, int p, bool keep) {         // sdfs0(root,-1) first; sack(root,-1,1)
  for (int v : sg[u]) if (v != p && v != sheavy[u]) sack(v, u, 0);
  if (sheavy[u] >= 0) sack(sheavy[u], u, 1);
  sadd(u);
  for (int v : sg[u]) if (v != p && v != sheavy[u]) for (int i = stin[v]; i < stout[v]; i++) sadd(ver[i]);
  ansk[u] = distinct_;
  if (!keep) for (int i = stin[u]; i < stout[u]; i++) srem(ver[i]);
}
