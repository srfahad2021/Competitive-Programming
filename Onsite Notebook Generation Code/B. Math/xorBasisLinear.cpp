struct XorBasis {
  ll b[60] = {};
  bool insert(ll x) { // true if x was independent
    for (int i = 59; i >= 0; i--) {
      if (!(x >> i & 1)) continue;
      if (!b[i]) { b[i] = x; return 1; }
      x ^= b[i];
    }
    return 0;
  }
  bool can(ll x) { for (int i = 59; i >= 0; i--) if ((x >> i & 1) && b[i]) x ^= b[i]; return x == 0; }
  ll max_xor() { ll r = 0; for (int i = 59; i >= 0; i--) r = max(r, r ^ b[i]); return r; }
};
// subsequence XOR values: 2^rank distinct; number of subsets giving each = 2^(n-rank)
