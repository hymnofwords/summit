// LNG-04.04 Example 2: the average temperature, rounded down, also below zero.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region frost]
    long long n, sum = 0;
    cin >> n;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        sum += x;
    }
    long long average = sum / n;
    if (sum % n < 0) average--;      // the cut went up, towards 0
    cout << average << "\n";
    // [endregion]
}
