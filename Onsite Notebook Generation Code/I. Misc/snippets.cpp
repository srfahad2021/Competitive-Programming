// ---- __int128 print / read ----
ostream &operator<<(ostream &o, __int128 x) {
  if (x < 0) { o << '-'; x = -x; }
  if (x > 9) o << (__int128)(x / 10);
  return o << (char)('0' + (int)(x % 10));
}
// ---- coordinate compression ----
// vi v = a; sort(all(v)); v.erase(unique(all(v)), v.end());  int id = lower_bound(all(v), x) - v.begin();
// ---- offline queries: sort queries by key, process with BIT/DSU; answers stored by query id ----
// ---- fast input (use if cin too slow) ----
static char buf[1 << 25]; size_t bl = 0, bp = 0;
inline int gc() { if (bp == bl) { bl = fread(buf, 1, sizeof buf, stdin); bp = 0; if (!bl) return -1; } return buf[bp++]; }
inline ll readll() { int c = gc(); while (c != '-' && (c < '0' || c > '9')) c = gc(); int s = 1; if (c == '-') s = -1, c = gc(); ll x = 0; for (; c >= '0' && c <= '9'; c = gc()) x = x * 10 + c - '0'; return x * s; }
// ---- bit tricks ----
// lowbit x&-x | popcount __builtin_popcountll | log2 floor __lg | ctz __builtin_ctzll | clz __builtin_clzll
// next mask with same popcount: c=x&-x, r=x+c, x=(((r^x)>>2)/c)|r
// iterate subsets of m: for(s=m;s;s=(s-1)&m)  | all masks of popcount k: Gosper above
// ---- misc STL ----
// next_permutation, nth_element, partial_sum, iota, lower_bound/upper_bound, unique, rotate, shuffle(all(v),rng)
// bitset<N>: _Find_first(), _Find_next(i), count(), any()
// ---- random ----
// int rnd(int l,int r){return l+rng()%(r-l+1);}
// ---- ternary search (unimodal, max): while(r-l>eps){m1=l+(r-l)/3;m2=r-(r-l)/3; if(f(m1)<f(m2))l=m1;else r=m2;}  integers: loop while(r-l>2) then brute
// ---- binary search on answer: lo/hi invariants; for doubles use fixed 100 iterations ----
