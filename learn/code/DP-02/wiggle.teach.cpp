// Gentle array, teaching version: fill the zeros of an array with values from 1 to m so that neighbours differ by at most d.
// Input: n, m, d, then n numbers (0 = free, otherwise the fixed value). Output: the number of ways modulo 998244353.
#include <iostream>
#include <vector>
using namespace std;
const long long MOD = 998244353;
// [region solve]
// ways[v] = number of ways to fill the prefix so far when its last element is v.
long long countFillings(int m, int d, const vector<int>& a) {
    vector<long long> ways(m + 1, 0);
    for (int v = 1; v <= m; ++v) ways[v] = (a[0] == 0 || a[0] == v) ? 1 : 0;
    for (size_t i = 1; i < a.size(); ++i) {
        vector<long long> next(m + 1, 0);
        for (int v = 1; v <= m; ++v) {
            if (a[i] != 0 && a[i] != v) continue;           // the position is fixed to another value
            for (int u = max(1, v - d); u <= min(m, v + d); ++u) next[v] = (next[v] + ways[u]) % MOD;
        }
        ways = next;
    }
    long long total = 0;
    for (int v = 1; v <= m; ++v) total = (total + ways[v]) % MOD;
    return total;
}
// [endregion]

int main() {
    int n, m, d;
    cin >> n >> m >> d;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    cout << countFillings(m, d, a) << "\n";
}
