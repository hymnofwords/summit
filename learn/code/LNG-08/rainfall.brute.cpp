// LNG-08.05 Example 1 (brute): loops over every [l, r] pair and checks r - l + 1 == k.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k; cin >> n >> k;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    long long best = LLONG_MIN; int bl = 0, br = 0;
    for (int l = 0; l < n; l++) {
        for (int r = l; r < n; r++) {
            if (r - l + 1 != k) continue;
            long long s = 0;
            for (int i = l; i <= r; i++) s += a[i];
            if (s > best) { best = s; bl = l; br = r; }
        }
    }
    cout << best << " " << (bl + 1) << " " << (br + 1) << "\n";
}
