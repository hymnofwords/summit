#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    while (q--) {
        int i, j, k;
        cin >> i >> j >> k;
        vector<int> old = a;      // copy everything, then place the three values
        a[j] = old[i];
        a[k] = old[j];
        a[i] = old[k];
    }
    for (int i = 0; i < n; ++i) cout << a[i] << " \n"[i + 1 == n];
}
