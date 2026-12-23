#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 71);
    int n = 1 + rng() % 11, gap = rng() % 4;
    string s;
    for (int i = 0; i < n; ++i) s += "ACGU"[rng() % 4];
    printf("%d\n%s\n", gap, s.c_str());
}
