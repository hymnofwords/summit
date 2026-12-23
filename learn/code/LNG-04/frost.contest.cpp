// LNG-04.04 Example 2: bring the rest into 0 to n-1 first, then the division is exact.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region frost]
    long long n, x, sum = 0;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> x, sum += x;
    long long rest = (sum % n + n) % n;
    cout << (sum - rest) / n << "\n";
    // [endregion]
}
