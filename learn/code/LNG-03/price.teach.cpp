// LNG-03.07 Example 2: an amount in cents, printed as euros with exactly two decimals.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region price]
    long long cents;
    while (cin >> cents) {
        long long euros = cents / 100;   // whole euros
        long long rest = cents % 100;    // 0 to 99 cents left over
        cout << euros << "." << setw(2) << setfill('0') << rest << "\n";
    }
    // [endregion]
}
