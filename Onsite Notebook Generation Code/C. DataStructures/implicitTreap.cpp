// implicit treap: sequence ops (insert/erase/reverse/range sum). split(first k) / merge
const int TN = 1e6 + 5;
struct Nd { int l, r, sz, pri; ll val, sum; bool rev; } T[TN]; int tcnt = 0;
// Allocates a new treap node with value v and a random heap priority.
int newnode(ll v) { int x = ++tcnt; T[x] = {0, 0, 1, (int)rng(), v, v, 0}; return x; }
// Recalculates node x's subtree size and sum from its children and own value.
void upd(int x) { T[x].sz = T[T[x].l].sz + T[T[x].r].sz + 1; T[x].sum = T[T[x].l].sum + T[T[x].r].sum + T[x].val; }
// Applies a pending range reversal at node x and propagates the flag to its children.
void push(int x) {
  if (T[x].rev) { swap(T[x].l, T[x].r); if (T[x].l) T[T[x].l].rev ^= 1; if (T[x].r) T[T[x].r].rev ^= 1; T[x].rev = 0; }
}
// Divides treap x into a (first k elements) and b (remaining elements).
void split(int x, int k, int &a, int &b) {   // a = first k elements
  if (!x) { a = b = 0; return; }
  push(x);
  if (T[T[x].l].sz >= k) { b = x; split(T[x].l, k, a, T[x].l); }
  else { a = x; split(T[x].r, k - T[T[x].l].sz - 1, T[x].r, b); }
  upd(x);
}
// Combines disjoint ordered treaps a and b into a single treap preserving sequence order.
int merge(int a, int b) {
  if (!a || !b) return a | b;
  if (T[a].pri > T[b].pri) { push(a); T[a].r = merge(T[a].r, b); upd(a); return a; }
  push(b); T[b].l = merge(a, T[b].l); upd(b); return b;
}
// print the treap x insie out vector
void print_treap(int x, vector<ll> &out) {
  if (!x) return; push(x);
  print_treap(T[x].l, out);
  out.push_back(T[x].val);
  print_treap(T[x].r, out);
}
// reverse [l,r] (1-indexed): split(root,r,A,C); split(A,l-1,A,B); T[B].rev^=1; root=merge(merge(A,B),C);
// for an ordered multiset with order statistics use pbds tree (next file)
