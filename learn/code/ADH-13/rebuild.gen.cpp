#include <bits/stdc++.h>
#include "treegen.hpp"
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 14);
    const int n = 1 + rng() % (rng() % 5 == 0 ? 100 : 10);
    printf("%d\n", n);
    for (auto [a, b] : randomTree(n, 3, rng)) printf("%d %d\n", a, b);
}
