// Brute force: build every tree shape by plain recursion on the choice of root.
#include <bits/stdc++.h>
using namespace std;
vector<long long> w;
long long go(int l, int r, int depth) {            // keys l..r hang below a node at depth-1; cost counted with absolute depth
    if (l > r) return 0;
    long long best = LLONG_MAX;
    for (int root = l; root <= r; ++root)
        best = min(best, w[root] * depth + go(l, root - 1, depth + 1) + go(root + 1, r, depth + 1));
    return best;
}
int main() {
    int n;
    cin >> n;
    w.resize(n);
    for (auto& x : w) cin >> x;
    cout << go(0, n - 1, 1) << "\n";
}
