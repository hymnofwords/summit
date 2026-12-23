#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 3);
    int n = 1 + rng() % 7, top = 1 + rng() % 6;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d %d\n", (int)(1 + rng() % top), (int)(1 + rng() % top));
}
