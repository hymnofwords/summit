// Last coat of paint, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<array<int, 3>> a(q);
    for (auto& t : a) scanf("%d %d %d", &t[0], &t[1], &t[2]);
    // [region snippet]
    vector<int> nxt(n + 2), col(n + 1, 0);
    iota(nxt.begin(), nxt.end(), 0);
    function<int(int)> find = [&](int x) { return nxt[x] == x ? x : nxt[x] = find(nxt[x]); };
    for (int i = q - 1; i >= 0; --i)
        for (int x = find(a[i][0]); x <= a[i][1]; x = find(x)) col[x] = a[i][2], nxt[x] = x + 1;
    // [endregion]
    for (int x = 1; x <= n; ++x) printf("%d%c", col[x], x < n ? ' ' : '\n');
}
