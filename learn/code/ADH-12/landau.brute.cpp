#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> w(n);
    for (int& x : w) cin >> x;
    vector<pair<int, int>> games;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) games.push_back({i, j});
    bool found = false;
    for (int mask = 0; mask < (1 << games.size()) && !found; ++mask) {
        vector<int> got(n, 0);
        for (size_t g = 0; g < games.size(); ++g) ++got[(mask >> g & 1) ? games[g].first : games[g].second];
        found = got == w;
    }
    cout << (found ? "YES" : "NO") << "\n";
}
