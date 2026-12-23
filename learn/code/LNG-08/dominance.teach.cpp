// LNG-08.01 Example 2 (teaching): ordered pairs (i, j) where player i strictly beat j in both rounds.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region dom]
    int n;
    cin >> n;
    vector<int> r1(n), r2(n);
    for (int i = 0; i < n; i++) cin >> r1[i] >> r2[i];
    int count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) continue;          // never compare a player with themselves
            if (r1[i] > r1[j] && r2[i] > r2[j]) {
                count++;
            }
        }
    }
    cout << count << "\n";
    // [endregion]
}
