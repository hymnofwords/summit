// Pairs whose product is a perfect square, teaching version.
// Input: n, then n numbers a_i (1 <= a_i <= 10^7). Output: the number of pairs i < j for which a_i * a_j is a perfect square.
#include <iostream>
#include <map>
#include <vector>

// [region solve]
// A product is a square exactly when every prime has an even exponent in it. Strip each number down to its square-free part
// (the primes with an odd exponent); two numbers pair up exactly when their square-free parts are equal.
int squareFreePart(int x, const std::vector<int>& spf) {
    int part = 1;
    while (x > 1) {
        int p = spf[x], e = 0;
        while (x % p == 0) { x /= p; ++e; }
        if (e % 2 == 1) part *= p;
    }
    return part;
}

long long squarePairs(const std::vector<int>& a, const std::vector<int>& spf) {
    std::map<int, long long> seen;                         // square-free part -> how many numbers have it
    long long pairs = 0;
    for (int x : a) {
        long long& c = seen[squareFreePart(x, spf)];
        pairs += c;                                        // pair with every earlier number of the same part
        ++c;
    }
    return pairs;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    int top = 2;
    for (int& x : a) { std::cin >> x; top = std::max(top, x); }
    std::vector<int> spf(top + 1, 0);
    for (int i = 2; i <= top; ++i)
        if (spf[i] == 0)
            for (int m = i; m <= top; m += i)
                if (spf[m] == 0) spf[m] = i;
    std::cout << squarePairs(a, spf) << "\n";
}
