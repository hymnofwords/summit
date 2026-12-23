// Next free seat, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    // [region snippet]
    vector<int> nxt(n + 2);
    iota(nxt.begin(), nxt.end(), 0);
    function<int(int)> find = [&](int x) { return nxt[x] == x ? x : nxt[x] = find(nxt[x]); };
    // [endregion]
    while (q--) {
        int p;
        scanf("%d", &p);
        int s = find(p);
        if (s == n + 1) puts("0");
        else printf("%d\n", s), nxt[s] = s + 1;
    }
}
