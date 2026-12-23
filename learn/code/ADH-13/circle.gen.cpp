#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 7);
    const int n = 1 + rng() % 7, spread = rng() % 2 ? 500 : 5;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d %d\n", int(rng() % (2 * spread + 1)) - spread, int(rng() % (2 * spread + 1)) - spread);
}
