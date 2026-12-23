#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 11);
    int n = 1 + rng() % 7, k = 1 + rng() % 4, m = rng() % (n + 1);
    string p;
    for (int i = 0; i < m; ++i) p += (char)('a' + rng() % (k + (rng() % 8 == 0 ? 1 : 0)));
    if (rng() % 2) {                                         // often start from a valid prefix
        p.clear();
        for (int i = 0; i < m; ++i) {
            vector<char> ok;
            for (int c = 0; c < k; ++c) {
                char ch = 'a' + c;
                if ((i >= 1 && p[i - 1] == ch) || (i >= 2 && p[i - 2] == ch)) continue;
                ok.push_back(ch);
            }
            if (ok.empty()) { p += 'a'; continue; }
            p += ok[rng() % ok.size()];
        }
    }
    printf("%d %d\n%s\n", n, k, p.empty() ? "-" : p.c_str());
}
