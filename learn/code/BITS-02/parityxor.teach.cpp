// Odd xor pairs, teaching version.
// Input: n, then n integers a_i (0 <= a_i <= 10^18). Output: the number of pairs i < j for which a_i xor a_j has an odd number of one bits.
#include <iostream>

// [region solve]
typedef long long ll;

// Parity of the number of ones: 1 if odd, 0 if even.
int parity(ll x) { return __builtin_parityll(x); }

// popcount(a ^ b) is odd exactly when parity(a) != parity(b): xor adds the bit counts and removes twice the shared ones,
// and removing an even number does not change parity. So split the numbers into odd-parity and even-parity ones.
ll oddXorPairs(ll evens, ll odds) { return evens * odds; }
// [endregion]

int main() {
    int n;
    std::cin >> n;
    ll evens = 0, odds = 0;
    for (int i = 0; i < n; ++i) {
        ll a;
        std::cin >> a;
        (parity(a) ? odds : evens)++;
    }
    std::cout << oddXorPairs(evens, odds) << "\n";
}
