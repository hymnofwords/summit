#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long low, high;
    cin >> n >> low >> high;
    vector<pair<int, long long>> keyed(n);
    int count[3] = {0, 0, 0};
    for (auto& p : keyed) {
        cin >> p.second;
        p.first = p.second < low ? 0 : (p.second <= high ? 1 : 2);
        ++count[p.first];
    }
    stable_sort(keyed.begin(), keyed.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    cout << count[0] << ' ' << count[1] << ' ' << count[2] << "\n";
    for (int i = 0; i < n; ++i) cout << keyed[i].second << (i + 1 < n ? ' ' : '\n');
}
