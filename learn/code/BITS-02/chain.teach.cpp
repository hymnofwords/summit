// Fenwick hops, teaching version.
// Input: q, then q lines "i n" (1 <= i <= n <= 10^18). Start at i and repeat i += (lowest set bit of i) while i <= n.
// Output per query: how many positions were visited (the start included) and the last one.
#include <iostream>

// [region solve]
typedef long long ll;

// The lowest set bit of x as a number: in two's complement -x flips every bit above the lowest 1, so x & -x keeps only that bit.
ll lowBit(ll x) { return x & -x; }

// Each hop adds the lowest bit. That carries it upwards: the lowest 1 and the run of 1s above it turn into
// zeros and the next 0 becomes 1. The position gets a larger lowest bit every time, so the chain is short.
void hops(ll i, ll n, ll& count, ll& last) {
    count = 0;
    last = i;
    while (i <= n) {
        ++count;
        last = i;
        i += lowBit(i);
    }
}
// [endregion]

int main() {
    int q;
    std::cin >> q;
    while (q--) {
        ll i, n, count = 0, last = 0;
        std::cin >> i >> n;
        hops(i, n, count, last);
        std::cout << count << " " << last << "\n";
    }
}
