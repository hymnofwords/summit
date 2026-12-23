#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 32452843 + 13);
    int n = 1 + rng() % 8, top = 3 + rng() % 25;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        int s = rng() % top, len = rng() % 5;
        if (rng() % 4 == 0) len = 0;
        printf("%d %d\n", s, min(s + len, 38));
    }
}
