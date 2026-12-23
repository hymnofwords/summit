#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, q;
    cin >> n >> q;
    set<pair<int, int>> on;
    while (q--) {
        int a, b;
        cin >> a >> b;
        pair<int, int> e = minmax(a, b);
        if (!on.erase(e)) on.insert(e);
        vector<int> label(n);
        iota(label.begin(), label.end(), 0);
        for (int r = 0; r < n; ++r)
            for (auto [x, y] : on) label[x] = label[y] = min(label[x], label[y]);
        cout << set<int>(label.begin(), label.end()).size() << " ";
    }
    cout << "\n";
}
