// Product modulo a big number, teaching version: double and add.
// Input: q, then q lines "a b m" (0 <= a, b <= 10^18, 1 <= m <= 10^18). Output per query: a * b mod m.
#include <iostream>

// [region solve]
typedef unsigned long long ull;

// x + y mod m for x, y < m, without ever forming x + y when it could pass 2^64: compare with the room left.
ull addMod(ull x, ull y, ull m) {
    return x >= m - y ? x - (m - y) : x + y;
}

// Russian-peasant multiplication: read b in binary from the lowest bit. If the bit is set, add the current
// multiple of a; then double a (mod m). About 60 steps, and nothing is ever larger than m.
ull mulMod(ull a, ull b, ull m) {
    a %= m;
    ull result = 0;
    while (b > 0) {
        if (b & 1) result = addMod(result, a, m);
        a = addMod(a, a, m);
        b >>= 1;
    }
    return result;
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    while (q--) {
        ull a, b, m;
        std::cin >> a >> b >> m;
        std::cout << mulMod(a, b, m) << "\n";
    }
}
