#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> par(n, 0), depth(n, 0);
    for (int i = 1; i < n; ++i) { cin >> par[i]; depth[i] = depth[par[i]] + 1; }    // parents come first
    for (int d : depth) cout << d << " ";
    cout << "\n";
}
