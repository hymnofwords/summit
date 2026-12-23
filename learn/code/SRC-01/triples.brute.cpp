#include <bits/stdc++.h>
using namespace std;
// Looks at every ordered choice of three different positions and divides by 6.
int main() {
    int n;
    long long t;
    cin >> n >> t;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long ordered = 0;
    for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) for (int k = 0; k < n; ++k)
        if (i != j && j != k && i != k && a[i] + a[j] + a[k] == t) ++ordered;
    cout << ordered / 6 << "\n";
}
