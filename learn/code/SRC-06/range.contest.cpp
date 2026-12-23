// Calm stretch, contest version: a multiset holds the window.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    int n; ll D;
    cin >> n >> D;
    vector<ll> a(n);
    for (auto& v : a) cin >> v;
    // [region snippet]
    multiset<ll> window;                         // begin() is the minimum, rbegin() the maximum: O(log n) each
    int best = 0, l = 0;
    for (int r = 0; r < n; ++r) {
        window.insert(a[r]);
        while (*window.rbegin() - *window.begin() > D) window.erase(window.find(a[l++]));
        best = max(best, r - l + 1);
    }
    cout << best << "\n";
    // [endregion]
}
