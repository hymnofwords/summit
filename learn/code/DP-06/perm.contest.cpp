#include <bits/stdc++.h>
using namespace std;
// [region snippet]
const long long MOD = 1000000007;
// permutations of 1..n whose neighbours follow s (s[i] is '<' or '>')
long long countPerms(const string& s) {
    int n = s.size() + 1;
    vector<long long> d(1, 1);                          // d[j]: the last value has rank j among the placed
    for (int len = 2; len <= n; ++len) {
        vector<long long> pre(len, 0), next(len, 0);
        for (int j = 0; j + 1 < len; ++j) pre[j + 1] = (pre[j] + d[j]) % MOD;
        for (int j = 0; j < len; ++j)
            next[j] = s[len - 2] == '<' ? pre[j] : (pre[len - 1] - pre[j] + MOD) % MOD;
        d = next;
    }
    long long total = 0;
    for (long long x : d) total = (total + x) % MOD;
    return total;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    string s;
    if (n > 1) cin >> s;
    cout << countPerms(s) << "\n";
}
