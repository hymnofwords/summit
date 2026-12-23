#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// maximum matching in a bipartite graph; by Konig it equals the minimum vertex cover
int maxMatching(int left, int right, const vector<vector<int>>& g) {
    vector<int> owner(right, -1);
    vector<char> seen;
    function<bool(int)> tryMatch = [&](int v) {
        for (int to : g[v]) {
            if (seen[to]) continue;
            seen[to] = 1;
            if (owner[to] < 0 || tryMatch(owner[to])) {
                owner[to] = v;
                return true;
            }
        }
        return false;
    };
    int size = 0;
    for (int v = 0; v < left; ++v) {
        seen.assign(right, 0);
        size += tryMatch(v);
    }
    return size;
}
// [endregion]
int main() {
    int left, right, m;
    cin >> left >> right >> m;
    vector<vector<int>> g(left);
    while (m--) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
    }
    int size = maxMatching(left, right, g);
    cout << size << " " << left + right - size << "\n";
}
