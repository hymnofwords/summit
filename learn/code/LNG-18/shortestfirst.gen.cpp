#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8191 + 17);
    int n = 1 + rng() % 10, span = 1 + rng() % 20, maxd = 1 + rng() % 6;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d %d\n", (int)(rng() % span), 1 + (int)(rng() % maxd));
}
