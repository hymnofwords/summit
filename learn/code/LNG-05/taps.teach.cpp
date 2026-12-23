// LNG-05.03 Example 1: two taps fill a bath together; whole minutes, rounded down.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region taps]
    long long a, b;
    cin >> a >> b;
    cout << a * b / (a + b) << "\n";
    // [endregion]
}
