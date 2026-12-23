// LNG-08.01 Example 1 (contest): stop early if a gap of 0 is already found.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region closest]
    int n;
    cin >> n;
    vector<int> t(n);
    for (int i = 0; i < n; i++) cin >> t[i];
    int best = INT_MAX;
    for (int i = 0; i < n && best > 0; i++) {
        for (int j = i + 1; j < n; j++) {
            best = min(best, abs(t[i] - t[j]));
            if (best == 0) break;      // cannot beat 0: leave inner loop
        }
    }
    cout << best << "\n";
    // [endregion]
}
