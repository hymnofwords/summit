#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<vector<long long>> c(201, vector<long long>(202, 0));
    for (int i = 0; i <= 200; ++i) {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j) c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % 1000000007;
    }
    int q;
    cin >> q;
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        long long s = 0;
        for (int i = l; i <= r; ++i) s = (s + c[i][k]) % 1000000007;
        cout << s << "\n";
    }
}
