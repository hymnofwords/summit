// LNG-08.01 Example 2 (contest): visit each unordered pair once and check both directions.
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
        for (int j = i + 1; j < n; j++) {
            if (r1[i] > r1[j] && r2[i] > r2[j]) count++;
            else if (r1[j] > r1[i] && r2[j] > r2[i]) count++;
        }
    }
    cout << count << "\n";
    // [endregion]
}
