#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 81);
    int m = 1 + rng() % 3, b = 1 + rng() % 5, t = 1 + rng() % 4;
    printf("%d %d\n", m, b);
    for (int i = 0; i < b; ++i) printf("%d %d %d\n", (int)(rng() % m), (int)(rng() % m), (int)(rng() % m));
    printf("%d\n", t);
    for (int i = 0; i < t; ++i) printf("%d %c\n", (int)(rng() % m), "ab"[rng() % 2]);
    int n = 1 + rng() % 8;
    string w;
    for (int i = 0; i < n; ++i) w += "ab"[rng() % 2];
    printf("%s\n", w.c_str());
}
