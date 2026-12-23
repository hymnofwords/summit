// Tilings of a 2 x n corridor, teaching version.
// Tiles: 1 x 2 dominoes (laid either way round) and 2 x 2 squares. Input: n. Output: the number of ways to cover the
// whole corridor with no overlap and no gap, modulo 1000000007.
#include <iostream>
#include <vector>
using namespace std;
const long long MOD = 1000000007;
// [region solve]
long long tilings(int n) {
    // ways[i] = number of ways to tile a corridor of length i
    vector<long long> ways(n + 2, 0);
    ways[0] = 1;                                            // the empty corridor has exactly one tiling: lay nothing
    ways[1] = 1;                                            // one vertical domino
    for (int i = 2; i <= n; ++i)
        ways[i] = (ways[i - 1]                              // the last column is one vertical domino
                   + ways[i - 2]                            // the last two columns hold two horizontal dominoes
                   + ways[i - 2]) % MOD;                    // or one 2 x 2 square
    return ways[n];
}
// [endregion]

int main() {
    int n;
    cin >> n;
    cout << tilings(n) << "\n";
}
