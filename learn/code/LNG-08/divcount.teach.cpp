// LNG-08.02 Example 1 (teaching): count pairs (i, j) with 1 <= i, j <= n and i * j <= n using early break.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region divcount]
    int n;
    cin >> n;
    long long pairs = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (1LL * i * j > n) break;    // larger j will only be bigger
            pairs++;
        }
    }
    cout << pairs << "\n";
    // [endregion]
}
