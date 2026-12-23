// Frequency arrays, teaching version.
// Input: n (1 <= n <= 2*10^5), then n values, each between 0 and 10^6.
// Output, one line each:
//   1. how many different values appear
//   2. the most frequent value (the smallest one if several tie) and how often it appears
//   3. the mex: the smallest value >= 0 that does not appear
//   4. how many pairs of equal values can be made (each value used at most once)
//   5. all n values in increasing order, produced from the counts alone
#include <iostream>

const int MAX_VALUE = 1'000'000;
int cnt[MAX_VALUE + 2];      // cnt[v] = how many times v appeared. One box for every possible
                             // value 0..MAX_VALUE, plus one spare box so the mex search has a place
                             // to stop. Global, so every box starts at 0.

int main() {
    int n;
    std::cin >> n;
    // [region build]
    for (int i = 0; i < n; i++) {
        int value;
        std::cin >> value;
        cnt[value]++;        // one stroke in box number "value"
    }
    // [endregion]

    // [region questions]
    int distinct = 0;
    int modeValue = 0;       // the most frequent value seen so far (smallest on ties)
    long long pairs = 0;
    for (int v = 0; v <= MAX_VALUE; v++) {
        if (cnt[v] > 0) distinct++;
        if (cnt[v] > cnt[modeValue]) modeValue = v;   // strict ">" keeps the smaller value on a tie
        pairs += cnt[v] / 2;                          // 5 socks of one colour make 2 pairs
    }
    int mex = 0;
    while (cnt[mex] > 0) mex++;                       // stops at MAX_VALUE + 1 at the latest
    // [endregion]

    std::cout << distinct << '\n';
    std::cout << modeValue << ' ' << cnt[modeValue] << '\n';
    std::cout << mex << '\n';
    std::cout << pairs << '\n';

    // [region sorted]
    int printed = 0;
    for (int v = 0; v <= MAX_VALUE; v++) {
        for (int k = 0; k < cnt[v]; k++) {            // print v exactly cnt[v] times
            printed++;
            std::cout << v << (printed < n ? ' ' : '\n');
        }
    }
    // [endregion]
    return 0;
}
