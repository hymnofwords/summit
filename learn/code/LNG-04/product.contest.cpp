// LNG-04.07 Example 1, short version: two halves of 18 digits.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region product]
    long long a, b;
    cin >> a >> b;
    const long long HALF = 1'000'000'000'000'000'000;
    __int128 p = (__int128)a * b;
    if (p < 0) { cout << '-'; p = -p; }
    long long high = p / HALF, low = p % HALF;
    if (high) cout << high << setw(18) << setfill('0') << low << "\n";
    else cout << low << "\n";
    // [endregion]
}
