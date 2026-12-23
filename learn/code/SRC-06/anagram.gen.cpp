#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1913 + 5);
    int mode = rng() % 3;
    int alpha = mode == 0 ? 2 : mode == 1 ? 3 : 26;
    int n = 1 + rng() % 20, m = 1 + rng() % 5;
    string t, p;
    for (int i = 0; i < n; ++i) t += (char)('a' + rng() % alpha);
    for (int i = 0; i < m; ++i) p += (char)('a' + rng() % alpha);
    if (rng() % 2 && n >= m) { p = t.substr(rng() % (n - m + 1), m); shuffle(p.begin(), p.end(), rng); }   // often a real match
    printf("%s\n%s\n", t.c_str(), p.c_str());
}
