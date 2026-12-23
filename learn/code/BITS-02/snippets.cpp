// Reusable pieces from the BITS-02 article, each checked with asserts. Prints "snippets ok".
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

// [region lowbit]
// The lowest set bit of x, as a number. -x flips every bit above the lowest 1 (and keeps that 1), so x & -x leaves only it.
ull lowBit(ull x) { return x & (0ULL - x); }
// Its index: the number of zeros below it.
int lowIndex(ull x) { return __builtin_ctzll(x); }          // x must not be 0
// [endregion]

// [region builtins]
// GCC builtins (the ll versions end in "ll"). All of them are undefined for 0 except popcount and parity.
int ones(ull x) { return __builtin_popcountll(x); }          // number of one bits
int parityOf(ull x) { return __builtin_parityll(x); }        // 1 if that number is odd
int zerosAtEnd(ull x) { return __builtin_ctzll(x); }         // trailing zeros, x != 0
int zerosAtStart(ull x) { return __builtin_clzll(x); }       // leading zeros of the 64-bit word, x != 0
int highIndex(ull x) { return 63 - __builtin_clzll(x); }     // index of the highest set bit, x != 0
// C++20 <bit> versions are safe for 0 and work on any unsigned width: std::popcount, std::countr_zero, std::countl_zero, std::bit_width.
// [endregion]

// [region remove-low]
// x & (x - 1) removes the lowest set bit: subtracting 1 turns the lowest 1 into 0 and the zeros below it into ones.
ull removeLow(ull x) { return x & (x - 1); }
// A power of two has exactly one bit: removing it leaves 0. (x must be positive.)
bool isPowerOfTwo(ll x) { return x > 0 && (x & (x - 1)) == 0; }
// Visit the set bits from the lowest, in popcount(x) steps.
template <class F> void forEachBit(ull x, F f) { while (x) { f(__builtin_ctzll(x)); x &= x - 1; } }
// [endregion]

// [region submasks]
// All subsets of an n-element set: the masks 0 .. 2^n - 1.
// All submasks of a mask, from the mask itself down to 0, each exactly once. The "- 1" borrows through the zeros below
// the lowest set bit; the "& mask" throws away the bits that are not allowed.
template <class F> void forEachSubmask(int mask, F f) {
    for (int sub = mask;; sub = (sub - 1) & mask) {
        f(sub);
        if (sub == 0) break;                                 // 0 is a submask too, and (0 - 1) & mask would be mask again
    }
}
// All masks with exactly k of the n bits set. Here 0 <= n <= 30 on a 32-bit int.
template <class F> void forEachSubsetOfSize(int n, int k, F f) {
    for (int mask = 0; mask < (1 << n); ++mask) if (__builtin_popcount(mask) == k) f(mask);
}
// [endregion]

// [region greedy-high]
// Build a maximum bit by bit from the highest bit down. "enough(candidate)" says whether the candidate pattern can still be reached.
// A higher bit outweighs all the lower bits together, so every accepted bit stays accepted.
template <class Enough> ull buildFromTop(int bits, Enough enough) {
    ull answer = 0;
    for (int b = bits - 1; b >= 0; --b)
        if (enough(answer | (1ULL << b))) answer |= 1ULL << b;
    return answer;
}
// [endregion]

// [region xor-count]
// Number of subarrays with xor exactly K: pairs of prefixes P[i] ^ P[j] == K, counted with a map of earlier prefixes.
ll subarraysWithXor(const vector<int>& a, int K) {
    map<int, ll> seen;
    seen[0] = 1;
    int prefix = 0;
    ll answer = 0;
    for (int x : a) {
        prefix ^= x;
        if (auto it = seen.find(prefix ^ K); it != seen.end()) answer += it->second;
        ++seen[prefix];
    }
    return answer;
}
// [endregion]

int main() {
    // lowbit
    assert(lowBit(0) == 0 && lowBit(1ULL << 63) == (1ULL << 63));
    assert(removeLow(0) == 0 && removeLow(1ULL << 63) == 0);
    assert(lowBit(12) == 4 && lowBit(8) == 8 && lowBit(7) == 1 && lowBit(1LL << 62) == (1LL << 62) && lowBit(static_cast<ull>(-8)) == 8);
    assert(lowIndex(12) == 2 && lowIndex(1) == 0 && lowIndex(1ULL << 63) == 63);
    // builtins
    assert(ones(0) == 0 && ones(255) == 8 && ones(~0ULL) == 64 && parityOf(7) == 1 && parityOf(3) == 0);
    assert(zerosAtEnd(40) == 3 && zerosAtStart(1) == 63 && highIndex(40) == 5 && highIndex(1) == 0);
    assert(popcount(0u) == 0 && countr_zero(0u) == 32 && bit_width(40u) == 6);
    // remove-low
    assert(removeLow(44) == 40 && removeLow(1) == 0 && removeLow(0) == 0);
    assert(isPowerOfTwo(1) && isPowerOfTwo(64) && !isPowerOfTwo(0) && !isPowerOfTwo(12) && isPowerOfTwo(1LL << 62));
    { vector<int> got; forEachBit(44, [&](int i) { got.push_back(i); }); assert((got == vector<int>{2, 3, 5})); }
    // submasks
    { vector<int> got; forEachSubmask(11, [&](int s) { got.push_back(s); }); assert((got == vector<int>{11, 10, 9, 8, 3, 2, 1, 0})); }
    { int c = 0; forEachSubmask(0, [&](int) { ++c; }); assert(c == 1); }
    { long long pairs = 0; for (int m = 0; m < (1 << 8); ++m) forEachSubmask(m, [&](int) { ++pairs; }); assert(pairs == 6561); }   // 3^8
    { int c = 0; forEachSubsetOfSize(6, 3, [&](int) { ++c; }); assert(c == 20); }
    // greedy-high
    { vector<ull> a = {12, 10, 15, 9, 6}; ull ans = buildFromTop(4, [&](ull cand) { int c = 0; for (ull x : a) c += (x & cand) == cand; return c >= 3; }); assert(ans == 8); }
    // xor-count
    assert(subarraysWithXor({1, 2, 3, 0, 3}, 3) == 6);       // six subarrays: [1,2] [3] [3,0] [1,2,3,0,3] [0,3] [3]
    { vector<int> a = {1, 2, 3, 0, 3}; ll brute = 0; for (size_t i = 0; i < a.size(); ++i) { int x = 0; for (size_t j = i; j < a.size(); ++j) { x ^= a[j]; brute += x == 3; } } assert(brute == subarraysWithXor(a, 3)); }
    cout << "snippets ok\n";
}
