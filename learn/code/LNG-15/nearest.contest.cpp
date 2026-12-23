#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, t, x;
    cin >> n >> t;
    vector<pair<long long, int>> v;
    for (int i = 0; i < n; ++i) { cin >> x; v.push_back({abs(x - t), i}); }
    sort(v.begin(), v.end());
    for (auto [d, i] : v) cout << i << " ";
    cout << "\n";
}
