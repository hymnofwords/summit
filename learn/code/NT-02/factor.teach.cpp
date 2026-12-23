// Factorising many numbers with a smallest-prime-factor table, teaching version.
// Input: Q, then Q numbers x (2 <= x <= 10^7). Output: one line per x with its prime factorisation as "p e p e ...",
// primes in increasing order.
#include <iostream>
#include <utility>
#include <vector>

// [region solve]
// spf[x] = the smallest prime that divides x. A prime is its own smallest prime factor.
std::vector<int> buildSpf(int n) {
    std::vector<int> spf(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        if (spf[i] != 0) continue;                      // i has a smaller prime factor already
        spf[i] = i;
        for (long long m = (long long)i * i; m <= n; m += i)
            if (spf[m] == 0) spf[m] = i;                // the first prime to reach m is its smallest one
    }
    return spf;
}

// Peel off the smallest prime factor again and again: at most log2(x) steps.
std::vector<std::pair<int, int>> factorise(int x, const std::vector<int>& spf) {
    std::vector<std::pair<int, int>> result;
    while (x > 1) {
        int p = spf[x], e = 0;
        while (x % p == 0) { x /= p; ++e; }
        result.push_back({p, e});
    }
    return result;
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    std::vector<int> xs(q);
    int top = 2;
    for (int& x : xs) { std::cin >> x; top = std::max(top, x); }
    std::vector<int> spf = buildSpf(top);
    for (int x : xs) {
        bool first = true;
        for (auto [p, e] : factorise(x, spf)) {
            std::cout << (first ? "" : " ") << p << " " << e;
            first = false;
        }
        std::cout << "\n";
    }
}
