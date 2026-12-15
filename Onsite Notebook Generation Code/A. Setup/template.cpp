#pragma GCC optimize("O3,unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt") // only if judge CPU supports it
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull; typedef long double ld;
typedef pair<int,int> pii; typedef pair<ll,ll> pll; typedef vector<int> vi;
#define all(x) (x).begin(),(x).end()
#define sz(x) ((int)(x).size())
#define pb push_back
#define ff first
#define ss second
const ll INF = LLONG_MAX / 4;
const int MOD = 998244353;// or 1e9+7
const ld PI = acosl(-1);
mt19937_64 rng(chrono::steady_clock::now() .time_since_epoch().count());
ll pw(ll a, ll b, ll m = MOD) {// a^b mod m
  ll r = 1; a %= m; if (a < 0) a += m;
  for (; b; b >>= 1, a = a * a % m) if (b & 1) r = r * a % m;
  return r;
}
// ---- debug: compile with -DLOCAL, dbg(x, v, p) prints to cerr ----
#ifdef LOCAL
template<class T> void _pr(const T&);
template<class A,class B> void _pr(const pair<A,B>&);
template<class T> void _pr(const vector<T>&);
template<class T> void _pr(const T&x) { cerr << x; }
template<class A,class B> void _pr(const pair<A,B>&p) { cerr<<'('; _pr(p.first); cerr<<','; _pr(p.second); cerr<<')'; }
template<class T> void _pr(const vector<T>&v) { cerr<<'{'; for (auto x : v) { _pr(x); cerr<<' '; } cerr<<'}'; }
void _p() { cerr << endl; }
template<class H,class... T> void _p(const H&h, const T&...t) { cerr<<' '; _pr(h); _p(t...); }
#define dbg(...) (cerr<<"["<<#__VA_ARGS__<<"]:", _p(__VA_ARGS__))
#else
#define dbg(...)
#endif
//==== end header ====
void solve() {
}
int main() {
  ios::sync_with_stdio(0); cin.tie(0);
  int T = 1; // cin >> T;
  while (T--) solve();
}
