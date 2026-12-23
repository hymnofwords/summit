// LNG-08.01 Example 1 (teaching): closest pair of bus arrival minutes (unordered distinct pairs).
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region closest]
    int n;
    cin >> n;                          // n >= 2 arrival times
    vector<int> t(n);                  // a fixed-size list holding t[0]..t[n-1]
    for (int i = 0; i < n; i++) {
        cin >> t[i];
    }
    int best = INT_MAX;                // largest possible int to start
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {   // start after i: never same, never twice
            int gap = abs(t[i] - t[j]);
            if (gap < best) {
                best = gap;
            }
        }
    }
    cout << best << "\n";
    // [endregion]
}
