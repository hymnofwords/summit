// Even shares, teaching version: count the subsets of n numbers whose sum is divisible by m, modulo 998244353.
// Input: n, m, then n numbers. The empty subset counts (its sum 0 is divisible by m).
#include <iostream>
#include <vector>
using namespace std;
const long long MOD = 998244353;
// [region solve]
// ways[r] = number of subsets of the numbers seen so far whose sum leaves remainder r when divided by m.
long long evenShares(int m, const vector<long long>& a) {
    vector<long long> ways(m, 0);
    ways[0] = 1;                                            // the empty subset
    for (long long x : a) {
        vector<long long> next = ways;                      // not taking x keeps every count
        for (int r = 0; r < m; ++r) {
            int to = (r + x % m) % m;                       // taking x moves remainder r to remainder r + x
            next[to] = (next[to] + ways[r]) % MOD;
        }
        ways = next;
    }
    return ways[0];
}
// [endregion]

int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << evenShares(m, a) << "\n";
}
