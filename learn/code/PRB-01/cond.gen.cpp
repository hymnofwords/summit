#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % 6;
    printf("%d %d\n", n, (int)(rng() % (6 * n + 3)));
}
