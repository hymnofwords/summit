// Sum of subarray xors, contest version: for each bit, track how many subarrays ending here have the bit set.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (auto& x : a) scanf("%d", &x);
    // [region snippet]
    const long long MOD = 1000000007;
    long long answer = 0;
    for (int b = 0; b < 30; ++b) {
        long long endingHere = 0, total = 0;                  // subarrays ending at i whose xor has bit b / the same summed over i
        for (int i = 0; i < n; ++i) {
            // extend each subarray ending at i-1 by a[i]: a set bit stays set if a[i] has 0 there, and flips if a[i] has 1.
            // The new one-element subarray {a[i]} has the bit set when a[i] has it.
            endingHere = (a[i] >> b & 1) ? (i - endingHere) + 1 : endingHere;
            total += endingHere;
        }
        answer = (answer + total % MOD * ((1LL << b) % MOD)) % MOD;
    }
    // [endregion]
    printf("%lld\n", answer);
}
