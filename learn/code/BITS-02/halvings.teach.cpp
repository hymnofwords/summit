// Halving game, teaching version.
// Input: n, then n integers a_i (1 <= a_i <= 10^18). A move halves one even number. Output: the total number of moves that can be made
// before every number is odd, and the largest power of two that divides any of the numbers.
#include <iostream>

// [region solve]
typedef long long ll;

// How many times can x be halved? That is the number of zeros at the end of its binary form.
int halvings(ll x) { return __builtin_ctzll(x); }

// The biggest power of two dividing x is its lowest set bit.
ll biggestPowerOfTwo(ll x) { return x & -x; }
// [endregion]

int main() {
    int n;
    std::cin >> n;
    ll total = 0, best = 1;
    for (int i = 0; i < n; ++i) {
        ll a;
        std::cin >> a;
        total += halvings(a);
        if (biggestPowerOfTwo(a) > best) best = biggestPowerOfTwo(a);
    }
    std::cout << total << " " << best << "\n";
}
