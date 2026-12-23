#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = rng() % 13, b = 1 + rng() % 100;
    printf("%d %d %d %d\n", n, (int)(rng() % (n + 2)), (int)(rng() % (b + 1)), b);
}
