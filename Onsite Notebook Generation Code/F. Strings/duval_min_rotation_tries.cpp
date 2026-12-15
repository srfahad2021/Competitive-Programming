vector<string> duval(const string &s) {      // Lyndon factorization (non-increasing sequence of Lyndon words)
  int n = s.size(), i = 0; vector<string> f;
  while (i < n) {
    int j = i + 1, k = i;
    while (j < n && s[k] <= s[j]) { k = (s[k] < s[j]) ? i : k + 1; j++; }
    while (i <= k) { f.pb(s.substr(i, j - k)); i += j - k; }
  }
  return f;
}
int min_rotation(string s) {                 // start index of lexicographically smallest cyclic shift
  s += s; int n = s.size(), i = 0, ans = 0;
  while (i < n / 2) {
    ans = i; int j = i + 1, k = i;
    while (j < n && s[k] <= s[j]) { k = (s[k] < s[j]) ? i : k + 1; j++; }
    while (i <= k) i += j - k;
  }
  return ans;
}
struct XTrie {                               // binary trie on 30 bits: insert/erase, max xor with x, count
  vector<array<int,2>> nx; vi cnt;
  XTrie() { nx.assign(1, {0, 0}); cnt.assign(1, 0); }
  void ins(int x, int d = 1) {
    int u = 0;
    for (int b = 29; b >= 0; b--) {
      int c = x >> b & 1;
      if (!nx[u][c]) { nx[u][c] = sz(nx); nx.pb({0, 0}); cnt.pb(0); }
      u = nx[u][c]; cnt[u] += d;
    }
  }
  int max_xor(int x) {                       // trie must be non-empty
    int u = 0, r = 0;
    for (int b = 29; b >= 0; b--) {
      int c = x >> b & 1, w = nx[u][c ^ 1];
      if (w && cnt[w] > 0) { r |= 1 << b; u = w; } else u = nx[u][c];
    }
    return r;
  }                                          // min xor: go to nx[u][c] first, else nx[u][c^1]
};
struct Trie {                                // string trie (lowercase): ins / count of words with prefix
  vector<array<int,26>> nx; vi pre;
  Trie() { nx.assign(1, array<int,26>{}); pre.assign(1, 0); }
  void ins(const string &s) {
    int u = 0; pre[0]++;
    for (char ch : s) { int c = ch - 'a'; if (!nx[u][c]) { nx[u][c] = sz(nx); nx.pb(array<int,26>{}); pre.pb(0); } u = nx[u][c]; pre[u]++; }
  }
  int prefix_cnt(const string &s) { int u = 0; for (char ch : s) { u = nx[u][ch - 'a']; if (!u) return 0; } return pre[u]; }
};
