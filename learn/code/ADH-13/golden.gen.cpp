#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 6);
    const int n = 1 + rng() % (rng() % 5 == 0 ? 50 : 6), spread = rng() % 2 ? 1000000 : 20;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d %d\n", int(rng() % (spread + 1)), int(1 + rng() % 9));
}
