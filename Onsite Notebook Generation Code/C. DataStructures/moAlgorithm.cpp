// Mo's: define add(idx)/rem(idx) acting on global state, cur = current answer.
struct Q { int l, r, id; };
int cur = 0; vector<ll> ans;
void add(int i); void rem(int i);// implement
void mo(vector<Q> q, int n) {// 0-indexed inclusive [l,r]
  int B = max(1, (int)(n / sqrt((double)max<size_t>(1, q.size()))));
  sort(all(q), [&](const Q &a, const Q &b) {
    int x = a.l / B, y = b.l / B; if (x != y) return x < y;
    return (x & 1) ? a.r > b.r : a.r < b.r;  // odd-even trick
  });
  int L = 0, R = -1;
  for (auto &[l, r, id] : q) {
    while (L > l) add(--L);
    while (R < r) add(++R);
    while (L < l) rem(L++);
    while (R > r) rem(R--);
    ans[id] = cur;
  }
}
// ---- Mo with updates: block = n^(2/3); sort by (l/B, r/B, t) ----
// struct QU{int l,r,t,id;}; struct Up{int pos,old,nw;}; vector<Up> ups; int a[]; (add/rem take VALUES)
// state: L=0,R=-1,Tm=0 (number of applied updates)
// applyU(i): p=ups[i].pos; if(L<=p&&p<=R){rem(a[p]);add(ups[i].nw);} a[p]=ups[i].nw;
// undoU(i):  p=ups[i].pos; if(L<=p&&p<=R){rem(a[p]);add(ups[i].old);} a[p]=ups[i].old;
// per query: while(Tm<t)applyU(Tm++); while(Tm>t)undoU(--Tm); then move L,R as above.
