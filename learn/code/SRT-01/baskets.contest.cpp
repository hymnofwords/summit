#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long L, H; scanf("%d %lld %lld", &n, &L, &H);
    vector<long long> g[3];
    for (int i = 0; i < n; ++i) {
        long long x; scanf("%lld", &x);
        g[x < L ? 0 : x <= H ? 1 : 2].push_back(x);
    }
    printf("%d %d %d\n", (int)g[0].size(), (int)g[1].size(), (int)g[2].size());
    bool first = true;
    for (auto& v : g) for (long long x : v) { printf(first ? "%lld" : " %lld", x); first = false; }
    printf("\n");
}
