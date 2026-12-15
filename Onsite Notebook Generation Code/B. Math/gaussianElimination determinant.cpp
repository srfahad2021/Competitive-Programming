// returns 0 = no solution, 1 = unique, 2 = infinite. a is n x (m+1), last column = rhs
const double EPS = 1e-9;
// solves n x m real linear system via Gauss-Jordan elimination with partial pivoting (0=none, 1=unique, 2=infinite)
int gauss(vector<vector<double>> a, vector<double> &ans) {          // doubles
  int n = a.size(), m = a[0].size() - 1; vi where(m, -1);
  for (int col = 0, row = 0; col < m && row < n; col++) {
    int sel = row;
    for (int i = row; i < n; i++) if (fabs(a[i][col]) > fabs(a[sel][col])) sel = i;
    if (fabs(a[sel][col]) < EPS) continue;
    swap(a[sel], a[row]); where[col] = row;
    for (int i = 0; i < n; i++) if (i != row) {
      double c = a[i][col] / a[row][col];
      for (int j = col; j <= m; j++) a[i][j] -= a[row][j] * c;
    }
    row++;
  }
  ans.assign(m, 0);
  for (int i = 0; i < m; i++) if (where[i] != -1) ans[i] = a[where[i]][m] / a[where[i]][i];
  for (int i = 0; i < n; i++) {
    double s = 0; for (int j = 0; j < m; j++) s += ans[j] * a[i][j];
    if (fabs(s - a[i][m]) > EPS) return 0;
  }
  for (int i = 0; i < m; i++) if (where[i] == -1) return 2;
  return 1;
}
// solves n x m linear system modulo prime MOD via modular Gauss-Jordan elimination (0=none, 1=unique, 2=infinite)
int gauss_mod(vector<vector<ll>> a, vector<ll> &ans) { // mod prime MOD
  int n = a.size(), m = a[0].size() - 1; vi where(m, -1);
  for (int col = 0, row = 0; col < m && row < n; col++) {
    int sel = -1; for (int i = row; i < n; i++) if (a[i][col]) { sel = i; break; }
    if (sel < 0) continue;
    swap(a[sel], a[row]); where[col] = row;
    ll iv = pw(a[row][col], MOD - 2);
    for (int j = col; j <= m; j++) a[row][j] = a[row][j] * iv % MOD;
    for (int i = 0; i < n; i++) if (i != row && a[i][col]) {
      ll c = a[i][col];
      for (int j = col; j <= m; j++) a[i][j] = ((a[i][j] - c * a[row][j]) % MOD + MOD) % MOD;
    }
    row++;
  }
  ans.assign(m, 0);
  for (int i = 0; i < m; i++) if (where[i] != -1) ans[i] = a[where[i]][m];
  for (int i = 0; i < n; i++) {
    ll s = 0; for (int j = 0; j < m; j++) s = (s + ans[j] * a[i][j]) % MOD;
    if (s != a[i][m]) return 0;
  }
  for (int i = 0; i < m; i++) if (where[i] == -1) return 2;
  return 1;
}
// solves n x m system of XOR equations over GF(2) using bitsets (returns -1 if inconsistent else rank)
// GF(2): a[i][0..m-1] coefs, a[i][m] rhs. returns -1 if no solution else rank. #solutions = 2^(m-rank)
template<int N> int gauss_xor(vector<bitset<N>> a, int n, int m, bitset<N> &ans) {
  vi where(m, -1); int row = 0;
  for (int col = 0; col < m && row < n; col++) {
    int p = -1; for (int i = row; i < n; i++) if (a[i][col]) { p = i; break; }
    if (p < 0) continue;
    swap(a[p], a[row]); where[col] = row;
    for (int i = 0; i < n; i++) if (i != row && a[i][col]) a[i] ^= a[row];
    row++;
  }
  ans.reset();
  for (int i = 0; i < m; i++) if (where[i] != -1) ans[i] = a[where[i]][m];
  for (int i = row; i < n; i++) if (a[i][m]) return -1;
  return row;
}
//computes determinant of an n x n matrix modulo prime MOD via row reduction in O(n^3)
ll det_mod(vector<vector<ll>> a) { // determinant mod MOD (matrix-tree: det of Laplacian minus 1 row/col)
  int n = a.size(); ll d = 1;
  for (int i = 0; i < n; i++) {
    int p = -1; for (int j = i; j < n; j++) if (a[j][i]) { p = j; break; }
    if (p < 0) return 0;
    if (p != i) { swap(a[p], a[i]); d = MOD - d; }
    d = d * a[i][i] % MOD; ll iv = pw(a[i][i], MOD - 2);
    for (int j = i + 1; j < n; j++) {
      ll f = a[j][i] * iv % MOD;
      if (f) for (int k = i; k < n; k++) a[j][k] = ((a[j][k] - f * a[i][k]) % MOD + MOD) % MOD;
    }
  }
  return d;
}
