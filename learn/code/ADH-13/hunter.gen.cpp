#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 9);
    const int n = 1 + rng() % (rng() % 5 == 0 ? 60 : 8);
    printf("%d %d\n", n, int(1 + rng() % n));
    for (int i = 0; i < 2 * n + 2; ++i) putchar(rng() % 2 ? 'L' : 'R');
    puts("");
}
