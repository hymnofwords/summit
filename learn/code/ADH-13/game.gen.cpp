#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 8);
    const int n = 1 + rng() % 5, top = rng() % 4 == 0 ? 1000 : 6;
    printf("%d %u\n", n, unsigned(rng() % 100000));
    for (int i = 0; i < n; ++i) printf("%d ", int(rng() % (top + 1)));
    puts("");
}
