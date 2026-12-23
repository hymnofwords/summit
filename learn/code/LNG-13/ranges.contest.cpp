#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> pre(n + 1);
    for (int i = 0, x; i < n; ++i) { cin >> x; pre[i + 1] = pre[i] + x; }
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << pre[r] - pre[l] << "\n";
    }
}
