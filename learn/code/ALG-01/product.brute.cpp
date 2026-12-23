#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<long long>> a(n, vector<long long>(m)), b(m, vector<long long>(k));
    for (auto& row : a) for (auto& x : row) cin >> x;
    for (auto& row : b) for (auto& x : row) cin >> x;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < k; ++j) {
            __int128 s = 0;
            for (int t = 0; t < m; ++t) s += (__int128)a[i][t] * b[t][j];
            cout << (long long)(s % 1000000007) << " \n"[j + 1 == k];
        }
}
