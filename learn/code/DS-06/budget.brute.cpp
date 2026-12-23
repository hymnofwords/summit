#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    long long B;
    scanf("%d %d %lld", &n, &m, &B);
    vector<long long> c(n + 1, 0);
    for (int i = 1; i <= n; ++i) scanf("%lld", &c[i]);
    vector<int> lab(n + 1);
    iota(lab.begin(), lab.end(), 0);
    int ans = 0;
    for (int i = 1; i <= m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        int from = lab[b], to = lab[a];
        for (int x = 1; x <= n; ++x) if (lab[x] == from) lab[x] = to;
        map<int, long long> s;
        for (int x = 1; x <= n; ++x) s[lab[x]] += c[x];
        for (auto& [k, v] : s) if (v > B && !ans) ans = i;
    }
    printf("%d\n", ans);
}
