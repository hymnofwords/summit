#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<array<int, 2>> ops;                              // every U not yet undone, in order
    while (q--) {
        char op[4];
        scanf("%s", op);
        if (op[0] == 'U') {
            int a, b;
            scanf("%d %d", &a, &b);
            ops.push_back({a, b});
        } else if (op[0] == 'Z') {
            if (!ops.empty()) ops.pop_back();
        } else {
            int a, b;
            scanf("%d %d", &a, &b);
            vector<int> lab(n + 1);
            iota(lab.begin(), lab.end(), 0);
            for (auto& o : ops) {
                int from = lab[o[1]], to = lab[o[0]];
                for (int x = 1; x <= n; ++x) if (lab[x] == from) lab[x] = to;
            }
            puts(lab[a] == lab[b] ? "YES" : "NO");
        }
    }
}
