// Shortest enough stretch, contest version: the right pointer moves in an inner loop (the textbook shape).
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n; ll S;
    cin >> n >> S;
    vector<ll> a(n);
    for (auto& v : a) cin >> v;
    // [region snippet]
    int best = n + 1, r = 0;                     // the segment is a[l .. r-1]
    ll sum = 0;
    for (int l = 0; l < n; ++l) {
        while (r < n && sum < S) sum += a[r++];  // extend to the right until it is enough
        if (sum < S) break;                      // even the whole rest is not enough: no later l can work
        best = min(best, r - l);
        sum -= a[l];                             // move the left end on
    }
    cout << (best == n + 1 ? -1 : best) << "\n";
    // [endregion]
}
