#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> lab(n + 1);
    iota(lab.begin(), lab.end(), 0);
    int ans = 0;
    for (int i = 1; i <= m; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (lab[a] == lab[b]) { if (!ans) ans = i; continue; }
        int from = lab[b], to = lab[a];
        for (int x = 1; x <= n; ++x) if (lab[x] == from) lab[x] = to;
    }
    printf("%d\n", ans);
}
