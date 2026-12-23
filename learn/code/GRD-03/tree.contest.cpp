#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// largest matching in a tree: from the leaves up, match a vertex with its parent whenever both are free
int treeMatching(const vector<int>& parent) {          // parent[v] < v for every v > 0
    int n = parent.size(), count = 0;
    vector<char> used(n, 0);
    for (int v = n - 1; v > 0; --v)
        if (!used[v] && !used[parent[v]]) used[v] = used[parent[v]] = 1, ++count;
    return count;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> parent(n, -1);
    for (int v = 1; v < n; ++v) cin >> parent[v];
    cout << treeMatching(parent) << "\n";
}
