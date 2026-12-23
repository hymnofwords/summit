// Ordered sums with no repeated neighbour, teaching version.
// Input: n and k. Count the sequences of whole numbers, each from 1 to k, that add up to n and in which no two
// neighbouring numbers are equal. The order matters: 1 2 and 2 1 are different. Output the count modulo 1000000007.
#include <iostream>
#include <vector>
using namespace std;
const long long MOD = 1000000007;
// [region solve]
long long countSequences(int n, int k) {
    // ends[s][p] = sequences that add up to s and whose last number is p; total[s] = the sum over p
    vector<vector<long long>> ends(n + 1, vector<long long>(k + 1, 0));
    vector<long long> total(n + 1, 0);
    total[0] = 1;                                            // the empty sequence, which has no last number
    for (int s = 1; s <= n; ++s) {
        for (int p = 1; p <= k && p <= s; ++p) {
            // put p last: before it comes any sequence adding to s - p, except those that already end in p
            ends[s][p] = (total[s - p] - ends[s - p][p] + MOD) % MOD;
            total[s] = (total[s] + ends[s][p]) % MOD;
        }
    }
    return total[n];
}
// [endregion]

int main() {
    int n, k;
    cin >> n >> k;
    cout << countSequences(n, k) << "\n";
}
