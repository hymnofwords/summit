// LNG-08.01 Example 2 (brute): checks every (i, j) with an explicit strict both-round test.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    vector<int> r1(n), r2(n);
    for (int i = 0; i < n; i++) cin >> r1[i] >> r2[i];
    int ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            ans += (i != j && r1[i] > r1[j] && r2[i] > r2[j]);
    cout << ans << "\n";
}
