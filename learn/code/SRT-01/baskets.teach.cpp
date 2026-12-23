#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long low, high;
    cin >> n >> low >> high;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    // Two stable partitions give three groups in input order: below low, then the rest; then split the rest.
    auto rest = stable_partition(a.begin(), a.end(), [&](long long x) { return x < low; });
    auto above = stable_partition(rest, a.end(), [&](long long x) { return x <= high; });
    cout << (rest - a.begin()) << ' ' << (above - rest) << ' ' << (a.end() - above) << "\n";
    for (int i = 0; i < n; ++i) cout << a[i] << (i + 1 < n ? ' ' : '\n');
}
