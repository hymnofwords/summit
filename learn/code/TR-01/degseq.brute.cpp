#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; scanf("%d", &n);
    vector<long long> d(n);
    for (auto& x : d) scanf("%lld", &x);
    if (n == 1) { if (d[0] == 0) puts("YES 0"); else puts("NO"); return 0; }
    // every labelled tree on n nodes corresponds to exactly one Pruefer sequence of length n - 2; node i has degree 1 + (times i appears)
    vector<int> seq(n - 2, 1);
    while (true) {
        vector<long long> deg(n, 1);
        for (int x : seq) ++deg[x - 1];
        if (deg == d) { int l = 0; for (auto x : deg) l += x == 1; printf("YES %d\n", l); return 0; }
        int i = n - 3;
        while (i >= 0 && seq[i] == n) seq[i--] = 1;
        if (i < 0) break;
        ++seq[i];
    }
    puts("NO");
}
