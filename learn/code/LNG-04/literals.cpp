// LNG-04.02: how a number is written in code, and how many bytes it gets.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region literals]
    cout << sizeof(2147483647) << " " << sizeof(2147483648) << " " << sizeof(5) << " " << sizeof(5LL) << "\n";
    cout << 1'000'000 << " " << 0b1011 << " " << 0x1F << " " << 017 << "\n";
    cout << 1e9 << " " << (long long)1e18 << " " << 1'000'000'000'000'000'000 << "\n";
    cout << INT_MAX << " " << LLONG_MAX << "\n";
    // [endregion]
}
