#include <iostream>
#include <utility>
#include <vector>
using namespace std;

// [region solve]
using Edge = pair<int, int>;            // towns numbered from 0

// Builds a tree in which town i has exactly want[i] roads, if one exists.
bool build(const vector<int>& want, vector<Edge>& roads) {
    roads.clear();
    int n = static_cast<int>(want.size());
    if (n == 1) return want[0] == 0;
    long long total = 0;
    for (int d : want) {
        if (d < 1) return false;        // a town with no road is cut off
        total += d;
    }
    if (total != 2LL * (n - 1)) return false;   // a tree has n-1 roads, each with two ends
    vector<int> spine, leaves;
    for (int v = 0; v < n; ++v) (want[v] > 1 ? spine : leaves).push_back(v);
    if (spine.empty()) {                // the only case: two towns, one road
        roads.push_back({leaves[0], leaves[1]});
        return true;
    }
    int k = static_cast<int>(spine.size());
    for (int i = 0; i + 1 < k; ++i) roads.push_back({spine[i], spine[i + 1]});
    size_t next = 0;                    // next unused leaf
    for (int i = 0; i < k; ++i) {
        int used = (i > 0) + (i + 1 < k);           // spine roads already at spine[i]
        for (int need = want[spine[i]] - used; need > 0; --need)
            roads.push_back({spine[i], leaves[next++]});
    }
    return true;
}
// [endregion]

#ifndef NO_MAIN
// [region main]
int main() {
    int n;
    cin >> n;
    vector<int> want(n);
    for (int& d : want) cin >> d;
    vector<Edge> roads;
    if (!build(want, roads)) { cout << "NO\n"; return 0; }
    cout << "YES\n";
    for (auto [u, v] : roads) cout << u + 1 << ' ' << v + 1 << '\n';
}
// [endregion]
#endif
