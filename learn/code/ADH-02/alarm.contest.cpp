#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k, t; scanf("%d %d %d", &n, &k, &t);
    int cur = 0, best = 0, runs = 0, first = -1;
    for (int i = 1; i <= n; ++i) {
        int x; scanf("%d", &x);
        if (x > t) {
            if (!cur) ++runs;
            best = max(best, ++cur);
            if (cur == k && first < 0) first = i;
        } else cur = 0;
    }
    printf("%d %d %d\n", first, best, runs);
}
