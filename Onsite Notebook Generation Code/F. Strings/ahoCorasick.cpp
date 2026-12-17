struct AC { // lowercase. cnt[u] = # patterns ending at u or at any suffix-link ancestor
  vector<array<int,26>> nx; vi link, cnt;
  AC() { nx.assign(1, array<int,26>{}); link = {0}; cnt = {0}; }
  int add(const string &s) {
    int u = 0;
    for (char ch : s) {
      int c = ch - 'a';
      if (!nx[u][c]) { nx[u][c] = sz(nx); nx.pb(array<int,26>{}); link.pb(0); cnt.pb(0); }
      u = nx[u][c];
    }
    cnt[u]++; return u;
  }
  void build() {
    queue<int> q; for (int c = 0; c < 26; c++) if (nx[0][c]) q.push(nx[0][c]);
    while (!q.empty()) {
      int u = q.front(); q.pop(); cnt[u] += cnt[link[u]];
      for (int c = 0; c < 26; c++) {
        int v = nx[u][c];
        if (v) { link[v] = nx[link[u]][c]; q.push(v); } else nx[u][c] = nx[link[u]][c];
      }
    }
  }
  ll run(const string &t) { ll r = 0; int u = 0; for (char ch : t) { u = nx[u][ch - 'a']; r += cnt[u]; } return r; }
};
