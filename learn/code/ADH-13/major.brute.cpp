#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    map<int, int> m;
    for (int i = 0, v; i < n; ++i) cin >> v, ++m[v];
    for (auto [k, c] : m) if (2 * c > n) cout << k << "\n";
}
