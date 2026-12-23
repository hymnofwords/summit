// Brute force: count the permutations of the tasks that respect every requirement.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto& [a, b] : e) cin >> a >> b;
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    int good = 0;
    do {
        vector<int> pos(n + 1);
        for (int i = 0; i < n; ++i) pos[p[i]] = i;
        bool ok = true;
        for (auto [a, b] : e) ok = ok && pos[a] < pos[b];
        good += ok;
    } while (next_permutation(p.begin(), p.end()));
    cout << (good == 1 ? "YES" : "NO") << "\n";
}
