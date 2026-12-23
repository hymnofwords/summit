#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> items(n);
    for (auto& x : items) cin >> x;
    while (q--) {
        int s;
        cin >> s;
        set<int> t{0};
        for (int x : items) {
            vector<int> add;
            for (int v : t) if (v + x <= s) add.push_back(v + x);
            t.insert(add.begin(), add.end());
        }
        cout << (t.count(s) ? "YES" : "NO") << "\n";
    }
}
