// Exact covers, contest version: always cover the lowest uncovered column. Each cover is still counted once.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, m;
vector<int> byColumn[20];              // the sets that contain each column

// [region snippet]
ll cover(int covered) {
    if (covered == (1 << n) - 1) return 1;
    int c = countr_zero((unsigned)~covered);            // lowest uncovered column
    ll total = 0;
    for (int s : byColumn[c]) if (!(s & covered)) total += cover(covered | s);
    return total;
}
// [endregion]

int main() {
    scanf("%d %d", &n, &m);
    for (int i = 0; i < m; ++i) {
        int c, s = 0;
        scanf("%d", &c);
        while (c--) { int x; scanf("%d", &x); s |= 1 << (x - 1); }
        for (int j = 0; j < n; ++j) if (s >> j & 1) byColumn[j].push_back(s);
    }
    printf("%lld\n", cover(0));
}
