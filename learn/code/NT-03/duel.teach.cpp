// The duel, teaching version.
// Input: q, then q lines "a1 b1 a2 b2" (1 <= a1 <= b1 <= 100, 1 <= a2 <= b2 <= 100). Player A hits with probability a1/b1, player B
// with a2/b2. They shoot in turns, A first, until somebody hits. Output per query: the probability that A wins, as a fraction
// reduced modulo 1000000007 (that is, numerator times the inverse of the denominator).
#include <iostream>

// [region solve]
// Mint keeps one number reduced modulo MOD and does the reduction inside every operator.
struct Mint {
    static constexpr long long MOD = 1'000'000'007;
    long long v = 0;
    Mint(long long x = 0) : v(((x % MOD) + MOD) % MOD) {}
    Mint operator+(Mint o) const { return Mint(v + o.v); }
    Mint operator-(Mint o) const { return Mint(v - o.v); }
    Mint operator*(Mint o) const { return Mint(v * o.v); }
    Mint power(long long e) const {
        Mint result(1), base = *this;
        for (; e > 0; e >>= 1, base = base * base)
            if (e & 1) result = result * base;
        return result;
    }
    Mint inverse() const { return power(MOD - 2); }
    Mint operator/(Mint o) const { return *this * o.inverse(); }
};

// A wins on shot 1, 3, 5, ... Let p = P(A hits), q = P(B hits). P(A wins) = p + (1-p)(1-q) p + ((1-p)(1-q))^2 p + ...
// = p / (1 - (1-p)(1-q)). Everything is a Mint, so the fractions are handled by "/".
Mint probabilityAWins(int a1, int b1, int a2, int b2) {
    Mint p = Mint(a1) / Mint(b1), q = Mint(a2) / Mint(b2);
    Mint bothMiss = (Mint(1) - p) * (Mint(1) - q);
    return p / (Mint(1) - bothMiss);
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    while (q--) {
        int a1, b1, a2, b2;
        std::cin >> a1 >> b1 >> a2 >> b2;
        std::cout << probabilityAWins(a1, b1, a2, b2).v << "\n";
    }
}
