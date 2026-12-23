// Input: n. Output: S(n) = gcd(1,n) + gcd(2,n) + ... + gcd(n,n), then the number of ordered pairs (a, b) with lcm(a, b) = n.
#include <iostream>
using namespace std;
// [region solve]
// Both functions are multiplicative: handle one prime power p^k at a time and multiply.
pair<long long, long long> gcdSumAndPairs(long long n) {
    long long sum = 1, pairs = 1;
    for (long long p = 2; p <= n; ++p) {
        if (p * p > n) p = n;                 // what is left is a prime
        if (n % p != 0) continue;
        long long pk = 1;
        int k = 0;
        while (n % p == 0) { n /= p; pk *= p; ++k; }
        sum *= (long long)(k + 1) * pk - (long long)k * (pk / p);   // value of S at p^k
        pairs *= 2 * k + 1;                                          // exponent pairs with max = k
    }
    return {sum, pairs};
}
// [endregion]
int main() {
    long long n;
    cin >> n;
    auto [s, c] = gcdSumAndPairs(n);
    cout << s << ' ' << c << "\n";
}
