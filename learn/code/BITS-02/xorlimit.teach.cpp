// Best xor under a limit, teaching version.
// Input: q, then q lines "a L" (0 <= a, L <= 10^18). Output per query: the largest value of (x xor a) over all integers 0 <= x <= L.
#include <iostream>

// [region solve]
typedef long long ll;

// Decide the bits of x from the highest to the lowest. While x still equals the prefix of L ("tight"), a bit of x may be 1 only if L has a 1 there.
// Once x has a 0 where L has a 1, x is below L for good ("free") and every later bit can be chosen to make x xor a as big as possible.
ll bestXor(ll a, ll L) {
    ll x = 0;
    bool tight = true;
    for (int b = 60; b >= 0; --b) {
        bool want = !((a >> b) & 1);                     // x xor a has a 1 here exactly when x's bit differs from a's bit
        bool limit = (L >> b) & 1;
        if (tight) {
            if (limit) {
                if (want) x |= 1LL << b;                 // take the 1: still equal to L's prefix
                else tight = false;                      // put 0 under L's 1: x is below L from now on
            }                                            // limit == 0: x must have 0 here, nothing to do
        } else if (want) {
            x |= 1LL << b;
        }
    }
    return x ^ a;
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    while (q--) {
        ll a, L;
        std::cin >> a >> L;
        std::cout << bestXor(a, L) << "\n";
    }
}
