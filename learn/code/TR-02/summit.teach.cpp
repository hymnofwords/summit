// Peaks, teaching version: count towns whose value beats every town below them. Uses an explicit stack with a pointer per town.
// Input: n, then n values, then n - 1 lines a b. The root is town 1.
// Output: the number of towns whose value is strictly larger than the value of every other town in their subtree.
#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
int countPeaks(int n, const vector<int>& value, const vector<vector<int>>& g) {
    vector<int> parent(n + 1, 0), next(n + 1, 0);           // next[v] = how many neighbours of v we have already looked at
    vector<int> highest(n + 1, INT_MIN);                    // highest[v] = largest value among the towns below v
    vector<int> stack = {1};
    int peaks = 0;
    while (!stack.empty()) {
        int v = stack.back();
        if (next[v] < (int)g[v].size()) {
            int c = g[v][next[v]++];
            if (c != parent[v]) parent[c] = v, stack.push_back(c);      // go down: the call that recursion would make
        } else {                                            // all neighbours done: the moment recursion would return
            stack.pop_back();
            if (value[v] > highest[v]) ++peaks;
            int p = parent[v];
            if (p) highest[p] = max(highest[p], max(highest[v], value[v]));
        }
    }
    return peaks;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<int> value(n + 1);
    for (int v = 1; v <= n; ++v) cin >> value[v];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cout << countPeaks(n, value, g) << "\n";
}
