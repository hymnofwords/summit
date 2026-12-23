// Binary strings with no three equal bits in a row, teaching version.
// Input: n. Output: how many binary strings of length n contain no run of three equal bits, modulo 1000000007.
#include <iostream>
using namespace std;
const long long MOD = 1000000007;
// [region solve]
long long countStrings(int n) {
    // ways[bit][run]: strings of the current length that end in `bit`, with a final run of `run` equal bits (run is 1 or 2)
    long long ways[2][3] = {{0, 1, 0}, {0, 1, 0}};         // length 1: the string "0" or the string "1"
    for (int length = 2; length <= n; ++length) {
        long long next[2][3] = {{0, 0, 0}, {0, 0, 0}};
        for (int bit = 0; bit < 2; ++bit) {
            next[bit][1] = (ways[1 - bit][1] + ways[1 - bit][2]) % MOD;   // switch bit: a new run of length 1
            next[bit][2] = ways[bit][1];                                   // repeat the bit: the run grows from 1 to 2
        }
        for (int bit = 0; bit < 2; ++bit)
            for (int run = 1; run <= 2; ++run) ways[bit][run] = next[bit][run];
    }
    long long total = 0;
    for (int bit = 0; bit < 2; ++bit)
        for (int run = 1; run <= 2; ++run) total += ways[bit][run];
    return total % MOD;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    cout << countStrings(n) << "\n";
}
