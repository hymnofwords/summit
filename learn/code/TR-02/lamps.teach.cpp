// Lamps, teaching version: the fewest lamps so that every town has a lamp or a neighbour with a lamp.
// Input: n, then n - 1 lines a b.
// Output: the fewest lamps.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
const long long INF = 1000000000;

// For every town v, the fewest lamps inside its subtree in three situations:
//   lit[v]    = v has a lamp
//   below[v]  = v has no lamp, but a child has one (so v is lit from below)
//   hungry[v] = v has no lamp and no child has one (so its parent must have a lamp)
// In every situation all towns of the subtree other than v itself must already be lit.
int fewestLamps(int n, const vector<vector<int>>& g) {
    vector<int> parent(n + 1, 0), order = {1};
    for (size_t i = 0; i < order.size(); ++i)
        for (int v : g[order[i]])
            if (v != parent[order[i]]) parent[v] = order[i], order.push_back(v);
    vector<long long> lit(n + 1), below(n + 1), hungry(n + 1);
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        long long sumLit = 1, sumHungry = 0, sumCheap = 0, extra = INF;
        bool hasChild = false;
        for (int c : g[v]) {
            if (c == parent[v]) continue;
            hasChild = true;
            sumLit += min({lit[c], below[c], hungry[c]});   // v has a lamp: any child situation is fine
            sumHungry += below[c];                          // no lamp at v: every child must light itself
            long long cheap = min(lit[c], below[c]);        // no lamp at v: a child cannot be hungry
            sumCheap += cheap;
            extra = min(extra, lit[c] - cheap);             // price of forcing this child to hold a lamp
        }
        lit[v] = min(sumLit, INF);
        hungry[v] = min(sumHungry, INF);                    // 0 for a leaf: nothing below needs help
        below[v] = hasChild ? min(sumCheap + extra, INF) : INF;
    }
    return (int)min(lit[1], below[1]);
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cout << fewestLamps(n, g) << "\n";
}
