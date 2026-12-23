#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1237 + 71);
    int mode = rng() % 3, n = 1 + rng() % (mode == 2 ? 4 : 6);
    int hi = mode == 0 ? 12 : mode == 1 ? 30 : 100;
    set<int> s = {1};
    while ((int)s.size() < n) s.insert(2 + (int)(rng() % (hi - 1)));
    printf("%d\n", (int)s.size());
    bool first = true;
    for (int x : s) { printf(first ? "%d" : " %d", x); first = false; }
    printf("\n");
}
