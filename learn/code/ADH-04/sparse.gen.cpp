#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000051 + 88);
    int n = 1 + rng() % 14;
    printf("%d %d\n", n, (int)(rng() % (n / 2 + 3)));
}
