#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000151 + 32);
    int n = 1 + rng() % 9, m = rng() % 10, planted = rng() % 2;
    vector<int> hidden(n + 1);
    for (int v = 1; v <= n; ++v) hidden[v] = rng() % 2;
    printf("%d %d\n", n, m);
    for (int i = 0; i < m; ++i) {
        int a = 1 + (int)(rng() % n), b = 1 + (int)(rng() % n);
        int s = planted ? (hidden[a] ^ hidden[b]) : (int)(rng() % 2);
        if (planted && rng() % 12 == 0) s ^= 1;
        printf("%d %d %d\n", a, b, s);
    }
}
