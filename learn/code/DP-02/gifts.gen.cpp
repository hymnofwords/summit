#include <bits/stdc++.h>
using namespace std;
// Random small instances: up to 10 gifts, capacity up to 20, up to 3 fragile gifts allowed.
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 31);
    int n = 1 + rng() % 10, C = rng() % 21, F = rng() % 4;
    printf("%d %d %d\n", n, C, F);
    for (int i = 0; i < n; ++i) printf("%d %d %d\n", 1 + (int)(rng() % 9), 1 + (int)(rng() % 20), (int)(rng() % 2));
}
