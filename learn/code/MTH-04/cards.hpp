#pragma once
#include <algorithm>
#include <vector>

struct Card {
    long long a, b;  // turns a score x into a*x + b, with a >= 1 and b >= 1
};
// [region order]
// f before g gives g(f(x)); g before f gives f(g(x)). x cancels when the two are compared.
inline bool earlier(const Card& f, const Card& g) { return f.b * (g.a - 1) > g.b * (f.a - 1); }

// Largest final score from start x, modulo 1e9+7, using every card once.
inline long long best_score(long long x, std::vector<Card> cards) {
    const long long mod = 1'000'000'007;
    std::sort(cards.begin(), cards.end(), earlier);
    x %= mod;
    for (const Card& c : cards) x = (c.a % mod * x + c.b) % mod;
    return x;
}
// [endregion]
