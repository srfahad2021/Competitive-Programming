vi pi_func(const string &s) {                // prefix function (KMP). occurrences of p in t: pi of p+'#'+t, value == |p|
  int n = s.size(); vi p(n);
  for (int i = 1; i < n; i++) { int j = p[i-1]; while (j && s[i] != s[j]) j = p[j-1]; if (s[i] == s[j]) j++; p[i] = j; }
  return p;
}
vi z_func(const string &s) {                 // z[i] = LCP(s, s[i..]), z[0]=0
  int n = s.size(); vi z(n);
  for (int i = 1, l = 0, r = 0; i < n; i++) {
    if (i < r) z[i] = min(r - i, z[i - l]);
    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
    if (i + z[i] > r) l = i, r = i + z[i];
  }
  return z;
}
// period of s: smallest p with p | n and pi[n-1] == n-p  (p = n - pi[n-1] if it divides n, else n)
