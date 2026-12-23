#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<bool> used(n + 2, false);
    while (q--) {
        int p;
        scanf("%d", &p);
        int s = p;
        while (s <= n && used[s]) ++s;
        if (s > n) puts("0");
        else printf("%d\n", s), used[s] = true;
    }
}
