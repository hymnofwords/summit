// Broken stairs, teaching version: climb from step 0 to step n, jumping 1 to k steps at a time, never landing on a broken step.
// Input: n, k, b, then b broken step numbers (1 to n - 1). Output: the number of ways modulo 998244353.
#include <iostream>
#include <vector>
using namespace std;
const long long MOD = 998244353;
// [region solve]
// ways[i] = number of ways to land on step i. ways[i] is the sum of ways[j] for the k steps before it (unless step i is broken).
// A running prefix sum turns each such sum into one subtraction.
long long climbWays(int n, int k, const vector<bool>& broken) {
    vector<long long> ways(n + 1, 0), prefix(n + 2, 0);     // prefix[i] = ways[0] + ... + ways[i - 1]
    ways[0] = 1;
    prefix[1] = 1;
    for (int i = 1; i <= n; ++i) {
        if (!broken[i]) {
            int from = max(0, i - k);                       // the earliest step from which one jump reaches step i
            ways[i] = (prefix[i] - prefix[from] + MOD) % MOD;
        }
        prefix[i + 1] = (prefix[i] + ways[i]) % MOD;
    }
    return ways[n];
}
// [endregion]

int main() {
    int n, k, b;
    cin >> n >> k >> b;
    vector<bool> broken(n + 1, false);
    for (int i = 0; i < b; ++i) {
        int x;
        cin >> x;
        broken[x] = true;
    }
    cout << climbWays(n, k, broken) << "\n";
}
