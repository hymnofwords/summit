#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    // A new key becomes a child of its nearer-in-order neighbour that is deeper: depth = max(depth of predecessor, depth of successor) + 1.
    map<int, int> depth;
    int height = 0;
    long long total = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        auto it = depth.lower_bound(x);
        int d = -1;
        if (it != depth.end()) d = max(d, it->second);
        if (it != depth.begin()) d = max(d, prev(it)->second);
        ++d;
        depth[x] = d;
        height = max(height, d + 1);
        total += d;
    }
    printf("%d %lld\n", height, total);
    // [endregion]
}
