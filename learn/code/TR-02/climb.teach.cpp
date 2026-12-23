// Richest route down, teaching version: from the root, the largest total value along a route that may stop at any town.
// Input: n, then n values, then n - 1 lines a b. The root is town 1.
// Output: the largest total of the values on a route that starts at town 1 and goes down without turning back.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
// An explicit stack replaces the recursion, so a chain of 200000 towns cannot overflow the call stack.
long long richestRoute(int n, const vector<long long>& value, const vector<vector<int>>& g) {
    vector<long long> total(n + 1, 0);                      // total[v] = sum of values from the root down to v
    vector<int> parent(n + 1, 0), stack = {1};
    total[1] = value[1];
    long long best = total[1];
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        for (int v : g[u])
            if (v != parent[u]) {
                parent[v] = u;
                total[v] = total[u] + value[v];
                best = max(best, total[v]);
                stack.push_back(v);
            }
    }
    return best;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> value(n + 1);
    for (int v = 1; v <= n; ++v) cin >> value[v];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    cout << richestRoute(n, value, g) << "\n";
}
