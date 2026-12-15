// gen.cpp skeleton: seed = argv[1]
#include <bits/stdc++.h>
using namespace std;
mt19937 rng;
int rnd(int l, int r) { return uniform_int_distribution<int>(l, r)(rng); }
int main(int argc, char** argv) {
  rng.seed(atoi(argv[1]));
  int n = rnd(1, 8);
  printf("%d\n", n);
  for (int i = 0; i < n; i++) printf("%d ", rnd(1, 10));
  puts("");
}
