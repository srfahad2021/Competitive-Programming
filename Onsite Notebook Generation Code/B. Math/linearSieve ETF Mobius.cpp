// phi[n]: count of 1 <= k <= n with gcd(k, n) == 1 (Euler's totient)
// mu[n]: 1 if n==1, 0 if prime^2|n, (-1)^k if n is product of k distinct primes (Mobius)
const int NS = 1e6 + 5;
int spf[NS], mu[NS], phi[NS]; vi primes;
void sieve() {// linear sieve: spf, mu, phi
  mu[1] = phi[1] = 1;
  for (int i = 2; i < NS; i++) {
    if (!spf[i]) { spf[i] = i; primes.pb(i); mu[i] = -1; phi[i] = i - 1; }
    for (int p : primes) {
      if (p > spf[i] || (ll)i * p >= NS) break;
      spf[i*p] = p;
      if (i % p == 0) { mu[i*p] = 0; phi[i*p] = phi[i] * p; }
      else { mu[i*p] = -mu[i]; phi[i*p] = phi[i] * (p - 1); }
    }
  }
}
vector<pii> factorize(int x) { // via spf
  vector<pii> f;
  while (x > 1) { int p = spf[x], c = 0; while (x % p == 0) x /= p, c++; f.pb({p, c}); }
  return f;
}
ll phi1(ll n) { // single phi, O(sqrt n)
  ll r = n;
  for (ll p = 2; p * p <= n; p++) if (n % p == 0) { while (n % p == 0) n /= p; r -= r / p; }
  if (n > 1) r -= r / n;
  return r;
}
