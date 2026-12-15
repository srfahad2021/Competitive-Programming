ull mulmod(ull a, ull b, ull m) { return (__uint128_t)a * b % m; }
ull powmod(ull a, ull b, ull m) { ull r = 1; a %= m; for (; b; b >>= 1, a = mulmod(a, a, m)) if (b & 1) r = mulmod(r, a, m); return r; }
// is_prime: deterministic Miller-Rabin primality test for 64-bit integers
bool is_prime(ull n) { // deterministic for n < 3.3e24
  if (n < 2) return 0;
  for (ull p : {2,3,5,7,11,13,17,19,23,29,31,37}) if (n % p == 0) return n == p;
  ull d = n - 1; int s = 0; while (!(d & 1)) d >>= 1, s++;
  for (ull a : {2,3,5,7,11,13,17,19,23,29,31,37}) {
    ull x = powmod(a, d, n);
    if (x == 1 || x == n - 1) continue;
    bool ok = 0;
    for (int i = 1; i < s; i++) { x = mulmod(x, x, n); if (x == n - 1) { ok = 1; break; } }
    if (!ok) return 0;
  }
  return 1;
}
// rho: Pollard's Rho returns a nontrivial factor (1 < d < n) of composite n
ull rho(ull n) {
  if (n % 2 == 0) return 2;
  while (1) {
    ull c = rng() % (n - 1) + 1, x = rng() % n, y = x, d = 1;
    auto f = [&](ull v) { return (mulmod(v, v, n) + c) % n; };
    while (d == 1) { x = f(x); y = f(f(y)); d = __gcd(x > y ? x - y : y - x, n); }
    if (d != n) return d;
  }
}
// factor: appends all prime factors of n (with multiplicity, unsorted) to r
void factor(ull n, vector<ull> &r) {
  if (n == 1) return;
  if (is_prime(n)) { r.pb(n); return; }
  ull d = rho(n); factor(d, r); factor(n / d, r);
}
