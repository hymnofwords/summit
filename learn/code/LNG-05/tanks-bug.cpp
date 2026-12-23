// LNG-05.08 Example 2, the second line already sees the new a.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region bug]
    long long a, b;
    int hours;
    cin >> a >> b >> hours;
    while (hours--) {
        a = a - a / 2 + b / 2;
        b = b - b / 2 + a / 2;
    }
    cout << a << " " << b << "\n";
    // [endregion]
}
