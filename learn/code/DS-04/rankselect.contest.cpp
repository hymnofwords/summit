#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    // [region snippet]
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    sort(a.begin(), a.end());                              // the keys never change, so a sorted vector is the whole structure
    while (q--) {
        char type;
        int v;
        scanf(" %c %d", &type, &v);
        printf("%d\n", type == 'K' ? a[v - 1] : (int)(lower_bound(a.begin(), a.end(), v) - a.begin()));
    }
    // [endregion]
}
