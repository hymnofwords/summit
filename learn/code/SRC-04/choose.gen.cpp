#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2749 + 3);
    int n = 1 + rng() % 12, k = 1 + rng() % n, m = 1 + rng() % 9;
    printf("%d %d %d\n", n, k, m);
}
