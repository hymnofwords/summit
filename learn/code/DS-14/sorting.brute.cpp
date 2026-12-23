#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    while (m--) {
        int l, r, x, c = 0;
        cin >> l >> r >> x;
        for (int i = l - 1; i < r; ++i) c += a[i] <= x;
        cout << c << "\n";
    }
}
