#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<int> col(n + 1, 0);
    while (q--) {
        int l, r, c;
        scanf("%d %d %d", &l, &r, &c);
        for (int x = l; x <= r; ++x) col[x] = c;
    }
    for (int x = 1; x <= n; ++x) printf("%d%c", col[x], x < n ? ' ' : '\n');
}
