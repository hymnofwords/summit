// Sums of different numbers, teaching version.
// Input: n. Count the ways to write n as a sum of different positive whole numbers, where the order does not matter
// (3 + 1 and 1 + 3 are the same way). Output the count modulo 1000000007.
#include <iostream>
#include <vector>
using namespace std;
const long long MOD = 1000000007;
// [region solve]
long long countDistinct(int n) {
    // ways[s] = number of ways to make sum s from the numbers considered so far, each used at most once
    vector<long long> ways(n + 1, 0);
    ways[0] = 1;
    for (int part = 1; part <= n; ++part)                    // consider the numbers one at a time, in increasing order
        for (int s = n; s >= part; --s)                      // downwards, so that `part` is used at most once
            ways[s] = (ways[s] + ways[s - part]) % MOD;
    return ways[n];
}
// [endregion]

int main() {
    int n;
    cin >> n;
    cout << countDistinct(n) << "\n";
}
