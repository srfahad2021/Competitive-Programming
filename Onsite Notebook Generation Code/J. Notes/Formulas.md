# Formulas & theorems

## Counting
- C(n,k)=C(n,n-k); C(n,k)+C(n,k+1)=C(n+1,k+1); k*C(n,k)=n*C(n-1,k-1)
- Hockey stick: sum_{i=0..k} C(n+i,i) = C(n+k+1,k)  | Vandermonde: sum_i C(m,i)C(n,k-i)=C(m+n,k)
- sum_{k} C(n,k)=2^n; even-index sum = odd-index sum = 2^(n-1); sum k*C(n,k)=n*2^(n-1)
- sum_{k<=n/2} C(n-k,k) = Fib(n+1)
- Stars & bars: x1+..+xr=n, xi>=0: C(n+r-1,r-1); xi>=1: C(n-1,r-1); xi>=b: C(n-r*b+r-1,r-1)
- Catalan C_n = C(2n,n)/(n+1) = C(2n,n)-C(2n,n+1); C_n = (4n-2)/(n+1) * C_{n-1}
  1,1,2,5,14,42,132,429,1430,4862,16796 | Dyck paths, balanced parens, binary trees (n nodes), triangulations of (n+2)-gon
- Ballot: A gets a votes, B gets b<a votes, A strictly ahead always: (a-b)/(a+b) * C(a+b,a)
  paths from (0,0) to (n,m) not crossing below diagonal (n>=m): C(n+m,m)-C(n+m,m-1)   (reflection principle)
- Derangements D_n=(n-1)(D_{n-1}+D_{n-2}): 1,0,1,2,9,44,265,1854,14833 | Bell: 1,1,2,5,15,52,203,877,4140,21147
- Surjections n->k: sum_i (-1)^i C(k,i)(k-i)^n = k! S2(n,k)
- Burnside: #orbits = (1/|G|) sum_g fix(g). Necklaces (rotations): (1/n) sum_{d|n} phi(d) k^(n/d)
- Inclusion-exclusion: |union| = sum over nonempty S of (-1)^(|S|+1) |intersection of S|
- Multinomial n!/(k1!..km!) | Cayley: n^(n-2) labeled trees; forests with given roots; K_{a,b}: a^(b-1) b^(a-1)
- Prufer: sequence of n-2 labels <-> labeled tree; vertex v appears deg(v)-1 times
- Matrix-tree: #spanning trees = det(Laplacian minus one row/col)

## Sums
- sum i = n(n+1)/2 | sum i^2 = n(n+1)(2n+1)/6 | sum i^3 = (n(n+1)/2)^2
- geometric: sum_{i=0..n} r^i = (r^(n+1)-1)/(r-1)
- Fibonacci: F(m+n)=F(m)F(n+1)+F(m-1)F(n); gcd(F_m,F_n)=F_gcd(m,n); Cassini F(n-1)F(n+1)-F(n)^2=(-1)^n

## Number theory
- d(n)=prod(a_i+1); sigma(n)=prod (p^(a+1)-1)/(p-1); phi(n)=n prod(1-1/p)
- sum_{d|n} phi(d)=n; sum_{d|n} mu(d)=[n==1]; Mobius inversion: g(n)=sum_{d|n}f(d) <=> f(n)=sum_{d|n}mu(n/d)g(d)
- #coprime pairs (i,j<=n): sum_d mu(d) floor(n/d)^2 | sum_{i,j<=n} gcd(i,j)=sum_d phi(d) floor(n/d)^2
- sum_{i=1..n} gcd(i,n)=sum_{d|n} d*phi(n/d)
- gcd(a,b)*lcm(a,b)=ab; gcd(a+mb,b)=gcd(a,b); gcd(a,lcm(b,c))=lcm(gcd(a,b),gcd(a,c))
- gcd(A_l..A_r)=gcd(A_l, A_{l+1}-A_l, ..., A_r-A_{r-1})
- Fermat a^(p-1)=1; inverse a^(p-2); Wilson (p-1)! = -1 mod p
- Euler: a^b = a^(b mod phi(m) + phi(m)) mod m when b >= log2(m)
- Chicken McNugget (coprime a,b): largest non-representable = ab-a-b
- Primitive root exists for 1,2,4,p^k,2p^k
- Max divisors: <=1e4:64 (7560) | 1e5:128 (83160) | 1e6:240 (720720) | 1e7:448 (8648640) | 1e8:768 (73513440)
  1e9:1344 (735134400) | 1e12:6720 (963761198400) | 1e15:26880 (866421317361600) | 1e18:103680 (897612484786617600)
- pi(x): 1e3:168 1e4:1229 1e5:9592 1e6:78498 1e7:664579 1e8:5761455 1e9:50847534 1e10:455052511 1e12:37607912018
- 13! > 2^31, 20! < 2^63 (2.4e18), 2^31=2147483648, 2^63~9.22e18, 2^61-1 prime

## Geometry
- Pick: A = I + B/2 - 1 | shoelace: 2A = sum cross(p_i,p_{i+1}) | Heron A=sqrt(s(s-a)(s-b)(s-c))
- circumradius R=abc/(4A), inradius r=A/s | Euler (planar, connected): V-E+F=2 (components c: V-E+F=1+c)
- polygon centroid: weighted by triangle areas | rotation by a: (x cos a - y sin a, x sin a + y cos a)

## Graph theory
- Hall: bipartite graph has matching saturating L iff |N(S)|>=|S| for all S subset of L
- Koenig: max matching = min vertex cover (bipartite); max independent set = V - max matching
- Dilworth: min chain cover of poset = max antichain; min path cover of DAG (vertex-disjoint) = n - max matching
- Euler path: undirected: 0 or 2 odd-degree vertices (connected edges); directed: out-in=1 start, in-out=1 end
- Tree: n-1 edges; to make a tree 2-edge-connected add ceil(leaves/2) edges
- Max flow = min cut; bipartite matching = flow; vertex capacities by splitting vertex
- Number of ways to orient/tournaments etc: Landau; Kirchhoff above

## Games
- Sprague-Grundy: g(state)=mex{g(next)}; sum of games = XOR of grundy values; XOR=0 => losing for mover
- Nim: XOR of piles. Misere nim: play as normal nim unless all piles are size 1 -> first player wins iff #piles is even
- Staircase nim (move coins down one or more steps toward ground): XOR of piles on ODD steps (steps numbered from ground=0)
- Subtraction games / Wythoff (golden ratio pairs) / Kayles: use grundy brute force + look for period

## Misc
- Josephus: J(n,k)=(J(n-1,k)+k) mod n, J(1)=0 (0-indexed); k=2: 2*(n-2^floor(log2 n))+1 (1-indexed)
- a+b=(a^b)+2(a&b); a+b=(a|b)+(a&b); a^b=(a|b)-(a&b); n mod 2^i = n&(2^i-1)
- xor 0..n: n%4==0:n, 1:1, 2:n+1, 3:0
- sum of XOR over all subsets = (OR of array) * 2^(n-1)  | sum of OR over subsets: per bit b with c_b = #elements having it: 2^b*(2^n - 2^(n-c_b))
- sum of AND over subsets: per bit b: 2^b*(2^c_b - 1) | #subarrays with xor 0: count equal prefix xors (include prefix 0)
- Max AND pair: greedy by bits from high (check count of numbers with (x&mask)==mask >=2)
- Max XOR subset: xor basis (01_Math/11) | min XOR pair: sort, adjacent
- Floyd cycle, Kadane, two pointers, prefix sums, difference arrays, sweep line, binary lifting
