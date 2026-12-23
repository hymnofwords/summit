#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2713 + 41);
    int mode = rng() % 3, n = 1 + rng() % 16;
    int pOne = mode == 0 ? 20 : mode == 1 ? 50 : 80;
    int k = rng() % (mode == 0 ? 6 : 4);
    string s;
    for (int i = 0; i < n; ++i) s += (int)(rng() % 100) < pOne ? '1' : '0';
    printf("%d %d\n%s\n", n, k, s.c_str());
}
