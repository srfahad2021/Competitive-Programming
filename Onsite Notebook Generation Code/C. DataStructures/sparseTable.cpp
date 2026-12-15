template<class T> struct Sparse {            // static RMQ (min), 0-indexed, query [l,r]
  vector<vector<T>> t;
  Sparse(const vector<T> &a) {
    int n = a.size(), K = __lg(n) + 1; t.assign(K, a);
    for (int k = 1; k < K; k++) for (int i = 0; i + (1 << k) <= n; i++) t[k][i] = min(t[k-1][i], t[k-1][i + (1 << (k-1))]);
  }
  T q(int l, int r) { int k = __lg(r - l + 1); return min(t[k][l], t[k][r - (1 << k) + 1]); }
};
