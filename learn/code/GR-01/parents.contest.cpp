// Parent array, contest version: no child lists, only counts.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<int> depth(n + 1, 0), childCount(n + 1, 0), atDepth(n + 1, 0);
    atDepth[0] = 1;                                              // the root
    int height = 0;
    for (int i = 2; i <= n; ++i) {
        int p;
        scanf("%d", &p);
        ++childCount[p];
        depth[i] = depth[p] + 1;
        height = max(height, depth[i]);
        ++atDepth[depth[i]];
    }
    int leaves = (int)count(childCount.begin() + 1, childCount.end(), 0);
    // [endregion]
    printf("%d %d %d\n", leaves, height, *max_element(atDepth.begin(), atDepth.end()));
}
