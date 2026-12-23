#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<array<long long, 3>> facts;                      // accepted facts: height(b) - height(a) = d
    auto known = [&](int a, int b, long long& d) {         // walk through accepted facts from a, in both directions
        vector<long long> h(n + 1, 0);
        vector<int> seen(n + 1, 0), st = {a};
        seen[a] = 1;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (auto& f : facts) {
                if (f[0] == v && !seen[f[1]]) seen[f[1]] = 1, h[f[1]] = h[v] + f[2], st.push_back((int)f[1]);
                if (f[1] == v && !seen[f[0]]) seen[f[0]] = 1, h[f[0]] = h[v] - f[2], st.push_back((int)f[0]);
            }
        }
        if (!seen[b]) return false;
        d = h[b];
        return true;
    };
    while (q--) {
        int t, a, b;
        scanf("%d %d %d", &t, &a, &b);
        if (t == 1) {
            long long d, cur;
            scanf("%lld", &d);
            if (known(a, b, cur)) puts(cur == d ? "YES" : "NO");
            else facts.push_back({a, b, d}), puts("YES");
        } else {
            long long cur;
            if (known(a, b, cur)) printf("%lld\n", cur);
            else puts("?");
        }
    }
}
