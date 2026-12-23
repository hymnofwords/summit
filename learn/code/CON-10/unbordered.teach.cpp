// Counts unbordered strings of every length 1..n over an alphabet of k letters.
// A border is a proper, non-empty prefix that is also a suffix.
#include <iostream>
#include <vector>

const long long MOD = 998244353;

// [region teach]
// unbordered[len] = all strings of this length, minus those whose SHORTEST border has length b.
std::vector<long long> unbordered_counts(long long letters, int longest) {
    std::vector<long long> unbordered(longest + 1, 0);
    std::vector<long long> power(longest + 1, 1);                      // power[i] = letters^i
    for (int i = 1; i <= longest; ++i) power[i] = power[i - 1] * (letters % MOD) % MOD;
    for (int len = 1; len <= longest; ++len) {
        long long bordered = 0;
        for (int b = 1; 2 * b <= len; ++b) {                           // a shortest border is at most half
            const long long middle = power[len - 2 * b];               // letters between the two copies
            bordered = (bordered + unbordered[b] * middle) % MOD;      // the border itself has no border
        }
        unbordered[len] = (power[len] - bordered + MOD) % MOD;
    }
    return unbordered;
}
// [endregion]

int main() {
    long long letters;
    int longest;
    std::cin >> letters >> longest;
    const std::vector<long long> counts = unbordered_counts(letters, longest);
    for (int len = 1; len <= longest; ++len) std::cout << counts[len] << (len == longest ? '\n' : ' ');
}
