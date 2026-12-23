#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    map<int, int> d;
    // [region snippet]
    while (q--) {
        char op;
        scanf(" %c", &op);
        if (op == 'B') {
            int l, r;
            scanf("%d %d", &l, &r);
            auto it = d.lower_bound(l);
            bool ok = !(it != d.end() && it->first < r) && !(it != d.begin() && prev(it)->second > l);
            if (ok) d[l] = r;
            printf("%d\n", ok);
        } else if (op == 'C') {
            int l;
            scanf("%d", &l);
            printf("%d\n", (int)d.erase(l));
        } else {
            int t;
            scanf("%d", &t);
            auto it = d.upper_bound(t);
            if (it == d.begin() || (--it)->second <= t) puts("-1");
            else printf("%d %d\n", it->first, it->second);
        }
    }
    // [endregion]
}
