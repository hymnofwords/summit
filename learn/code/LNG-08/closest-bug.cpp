// LNG-08.01 Story bug: inner loop starts at j = 0 without skipping i == j.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int n;
    cin >> n;
    vector<int> t(n);
    for (int i = 0; i < n; i++) cin >> t[i];
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {      // includes j == i!
            best = min(best, abs(t[i] - t[j]));
        }
    }
    cout << best << "\n";
    // [endregion]
}
