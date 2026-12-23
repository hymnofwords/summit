#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, colours, q;
    cin >> n >> colours >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    while (q--) {
        int x, y, best = -1;
        cin >> x >> y;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (a[i] == x && a[j] == y && (best < 0 || abs(i - j) < best)) best = abs(i - j);
        cout << best << "\n";
    }
}
