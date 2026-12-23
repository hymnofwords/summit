#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, m;
    cin >> n >> m;
    while (n--) {
        vector<ll> row(m);
        for (auto& x : row) cin >> x;
        cout << min_element(row.begin(), row.end()) - row.begin() + 1 << " ";
    }
    cout << "\n";
}
