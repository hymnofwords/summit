#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 31);
    int L = 2 + rng() % 40;
    int k = 1 + rng() % min(7, L - 1);
    set<int> s;
    while ((int)s.size() < k) s.insert(1 + rng() % (L - 1));
    printf("%d %d\n", L, k);
    int i = 0;
    for (int x : s) printf("%d%c", x, ++i < k ? ' ' : '\n');
}
