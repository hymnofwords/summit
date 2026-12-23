#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = rng() % 9, len = rng() % (2 * n + 2);
    string s;
    for (int i = 0; i < len; ++i) s += rng() % 5 < 3 ? '(' : ')';
    if (s.empty()) s = "-";
    printf("%d %s\n", n, s.c_str());
}
