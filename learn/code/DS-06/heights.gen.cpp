#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 21);
    int n = 1 + rng() % 6, q = 1 + rng() % 10;
    bool big = rng() % 4 == 0;
    printf("%d %d\n", n, q);
    for (int i = 0; i < q; ++i) {
        int a = 1 + rng() % n, b = 1 + rng() % n;
        if (rng() % 2) printf("1 %d %d %lld\n", a, b, big ? 1000000000 - (long long)(rng() % 3) * 1000000000 : (long long)(rng() % 7) - 3);
        else printf("2 %d %d\n", a, b);
    }
}
