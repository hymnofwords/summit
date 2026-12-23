#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> a(n, vector<long long>(n)), b = a;
    for (auto* m : {&a, &b})
        for (auto& r : *m)
            for (auto& x : r) cin >> x;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            long long s = 0;
            for (int k = 0; k < n; ++k) s += a[i][k] * b[k][j];
            cout << s << (j == n - 1 ? "\n" : " ");
        }
}
