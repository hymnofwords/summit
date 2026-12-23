#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    static char buf[200005];
    scanf("%s", buf);
    while (q--) {
        int l, r;
        char c;
        scanf("%d %d %c", &l, &r, &c);
        int cnt = 0;
        for (int i = l; i <= r; ++i) cnt += buf[i - 1] == c;
        printf("%d\n", cnt);
    }
}
