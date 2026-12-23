#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    static char buf[200005];
    scanf("%s", buf);
    vector<int> pos[26];
    for (int i = 1; i <= n; ++i) pos[buf[i - 1] - 'a'].push_back(i);
    while (q--) {
        int l, r;
        char c;
        scanf("%d %d %c", &l, &r, &c);
        auto& p = pos[c - 'a'];
        printf("%d\n", int(upper_bound(p.begin(), p.end(), r) - lower_bound(p.begin(), p.end(), l)));
    }
}
