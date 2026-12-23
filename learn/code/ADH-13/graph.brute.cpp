#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    set<pair<int, int>> e;
    while (m--) { int a, b; cin >> a >> b; e.insert(minmax(a, b)); }
    cout << e.size();
    for (auto [a, b] : e) cout << " " << a << " " << b;
    cout << " ok\n";
}
