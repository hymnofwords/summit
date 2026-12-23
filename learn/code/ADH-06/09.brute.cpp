// Try every doubled axis in a wide range and test it point by point.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    for (int s = -100; s <= 100; ++s) {
        bool all = true;
        for (auto [x, y] : p) {
            bool found = false;
            for (auto [u, v] : p) found |= u + x == s && v == y;
            all &= found;
        }
        if (all) { cout << "YES " << s << '\n'; return 0; }
    }
    cout << "NO\n";
}
