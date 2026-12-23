#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, limit;
    cin >> n >> limit;
    vector<array<int, 3>> p(n);
    for (auto& q : p) cin >> q[0] >> q[1] >> q[2];
    for (int i = 0; i < n; ++i) {
        int c = 0;
        for (int j = 0; j < n; ++j) c += i != j && p[j][0] <= p[i][0] && p[j][1] <= p[i][1] && p[j][2] <= p[i][2];
        cout << c << " ";
    }
    cout << "\n";
}
