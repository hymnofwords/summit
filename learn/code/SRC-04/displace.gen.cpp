#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3301 + 29);
    int n = 1 + rng() % 8;
    int M = rng() % (n * n / 2 + 4);
    printf("%d %d\n", n, M);
}
