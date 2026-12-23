#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<array<long long, 3>> e(m);
    for (auto& r : e) scanf("%lld %lld %lld", &r[0], &r[1], &r[2]);
    long long best = -1;
    for (auto& cand : e) {
        long long x = cand[2];
        vector<int> seen(n + 1, 0);
        vector<int> st = {1};
        seen[1] = 1;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (auto& r : e) {
                if (r[2] < x) continue;
                int to = r[0] == v ? (int)r[1] : r[1] == v ? (int)r[0] : 0;
                if (to && !seen[to]) seen[to] = 1, st.push_back(to);
            }
        }
        if (seen[n]) best = max(best, x);
    }
    printf("%lld\n", best);
}
