// Repeating bits, teaching version: count the binary strings of length n that have exactly k places where two neighbours are equal.
// Input: n and k. Output: the count modulo 998244353.
#include <iostream>
#include <vector>
using namespace std;
const long long MOD = 998244353;
// [region solve]
// ways[e][b] = strings of the current length with e equal pairs so far that end in bit b.
// A new bit equal to the last one adds an equal pair; a different bit adds none.
long long countStrings(int n, int k) {
    if (k > n - 1) return 0;
    vector<vector<long long>> ways(k + 1, vector<long long>(2, 0));
    ways[0][0] = ways[0][1] = 1;                            // length 1: no pairs yet
    for (int length = 2; length <= n; ++length) {
        vector<vector<long long>> next(k + 1, vector<long long>(2, 0));
        for (int e = 0; e <= k; ++e)
            for (int b = 0; b < 2; ++b) {
                next[e][b] = (next[e][b] + ways[e][1 - b]) % MOD;                      // a different bit before: pairs unchanged
                if (e > 0) next[e][b] = (next[e][b] + ways[e - 1][b]) % MOD;           // the same bit before: one more equal pair
            }
        ways = next;
    }
    return (ways[k][0] + ways[k][1]) % MOD;
}
// [endregion]

int main() {
    int n, k;
    cin >> n >> k;
    cout << countStrings(n, k) << "\n";
}
