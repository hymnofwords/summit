#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 11);
    int n = 1 + rng() % 9;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) printf("%d %d\n", (int)(rng() % 11), (int)(rng() % 24));
}
