#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    // [region snippet]
    vector<int> v;                              // a sorted vector: slow to insert, but no special header
    while (q--) {
        char op;
        int x;
        scanf(" %c %d", &op, &x);
        auto it = lower_bound(v.begin(), v.end(), x);
        bool has = it != v.end() && *it == x;
        if (op == 'I') { if (!has) v.insert(it, x); printf("%d\n", !has); }
        else if (op == 'D') { if (has) v.erase(it); printf("%d\n", has); }
        else if (op == 'K') printf("%d\n", x >= 1 && x <= (int)v.size() ? v[x - 1] : -1);
        else printf("%d\n", (int)(it - v.begin()));
    }
    // [endregion]
}
