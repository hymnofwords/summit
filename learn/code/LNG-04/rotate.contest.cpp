// LNG-04.01 Example 1 with two swaps.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region rotate]
    long long a, b, c;
    cin >> a >> b >> c;
    swap(a, b);             // b a c
    swap(b, c);             // b c a
    cout << a << " " << b << " " << c << "\n";
    // [endregion]
}
