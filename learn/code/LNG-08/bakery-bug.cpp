// LNG-08.03 Story bug: forgets max(0LL, ...) so surplus subtracts from the bill!
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int n;
    cin >> n;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long have, need, price;
        cin >> have >> need >> price;
        total += (need - have) * price;    // negative when have > need!
    }
    cout << total << "\n";
    // [endregion]
}
