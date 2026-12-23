// LNG-08.03 Example 1 (contest): same logic with explicit if-guard before subtracting.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bakery]
    int n;
    cin >> n;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long have, need, price;
        cin >> have >> need >> price;
        if (need > have) total += (need - have) * price;
    }
    cout << total << "\n";
    // [endregion]
}
