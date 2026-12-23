// Every flavour, contest version: count what is still missing instead of what is present.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, c;
    cin >> n >> c;
    vector<int> a(n);
    for (auto& v : a) cin >> v;
    // [region snippet]
    vector<int> need(c + 1, 1);                  // need[x] > 0 while flavour x is still missing from the window
    int missing = c, best = n + 1, l = 0;
    for (int r = 0; r < n; ++r) {
        if (--need[a[r]] == 0) --missing;        // the first copy of a flavour fills its need
        while (missing == 0) {
            best = min(best, r - l + 1);
            if (++need[a[l++]] == 1) ++missing;  // the last copy left: the flavour is missing again
        }
    }
    cout << (best == n + 1 ? -1 : best) << "\n";
    // [endregion]
}
