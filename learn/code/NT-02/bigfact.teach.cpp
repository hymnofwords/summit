// Factorising big numbers with a list of small primes, teaching version.
// Input: Q, then Q numbers x (2 <= x <= 10^12). Output per x: its largest prime factor and its number of distinct prime factors.
#include <iostream>
#include <vector>

// [region solve]
// Primes up to the square root of the biggest number are enough: whatever is left after dividing is a single prime.
std::vector<int> smallPrimes(int limit) {
    std::vector<char> isPrime(limit + 1, 1);
    std::vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (!isPrime[i]) continue;
        primes.push_back(i);
        for (long long m = (long long)i * i; m <= limit; m += i) isPrime[m] = 0;
    }
    return primes;
}

// Returns {largest prime factor, number of distinct prime factors}.
std::pair<long long, int> inspect(long long x, const std::vector<int>& primes) {
    long long largest = 1;
    int distinct = 0;
    for (int p : primes) {
        if ((long long)p * p > x) break;                // no prime up to sqrt(x) divides what is left
        if (x % p == 0) {
            largest = p;
            ++distinct;
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) { largest = x; ++distinct; }             // the rest is one prime
    return {largest, distinct};
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    std::vector<long long> xs(q);
    long long top = 2;
    for (auto& x : xs) { std::cin >> x; top = std::max(top, x); }
    int limit = 1;
    while ((long long)(limit + 1) * (limit + 1) <= top) ++limit;
    std::vector<int> primes = smallPrimes(limit);
    for (long long x : xs) {
        auto [largest, distinct] = inspect(x, primes);
        std::cout << largest << " " << distinct << "\n";
    }
}
