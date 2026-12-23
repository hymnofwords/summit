#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<vector<long long>> w(n, vector<long long>(n));
    for (auto& row : w) for (auto& x : row) cin >> x;
    if (n == 1) { cout << 0 << "\n"; return 0; }
    vector<int> p;
    for (int i = 1; i < n; ++i) p.push_back(i);
    long long best = LLONG_MAX;
    do {
        long long c = 0;
        int at = 0;
        for (int v : p) c += w[at][v], at = v;
        best = min(best, c + w[at][0]);
    } while (next_permutation(p.begin(), p.end()));
    cout << best << "\n";
}
