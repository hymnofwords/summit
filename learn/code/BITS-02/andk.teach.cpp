// Biggest AND of k numbers, teaching version.
// Input: n and k, then n integers a_i (0 <= a_i < 2^60). Choose exactly k of the numbers. Output: the largest possible bitwise AND of the chosen numbers.
#include <iostream>
#include <vector>

// [region solve]
typedef long long ll;

// Build the answer from the highest bit down. "answer" holds the bits we have already decided to keep.
// To test bit b: could k numbers all contain answer | (1 << b)? A number contains a mask when (number & mask) == mask.
// A higher bit is worth more than every lower bit together, so if the test passes we keep the bit for good.
ll biggestAnd(const std::vector<ll>& a, int k) {
    ll answer = 0;
    for (int b = 59; b >= 0; --b) {
        ll candidate = answer | (1LL << b);
        int count = 0;
        for (ll x : a) count += (x & candidate) == candidate;
        if (count >= k) answer = candidate;
    }
    return answer;
}
// [endregion]

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<ll> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << biggestAnd(a, k) << "\n";
}
