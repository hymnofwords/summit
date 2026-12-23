// Lockers, teaching version.
// Input: Q, then Q numbers n (1 <= n <= 10^18). There are n closed lockers; student s (s = 1..n) toggles every s-th locker.
// Output per n: how many lockers are open at the end.
#include <iostream>

// [region solve]
// Locker k is toggled once for every divisor of k, so it ends open exactly when k has an odd number of divisors.
// Divisors pair up as d and k / d, so the count is odd only when some d pairs with itself: k is a perfect square.
// The open lockers are 1, 4, 9, ..., so their number is the integer square root of n.
long long integerSqrt(long long n) {
    long long r = 0, lo = 0, hi = 1000000001LL;            // sqrt(10^18) = 10^9
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (mid * mid <= n) { r = mid; lo = mid + 1; }     // mid * mid <= 10^18 + ... stays inside long long
        else hi = mid - 1;
    }
    return r;
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    while (q--) {
        long long n;
        std::cin >> n;
        std::cout << integerSqrt(n) << "\n";
    }
}
