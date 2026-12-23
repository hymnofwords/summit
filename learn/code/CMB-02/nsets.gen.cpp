#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int k = 1 + rng() % 8;
    printf("%d %d\n", (int)(rng() % 3000), k);
    for (int i = 0; i < k; ++i) printf("%d ", 1 + (int)(rng() % (rng() % 2 ? 12 : 100)));
    printf("\n");
}
