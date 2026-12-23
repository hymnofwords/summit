// LNG-02.05 Example problem E1 "Blinking lights": light A blinks every a seconds, light B every b seconds.
// How many of the moments 1..n see both blink together? t test cases, 1 <= t <= 10^4, 1 <= a, b, n <= 10^18.
#include <bits/stdc++.h>
using namespace std;

// [region snippet]
// lcmCapped(a, b, cap): the least common multiple of a and b if it is at most cap, otherwise cap + 1.
// Needs: 1 <= a, b and 1 <= cap <= 9 * 10^18 (so that cap + 1 fits in long long).
// Time: O(log min(a, b)). Tested: LNG-02 suite "lights" (1,000 random tests + edge cases).
long long lcmCapped(long long a, long long b, long long cap) {
    long long step = a / gcd(a, b);   // lcm(a, b) = step * b
    if (step > cap / b) return cap + 1;
    return step * b;
}
// [endregion]

// [region solve]
void solve() {
    long long a, b, n;
    cin >> a >> b >> n;
    long long both = lcmCapped(a, b, n);   // n + 1 when they never meet by time n
    cout << n / both << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
}
// [endregion]
