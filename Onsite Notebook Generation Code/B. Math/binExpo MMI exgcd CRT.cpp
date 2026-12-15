ll pw(ll a, ll b, ll m = MOD) { // a^b mod m
  ll r = 1; a %= m; if (a < 0) a += m;
  for (; b; b >>= 1, a = a * a % m) if (b & 1) r = r * a % m;
  return r;
}
ll exgcd(ll a, ll b, ll &x, ll &y) { // ax + by = gcd(a, b)
  if (!b) { x = 1; y = 0; return a; }
  ll g = exgcd(b, a % b, y, x); y -= a / b * x; return g;
}
// MMI = pw(a, M - 2, M);
ll MMI(ll a, ll m) {// inverse of a mod m (any m), -1 if none
  ll x, y; ll g = exgcd(((a % m) + m) % m, m, x, y);
  return g != 1 ? -1 : (x % m + m) % m;
}
// CRT: x = a1 (mod m1), x = a2 (mod m2), moduli need not be coprime.
// returns {x mod lcm, lcm} or {-1,-1}
pair<ll,ll> crt(ll a1, ll m1, ll a2, ll m2) {
  ll x, y, g = exgcd(m1, m2, x, y);
  if ((a2 - a1) % g) return {-1, -1};
  ll m = m2 / g, k = ((a2 - a1) / g % m + m) % m;
  x = (x % m + m) % m; k = (__int128)k * x % m;
  ll l = m1 / g * m2;
  ll r = ((a1 + (__int128)m1 * k) % l + l) % l;
  return {r, l};
}
