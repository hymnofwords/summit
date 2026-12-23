// LNG-04.07 Example 1: the exact product of two numbers up to 10^18.
#include <bits/stdc++.h>
using namespace std;

// [region print]
string toText(__int128 x) {
    if (x == 0) return "0";
    bool negative = x < 0;
    string s;
    while (x != 0) {
        int digit = x % 10;                 // from -9 to 9
        s += char('0' + abs(digit));
        x /= 10;
    }
    if (negative) s += '-';
    reverse(s.begin(), s.end());
    return s;
}
// [endregion]

int main() {
    // [region product]
    long long a, b;
    cin >> a >> b;
    cout << toText((__int128)a * b) << "\n";
    // [endregion]
}
