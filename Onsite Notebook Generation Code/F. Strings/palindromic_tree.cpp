struct PalTree {                             // eertree, lowercase. node 0: len -1 (odd root), node 1: len 0 (even root)
  vector<array<int,26>> nx; vi len, link; string s; int last;
  PalTree() { nx.assign(2, array<int,26>{}); len = {-1, 0}; link = {0, 0}; last = 1; }
  int getlink(int v) { while (1) { int i = sz(s) - 1; if (i - len[v] - 1 >= 0 && s[i - len[v] - 1] == s[i]) return v; v = link[v]; } }
  void add(char ch) {
    s += ch; int c = ch - 'a', cur = getlink(last);
    if (!nx[cur][c]) {
      int nw = sz(len); len.pb(len[cur] + 2); nx.pb(array<int,26>{});
      link.pb(len[nw] == 1 ? 1 : nx[getlink(link[cur])][c]);
      nx[cur][c] = nw;
    }
    last = nx[cur][c];
  }
  // distinct palindromic substrings = sz(len) - 2.  occurrences: cnt[last]++ per add, then propagate cnt along link (reverse order).
};
