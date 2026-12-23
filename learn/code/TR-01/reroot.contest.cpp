// Change the root, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, r;
    scanf("%d %d", &n, &r);
    vector<int> parent(n + 1, 0);
    for (int v = 2; v <= n; ++v) scanf("%d", &parent[v]);
    // [region snippet]
    int child = r, up = parent[r];
    parent[r] = 0;
    while (up != 0) {
        int next = parent[up];
        parent[up] = child;
        child = up;
        up = next;
    }
    // [endregion]
    bool first = true;
    for (int v = 1; v <= n; ++v) {
        if (v == r) continue;
        printf(first ? "%d" : " %d", parent[v]);
        first = false;
    }
    puts("");
}
