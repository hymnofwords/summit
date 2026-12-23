// Graph facts, contest version: repeated pairs found by sorting packed keys instead of a map.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> degree(n + 1, 0);
    vector<ll> keys;                                  // a * (n + 1) + b for each pair with a < b
    int loops = 0;
    // [region snippet]
    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        if (u == v) { ++loops; degree[u] += 2; continue; }
        ++degree[u]; ++degree[v];
        keys.push_back((ll)min(u, v) * (n + 1) + max(u, v));
    }
    sort(keys.begin(), keys.end());
    int extra = (int)keys.size() - (int)(unique(keys.begin(), keys.end()) - keys.begin());   // listed minus distinct
    // [endregion]
    int maxDegree = 0, isolated = 0;
    for (int v = 1; v <= n; ++v) { maxDegree = max(maxDegree, degree[v]); isolated += degree[v] == 0; }
    printf("%d %d %d %d\n", loops, extra, maxDegree, isolated);
}
