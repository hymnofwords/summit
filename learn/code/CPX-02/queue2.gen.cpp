#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int q = 1 + rng() % 40;
    printf("%d\n", q);
    for (int i = 0; i < q; ++i) { if (rng() % 2) printf("1 %d\n", (int)(rng() % 100)); else printf("2\n"); }
}
