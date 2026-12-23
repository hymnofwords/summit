#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    bitset<64> b;
    while (q--) {
        int c, i = 0;
        scanf("%d", &c);
        if (c != 5) scanf("%d", &i);
        if (c == 1) b.set(i);
        else if (c == 2) b.reset(i);
        else if (c == 3) b.flip(i);
        else if (c == 4) printf("%d\n", (int)b[i]);
        else printf("%d\n", (int)(b.count() % 2));
    }
    printf("%llu\n", b.to_ullong());
}
