#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000047 + 204);
    int n = 1 + rng() % 8, m = rng() % 16, zeroPct = rng() % 3 == 0 ? 100 : rng() % 3 == 0 ? 0 : 50;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) printf("%d %d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n), (int)(rng() % 100) < zeroPct ? 0 : 1);
}
