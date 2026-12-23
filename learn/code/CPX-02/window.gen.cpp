#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % 30;
    printf("%d %d\n", n, (int)(rng() % 60));
    for (int i = 0; i < n; ++i) printf("%d ", (int)(rng() % 15));
    printf("\n");
}
