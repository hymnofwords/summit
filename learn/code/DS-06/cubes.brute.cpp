#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<vector<int>> st(n + 1);                          // stacks listed bottom to top
    vector<int> where(n + 1);
    for (int i = 1; i <= n; ++i) st[i] = {i}, where[i] = i;
    while (q--) {
        char op[4];
        int x, y;
        scanf("%s %d", op, &x);
        if (op[0] == 'M') {
            scanf("%d", &y);
            int a = where[x], b = where[y];
            if (a == b) continue;
            for (int c : st[a]) st[b].push_back(c), where[c] = b;
            st[a].clear();
        } else {
            int cnt = 0;
            for (int c : st[where[x]]) { if (c == x) break; ++cnt; }
            printf("%d\n", cnt);
        }
    }
}
