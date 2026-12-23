#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000053 + 108);
    int n = 1 + rng() % 40;
    printf("%d %d\n", n, 1 + (int)(rng() % (n + 1)));
}
