// LNG-03.03 Wrong on purpose: stops reading a test case as soon as the balance is below zero.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region skip]
    int t;
    cin >> t;
    for (int tc = 1; tc <= t; tc++) {
        int n;
        cin >> n;
        int balance = 0;
        bool overdrawn = false;
        for (int i = 0; i < n; i++) {
            int change;
            cin >> change;
            balance += change;
            if (balance < 0) { overdrawn = true; break; }   // leaves the rest of the line unread
        }
        cout << "case " << tc << ": n = " << n << ", overdrawn: " << (overdrawn ? "yes" : "no") << "\n";
    }
    // [endregion]
}
