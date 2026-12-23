#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> par(n, 0);
    for (int i = 1; i < n; ++i) cin >> par[i];
    for (int i = 0; i < n; ++i) {
        int d = 0;
        for (int u = i; u != 0; u = par[u]) ++d;
        cout << d << " ";
    }
    cout << "\n";
}
