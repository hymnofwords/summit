// LNG-08.01 Example 1 (brute): checks all ordered pairs and skips i == j explicitly.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    vector<int> t(n);
    for (int i = 0; i < n; i++) cin >> t[i];
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            best = min(best, abs(t[i] - t[j]));
        }
    }
    cout << best << "\n";
}
