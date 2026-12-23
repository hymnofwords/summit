#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; long long S;
    cin >> n >> S;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    // [region snippet]
    int best = 0;
    for (int l = 0, r = 0; r < n; ++r) {
        S -= a[r];
        while (S < 0) S += a[l++];
        best = max(best, r - l + 1);
    }
    // [endregion]
    cout << best << "\n";
}
