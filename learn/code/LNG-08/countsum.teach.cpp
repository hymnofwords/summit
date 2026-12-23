// LNG-08.02 Example 2 (teaching): count distinct pairs (i < j) with a[i] + a[j] == target.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region countsum]
    int n;
    long long target;
    cin >> n >> target;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    long long ways = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i] + a[j] == target) {
                ways++;
            }
        }
    }
    cout << ways << "\n";
    // [endregion]
}
