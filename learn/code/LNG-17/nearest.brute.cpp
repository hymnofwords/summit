#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    while (q--) {
        int x, best = -1;
        bool found = false;
        cin >> x;
        for (int y : a) if (y >= x && (!found || y < best)) { best = y; found = true; }
        cout << best << "\n";
    }
}
