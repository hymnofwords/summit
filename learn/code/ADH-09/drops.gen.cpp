#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 11);
    int n = 1 + rng() % (rng() % 4 == 0 ? 3000 : 60), k = 1 + rng() % 6;
    printf("%d %d %d\n", n, k, 1 + (int)(rng() % (n + 1)));
}
