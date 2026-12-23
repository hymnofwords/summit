// LNG-04.03 Example 2 with the compiler's own overflow test.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region afford]
    int t;
    cin >> t;
    while (t--) {
        long long n, p, k, cost;
        cin >> n >> p >> k;
        bool tooLarge = __builtin_mul_overflow(n, p, &cost);
        cout << (!tooLarge && cost <= k ? "YES" : "NO") << "\n";
    }
    // [endregion]
}
