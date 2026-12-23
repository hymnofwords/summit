// LNG-03.03 Example 1: for each wallet, the final balance and the lowest balance on the way.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region wallet]
    int t;
    cin >> t;                            // how many test cases follow
    for (int tc = 1; tc <= t; tc++) {    // tc = 1, 2, ..., t
        int n;
        cin >> n;                        // how many changes in this test case
        long long balance = 0;           // both start fresh in every round
        long long lowest = 0;
        for (int i = 0; i < n; i++) {    // read exactly n changes
            long long change;
            cin >> change;
            balance += change;
            if (balance < lowest) lowest = balance;
        }
        cout << balance << " " << lowest << "\n";
    }
    // [endregion]
}
