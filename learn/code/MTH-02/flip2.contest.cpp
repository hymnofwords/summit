#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    static char buf[200005];
    while (t--) {
        scanf("%s", buf);
        int n = strlen(buf);
        long long cost = 0;
        int open = -1, count = 0;
        for (int i = 0; i < n; ++i) {
            if (buf[i] != 'T') continue;
            ++count;
            if (open < 0) open = i;
            else { cost += i - open; open = -1; }
        }
        printf("%lld\n", count % 2 ? -1LL : cost);
    }
}
