// LNG-08.03 Example 1 (teaching): bakery ingredient bill with clamping at 0.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region bakery]
    int n;
    cin >> n;                          // number of ingredients
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long have, need, price;
        cin >> have >> need >> price;
        long long buy = max(0LL, need - have);   // surplus never creates a refund
        assert(buy >= 0);
        total += buy * price;
    }
    cout << total << "\n";
    // [endregion]
}
