#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    cin >> n;
    vector<int> f(n + 1);
    for (int i = 1; i <= n; ++i) cin >> f[i];
    cin >> q;
    while (q--) {
        int x; long long k; cin >> x >> k;
        vector<int> seen(n + 1, -1), path;
        while (seen[x] < 0) seen[x] = path.size(), path.push_back(x), x = f[x];
        long long start = seen[x], len = path.size() - start;
        cout << (k < (long long)path.size() ? path[k] : path[start + (k - start) % len]) << "\n";
    }
}
