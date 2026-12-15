vi suffix_array(string s) {                  // O(n log n), cyclic-shift doubling with sentinel
  s += char(0); int n = s.size();
  vi p(n), c(n), cnt(max(256, n), 0);
  for (int i = 0; i < n; i++) cnt[(unsigned char)s[i]]++;
  for (int i = 1; i < 256; i++) cnt[i] += cnt[i-1];
  for (int i = 0; i < n; i++) p[--cnt[(unsigned char)s[i]]] = i;
  c[p[0]] = 0; int cl = 1;
  for (int i = 1; i < n; i++) { if (s[p[i]] != s[p[i-1]]) cl++; c[p[i]] = cl - 1; }
  vi pn(n), cn(n);
  for (int h = 0; (1 << h) < n; h++) {
    for (int i = 0; i < n; i++) { pn[i] = p[i] - (1 << h); if (pn[i] < 0) pn[i] += n; }
    fill(cnt.begin(), cnt.begin() + cl, 0);
    for (int i = 0; i < n; i++) cnt[c[pn[i]]]++;
    for (int i = 1; i < cl; i++) cnt[i] += cnt[i-1];
    for (int i = n - 1; i >= 0; i--) p[--cnt[c[pn[i]]]] = pn[i];
    cn[p[0]] = 0; cl = 1;
    for (int i = 1; i < n; i++) {
      pii cu = {c[p[i]], c[(p[i] + (1 << h)) % n]}, pr = {c[p[i-1]], c[(p[i-1] + (1 << h)) % n]};
      if (cu != pr) cl++; cn[p[i]] = cl - 1;
    }
    c.swap(cn);
  }
  p.erase(p.begin()); return p;              // p[i] = start of i-th smallest suffix
}
vi lcp_array(const string &s, const vi &sa) { // lcp[i] = LCP(sa[i], sa[i+1]), size n-1 (Kasai)
  int n = s.size(); vi rk(n), lcp(max(0, n - 1)); for (int i = 0; i < n; i++) rk[sa[i]] = i;
  for (int i = 0, k = 0; i < n; i++) {
    if (rk[i] == n - 1) { k = 0; continue; }
    int j = sa[rk[i] + 1];
    while (i + k < n && j + k < n && s[i+k] == s[j+k]) k++;
    lcp[rk[i]] = k; if (k) k--;
  }
  return lcp;
}
// distinct substrings = n(n+1)/2 - sum(lcp).  LCP(suffix i, suffix j) = min lcp[rk[i]..rk[j]-1] (Sparse table on lcp).