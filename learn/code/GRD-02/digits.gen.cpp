#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 3331 + 5);
    int n = 1 + rng() % 12, mode = rng() % 3, k = rng() % n;
    int alpha = mode == 0 ? 2 : mode == 1 ? 4 : 10;
    string s;
    for (int i = 0; i < n; ++i) s += char('0' + rng() % alpha);
    printf("%s %d\n", s.c_str(), k);
}
