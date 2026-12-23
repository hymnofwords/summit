#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    int best = INT_MAX;
    for (int s = 0; s < (1 << n); ++s) {
        int d = 0;
        for (int i = 0; i < n; ++i) d += (s >> i & 1) ? a[i] : -a[i];
        best = min(best, abs(d));
    }
    cout << best << "\n";
}
