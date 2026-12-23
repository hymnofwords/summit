// LNG-06.07 Example 2: the average of two numbers up to 9 * 10^18, rounded down, without a + b.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region average]
    long long a, b;
    cin >> a >> b;                     // 0 <= a, b <= 9000000000000000000
    long long avg = a / 2 + b / 2 + (a % 2 + b % 2) / 2;   // the halves, then the two leftovers
    cout << avg << "\n";
    // [endregion]
}
