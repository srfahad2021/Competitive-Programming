Editor : wrap on, autosave afterdelay, sticky scroll off
Stack  : ulimit -s unlimited   (or: ulimit -s 2000123 in ~/.bashrc)  -- needed for deep recursion
Compile: g++ -std=c++17 -O2 -Wall -Wextra -Wshadow -Wno-unused-result -fsanitize=address,undefined -DLOCAL a.cpp -o x
Fast   : g++ -std=c++17 -O2 -static a.cpp -o x
Run    : ./x < in.txt
Stress : chmod +x stress.sh && ./stress.sh
without freopen: g++ A.cpp -o a && ./a < in.txt > out.txt