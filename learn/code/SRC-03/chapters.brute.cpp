// Reference: walk through the chapters, subtracting lengths.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> len(n); for (auto& v : len) cin >> v;
    int q; cin >> q;
    while (q--) { long long p; cin >> p; int i = 0; while (p > len[i]) { p -= len[i]; i++; } cout << i + 1 << '\n'; }
}
