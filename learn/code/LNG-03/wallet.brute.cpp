// Slow check: store everything, then add up every prefix from scratch.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    vector<vector<long long>> all(t);
    for (auto& v : all) { int n; cin >> n; v.resize(n); for (auto& x : v) cin >> x; }
    for (auto& v : all) {
        long long low = 0;
        for (size_t k = 0; k <= v.size(); k++) low = min(low, accumulate(v.begin(), v.begin() + long(k), 0LL));
        cout << accumulate(v.begin(), v.end(), 0LL) << " " << low << "\n";
    }
}
