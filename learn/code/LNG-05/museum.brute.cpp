// LNG-05.05 Check: adds the first i changes again for every i.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    vector<long long> v(n);
    for (auto& x : v) cin >> x;
    long long best = 0, all = 0;
    for (int i = 1; i <= n; i++) { long long s = accumulate(v.begin(), v.begin() + i, 0LL); best = max(best, s); if (i == n) all = s; }
    cout << all << " " << best << "\n";
}
