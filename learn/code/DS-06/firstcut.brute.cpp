#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<int, 2>> e(m);
    for (auto& r : e) scanf("%d %d", &r[0], &r[1]);
    vector<int> ord(m);
    for (int& p : ord) scanf("%d", &p);
    auto joined = [&](int k) {                              // are 1 and n joined once p[1..k] are closed?
        vector<bool> closed(m, false);
        for (int i = 0; i < k; ++i) closed[ord[i] - 1] = true;
        vector<int> seen(n + 1, 0), st = {1};
        seen[1] = 1;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (int i = 0; i < m; ++i) {
                if (closed[i]) continue;
                int to = e[i][0] == v ? e[i][1] : e[i][1] == v ? e[i][0] : 0;
                if (to && !seen[to]) seen[to] = 1, st.push_back(to);
            }
        }
        return seen[n] == 1;
    };
    if (!joined(0)) { puts("0"); return 0; }
    for (int k = 1; k <= m; ++k) if (!joined(k)) { printf("%d\n", k); return 0; }
}
