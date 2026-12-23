#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> d(n);
    for (int& x : d) cin >> x;
    int codes = 1;
    for (int i = 0; i < n - 2; ++i) codes *= n;
    bool found = false;
    for (int code = 0; code < codes && !found; ++code) {   // every labelled tree has one Pruefer sequence
        vector<int> deg(n, 1);
        for (int i = 0, c = code; i < n - 2; ++i, c /= n) ++deg[c % n];
        found = deg == d;
    }
    cout << (found ? "YES" : "NO") << "\n";
}
