// Example problem E1 of CMB-01.01 "Door codes", teaching version.
// Input: t, then t lines "A D lo hi": A letter keys, D digit keys, code lengths lo..hi.
// A code must start with a letter and contain at least one digit. Print the number of codes.
// Limits: 1 <= A, 0 <= D, A + D <= 36, 1 <= lo <= hi <= 12 (the answer then fits in long long).
#include <iostream>

// [region count]
// base^exp by repeated multiplication: exact, unlike std::pow, which works with doubles.
long long power(long long base, int exp) {
    long long result = 1;
    for (int i = 0; i < exp; i++) result *= base;
    return result;
}

long long countCodes(long long letters, long long digits, int lo, int hi) {
    long long total = 0;
    for (int len = lo; len <= hi; len++) {                          // sum rule: codes of different lengths never coincide
        long long startsWithLetter = letters * power(letters + digits, len - 1);   // product rule
        long long lettersOnly = power(letters, len);                // the codes we do not want: no digit at all
        total += startsWithLetter - lettersOnly;                    // complement: all of them minus the unwanted ones
    }
    return total;
}
// [endregion]

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        long long a, d;
        int lo, hi;
        std::cin >> a >> d >> lo >> hi;
        std::cout << countCodes(a, d, lo, hi) << '\n';
    }
    return 0;
}
