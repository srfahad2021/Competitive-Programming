# usage: ./stress.sh   (needs code.cpp, gen.cpp (reads seed argv[1]), brute.cpp)
set -e
g++ -std=c++17 -O2 -DLOCAL code.cpp -o code
g++ -std=c++17 -O2 gen.cpp -o gen
g++ -std=c++17 -O2 brute.cpp -o brute
for ((i = 1; ; ++i)); do
  ./gen $i > in
  ./code < in > out1
  ./brute < in > out2
  diff -Z out1 out2 > /dev/null || { echo "DIFF on test $i"; break; }
  echo "ok $i"
done
cat in
