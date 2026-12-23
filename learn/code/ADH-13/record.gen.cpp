#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 4);
    const int n = 1 + rng() % (rng() % 5 == 0 ? 300 : 8);
    const int limit = rng() % 3 == 0 ? 1000000000 : 1 + rng() % 9;
    printf("%d %d\n", n, limit);
    for (int i = 0; i < n; ++i) printf("%d ", int(rng() % (limit + 1LL)));
    puts("");
}
