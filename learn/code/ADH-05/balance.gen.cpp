#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000043 + 105);
    int mode = rng() % 3;
    int n = mode == 0 ? 1 + rng() % 30 : mode == 1 ? 1 + rng() % 200 : (int)(rng() % 2 ? 27 : 81) + (int)(rng() % 3) - 1;
    printf("%d %d\n", n, 1 + (int)(rng() % n));
}
