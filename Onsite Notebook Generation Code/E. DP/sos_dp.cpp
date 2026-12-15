const int BSOS = 20;                         // f[mask] initially cnt of exact mask
// sum over subsets: f[mask] = sum f[sub], sub subset of mask
void sos_subset(vector<ll> &f, int B = BSOS) { for (int i = 0; i < B; i++) for (int m = 0; m < (1 << B); m++) if (m >> i & 1) f[m] += f[m ^ (1 << i)]; }
// sum over supersets
void sos_superset(vector<ll> &f, int B = BSOS) { for (int i = 0; i < B; i++) for (int m = (1 << B) - 1; m >= 0; m--) if (!(m >> i & 1)) f[m] += f[m ^ (1 << i)]; }
// #pairs with (a&b)==0 for a: superset sums of complement... g[~a & full] from subset-sum array
