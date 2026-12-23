#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m; scanf("%d %d", &n, &m);
    vector<pair<int, int>> e(m);
    for (auto& p : e) scanf("%d %d", &p.first, &p.second);
    long long cnt = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool good = true;
        for (auto [a, b] : e) if (((mask >> (a - 1)) & 1) == ((mask >> (b - 1)) & 1)) { good = false; break; }
        cnt += good;
    }
    printf("%lld\n", cnt % 998244353);
}
