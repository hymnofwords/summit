#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> cover(2 * 40 + 3, 0);             // index 2x = the point x; index 2x+1 = the open stretch (x, x+1)
    for (int i = 0; i < n; ++i) {
        int s, e;
        scanf("%d %d", &s, &e);
        for (int k = 2 * s; k <= 2 * e; ++k) cover[k] = 1;
    }
    int blocks = 0, length = 0;
    for (size_t k = 0; k < cover.size(); ++k) {
        if (cover[k] && (k == 0 || !cover[k - 1])) ++blocks;
        if (cover[k] && k % 2 == 1) ++length;
    }
    printf("%d %d\n", blocks, length);
}
