// Polynomial value modulo M, teaching version.
// Input: M, n and q, then n coefficients c_0..c_{n-1} (|c_i| <= 10^18), then q numbers x (|x| <= 10^18). 1 <= M <= 10^9.
// Output per query: (c_0 + c_1 x + ... + c_{n-1} x^{n-1}) mod M, as a number in 0..M-1.
#include <iostream>
#include <vector>

// [region solve]
// Put any integer into 0..M-1, negative ones included.
long long residue(long long v, long long M) {
    return (v % M + M) % M;
}

// Horner's rule: ((c_{n-1} x + c_{n-2}) x + ...) x + c_0. Every step multiplies two residues below M
// (so the product is below 10^18) and adds a third, then reduces at once.
long long evaluate(const std::vector<long long>& c, long long x, long long M) {
    long long xr = residue(x, M), value = 0;
    for (int i = (int)c.size() - 1; i >= 0; --i)
        value = (value * xr + residue(c[i], M)) % M;
    return value;
}
// [endregion]

int main() {
    long long M;
    int n, q;
    std::cin >> M >> n >> q;
    std::vector<long long> c(n);
    for (auto& v : c) std::cin >> v;
    while (q--) {
        long long x;
        std::cin >> x;
        std::cout << evaluate(c, x, M) << "\n";
    }
}
