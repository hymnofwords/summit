#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// split 1..n into as few groups as possible so that no group holds two numbers, one dividing the other
vector<vector<int>> antichains(int n) {
    vector<vector<int>> g;
    for (int low = 1; low <= n; low *= 2) {
        g.push_back({});
        for (int x = low; x < 2 * low && x <= n; ++x) g.back().push_back(x);   // same highest bit
    }
    return g;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    auto g = antichains(n);
    int total = 0;
    bool ok = true;
    for (auto& v : g) {
        total += v.size();
        for (int a : v)
            for (int b : v) ok &= a == b || b % a != 0;
    }
    cout << (ok && total == n ? (int)g.size() : -1) << "\n";
}
