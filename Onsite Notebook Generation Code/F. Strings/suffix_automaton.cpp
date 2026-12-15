struct SAM {                                 // lowercase letters; distinct substrings = sum(len[v]-len[link[v]])
  struct St { int len = 0, link = -1; array<int,26> nx; St() { nx.fill(-1); } };
  vector<St> st; int last = 0;
  SAM() { st.emplace_back(); }
  void add(char ch) {
    int c = ch - 'a', cur = st.size(); st.emplace_back(); st[cur].len = st[last].len + 1;
    int p = last;
    while (p != -1 && st[p].nx[c] < 0) { st[p].nx[c] = cur; p = st[p].link; }
    if (p < 0) st[cur].link = 0;
    else {
      int q = st[p].nx[c];
      if (st[p].len + 1 == st[q].len) st[cur].link = q;
      else {
        int cl = st.size(); st.push_back(st[q]); st[cl].len = st[p].len + 1;
        while (p != -1 && st[p].nx[c] == q) { st[p].nx[c] = cl; p = st[p].link; }
        st[q].link = st[cur].link = cl;
      }
    }
    last = cur;
  }
};
// occurrences: mark cnt=1 on non-clone states (those created as 'cur'), then propagate cnt to link in decreasing len order.