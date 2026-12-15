// implicit treap: sequence ops (insert/erase/reverse/range sum). split(first k) / merge
const int TN = 1e6 + 5;
struct Nd { int l, r, sz, pri; ll val, sum; bool rev; } T[TN]; int tcnt = 0;
int newnode(ll v) { int x = ++tcnt; T[x] = {0, 0, 1, (int)rng(), v, v, 0}; return x; }
void upd(int x) { T[x].sz = T[T[x].l].sz + T[T[x].r].sz + 1; T[x].sum = T[T[x].l].sum + T[T[x].r].sum + T[x].val; }
void push(int x) {
  if (T[x].rev) { swap(T[x].l, T[x].r); if (T[x].l) T[T[x].l].rev ^= 1; if (T[x].r) T[T[x].r].rev ^= 1; T[x].rev = 0; }
}
void split(int x, int k, int &a, int &b) {   // a = first k elements
  if (!x) { a = b = 0; return; }
  push(x);
  if (T[T[x].l].sz >= k) { b = x; split(T[x].l, k, a, T[x].l); }
  else { a = x; split(T[x].r, k - T[T[x].l].sz - 1, T[x].r, b); }
  upd(x);
}
int merge(int a, int b) {
  if (!a || !b) return a | b;
  if (T[a].pri > T[b].pri) { push(a); T[a].r = merge(T[a].r, b); upd(a); return a; }
  push(b); T[b].l = merge(a, T[b].l); upd(b); return b;
}
// reverse [l,r] (1-indexed): split(root,r,A,C); split(A,l-1,A,B); T[B].rev^=1; root=merge(merge(A,B),C);
// for an ordered multiset with order statistics use pbds tree (next file)
