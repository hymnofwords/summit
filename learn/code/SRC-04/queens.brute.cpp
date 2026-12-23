#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<string> b(n);
    char buf[64];
    for (auto& r : b) { scanf("%s", buf); r = buf; }
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    long long count = 0;
    do {
        bool ok = true;
        for (int y = 0; y < n && ok; ++y) {
            for (int x = 0; x < n; ++x) if (b[y][x] == 'Q' && p[y] != x) ok = false;
            for (int j = y + 1; j < n && ok; ++j) if (abs(p[y] - p[j]) == j - y) ok = false;
        }
        count += ok;
    } while (next_permutation(p.begin(), p.end()));
    printf("%lld\n", count);
}
