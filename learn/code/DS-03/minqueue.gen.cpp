#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6007 + 11);
    int q = 1 + rng() % 25;
    long long top = (rng() % 4 == 0) ? 1000000000LL : 1 + rng() % 6;
    printf("%d\n", q);
    for (int i = 0; i < q; ++i) {
        int c = rng() % 10;
        if (c < 4) printf("1 %lld\n", 1 + (long long)(rng() % top));
        else if (c < 6) puts("2");
        else puts("3");
    }
}
