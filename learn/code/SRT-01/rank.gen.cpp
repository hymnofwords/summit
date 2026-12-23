#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6101 + 11);
    int n = 1 + rng() % 12, top = 1 + rng() % 5;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d %d\n", (int)(rng() % top), (int)(1 + rng() % 90));
}
