#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 37);
    int n = 1 + rng() % 9;
    printf("%d %d\n", n, (int)(rng() % 4));
    for (int i = 0; i < n; ++i) {
        int s = (int)(rng() % 20);
        printf("%d %d %d\n", s, s + 1 + (int)(rng() % 6), 1 + (int)(rng() % 15));
    }
}
