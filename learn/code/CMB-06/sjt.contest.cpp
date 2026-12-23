#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// every permutation of 1..n, each differing from the previous one by one swap of neighbours
vector<vector<int>> adjacentSwapOrder(int n) {
    vector<int> p(n), dir(n + 1, -1);                           // dir[v]: which way value v is moving
    iota(p.begin(), p.end(), 1);
    vector<vector<int>> out{p};
    while (true) {
        int mobile = 0, at = -1;
        for (int i = 0; i < n; ++i) {
            int j = i + dir[p[i]];
            if (j >= 0 && j < n && p[j] < p[i] && p[i] > mobile) mobile = p[i], at = i;
        }
        if (!mobile) return out;                                // nothing can move: finished
        swap(p[at], p[at + dir[mobile]]);
        for (int v = mobile + 1; v <= n; ++v) dir[v] = -dir[v]; // larger values turn around
        out.push_back(p);
    }
}
// [endregion]
int main() {
    int n;
    cin >> n;
    for (auto& p : adjacentSwapOrder(n)) {
        for (int x : p) cout << x << " ";
        cout << "\n";
    }
}
