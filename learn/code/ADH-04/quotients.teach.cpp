// Distinct quotients, teaching version.
// Input: n. Count the different values of floor(n / k) for k = 1, 2, ..., n.
#include <cmath>
#include <iostream>
using namespace std;
// [region solve]
long long distinctQuotients(long long n) {
    long long s = (long long)sqrtl((long double)n);
    while (s * s > n) --s;                                   // repair rounding in the square root
    while ((s + 1) * (s + 1) <= n) ++s;
    // For k up to s the quotients n / k are all different (they are at least s). For k above s the quotient is below
    // n / s, and every value from 1 up to n / (s + 1) occurs. Counting both groups gives 2s, except that the two groups
    // share one value when n < s * (s + 1).
    return n >= s * (s + 1) ? 2 * s : 2 * s - 1;
}
// [endregion]

int main() {
    long long n;
    cin >> n;
    cout << distinctQuotients(n) << "\n";
}
