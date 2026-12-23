#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    for (int i = 0; i < n; ++i) {
        set<int> smaller;
        for (int j = 0; j < n; ++j) if (a[j] < a[i]) smaller.insert(a[j]);
        printf("%d%c", (int)smaller.size(), i + 1 == n ? '\n' : ' ');
    }
    int q;
    scanf("%d", &q);
    while (q--) {
        int x, c = 0;
        scanf("%d", &x);
        for (int v : a) if (v < x) ++c;
        printf("%d\n", c);
    }
}
