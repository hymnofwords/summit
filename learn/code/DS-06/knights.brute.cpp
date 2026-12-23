#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 3>> s(m);
    for (auto& x : s) scanf("%d %d %d", &x[0], &x[1], &x[2]);
    long long cnt = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        for (auto& x : s) if ((((mask >> (x[0] - 1)) ^ (mask >> (x[1] - 1))) & 1) != x[2]) ok = false;
        cnt += ok;
    }
    printf("%lld\n", cnt % 998244353);
}
