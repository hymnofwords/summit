// River crossing, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, p;
    scanf("%d %d", &n, &p);
    vector<pair<int, int>> bad(p);
    for (auto& x : bad) scanf("%d %d", &x.first, &x.second);
    // [region snippet]
    int goal = (1 << (n + 1)) - 1, F = 1 << n;
    auto safe = [&](int s) {
        int farmer = s >> n & 1;
        for (auto [a, b] : bad)
            if ((s >> (a - 1) & 1) == (s >> (b - 1) & 1) && (s >> (a - 1) & 1) != farmer) return false;
        return true;
    };
    vector<int> dist(1 << (n + 1), -1), q = {0};
    dist[0] = 0;
    for (size_t head = 0; head < q.size(); ++head) {
        int s = q[head], farmer = s >> n & 1;
        for (int i = -1; i < n; ++i) {                            // i = -1: the farmer crosses alone
            if (i >= 0 && (s >> i & 1) != farmer) continue;
            int t = s ^ F ^ (i >= 0 ? 1 << i : 0);
            if (dist[t] < 0 && safe(t)) dist[t] = dist[s] + 1, q.push_back(t);
        }
    }
    // [endregion]
    printf("%d\n", dist[goal]);
}
