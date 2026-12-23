// Prime counting by queries, teaching version.
// Input: Q, then Q lines "l r". Output: for each line, how many primes p have l <= p <= r.
#include <iostream>
#include <vector>

// [region solve]
// sieve[x] is 1 while x may still be prime; crossing out starts at p*p because smaller multiples have a smaller factor.
std::vector<int> primesUpTo(int n) {
    std::vector<char> sieve(n + 1, 1);
    sieve[0] = 0;
    if (n >= 1) sieve[1] = 0;
    for (long long p = 2; p * p <= n; ++p)
        if (sieve[p])
            for (long long m = p * p; m <= n; m += p) sieve[m] = 0;
    std::vector<int> countUpTo(n + 1, 0);              // countUpTo[x] = number of primes <= x
    for (int x = 1; x <= n; ++x) countUpTo[x] = countUpTo[x - 1] + sieve[x];
    return countUpTo;
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    std::vector<std::pair<int, int>> asks(q);
    int top = 1;
    for (auto& [l, r] : asks) { std::cin >> l >> r; top = std::max(top, r); }
    std::vector<int> countUpTo = primesUpTo(top);
    for (auto [l, r] : asks) std::cout << countUpTo[r] - countUpTo[l - 1] << "\n";
}
