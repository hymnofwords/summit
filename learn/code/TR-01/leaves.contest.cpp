// Shape of a rooted tree, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> degree(n + 1, 0);
    for (int i = 0; i + 1 < n; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        ++degree[a];
        ++degree[b];
    }
    // [region snippet]
    int leaves = 0, widest = 0;
    for (int v = 1; v <= n; ++v) {
        int children = degree[v] - (v != 1);
        leaves += children == 0;
        widest = max(widest, children);
    }
    // [endregion]
    printf("%d %d\n", leaves, widest);
}
