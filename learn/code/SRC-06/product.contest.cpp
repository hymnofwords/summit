// Small products, contest version: a reusable "count good windows" template.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Counts the segments that are good, for a property that stays true when elements are removed from either end.
//   add(r)   puts a[r] into the window state
//   drop(l)  takes a[l] out of the window state
//   bad()    true when the current window is not good
template <class Add, class Drop, class Bad>
ll countGoodWindows(int n, Add add, Drop drop, Bad bad) {
    ll count = 0;
    int l = 0;
    for (int r = 0; r < n; ++r) {
        add(r);
        while (l <= r && bad()) drop(l++);
        count += r - l + 1;                      // good segments ending at r: start at l .. r
    }
    return count;
}
// [endregion]

int main() {
    int n; ll K;
    cin >> n >> K;
    vector<ll> a(n);
    for (auto& v : a) cin >> v;
    ll prod = 1;
    cout << countGoodWindows(n,
        [&](int r) { prod *= a[r]; },
        [&](int l) { prod /= a[l]; },
        [&] { return prod >= K; }) << "\n";
}
