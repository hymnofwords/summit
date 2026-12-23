// panel: 64 switches numbered 0..63, all off. q commands: 1 i = switch on, 2 i = switch off, 3 i = flip,
// 4 i = print 1 if switch i is on else 0, 5 = print 1 if an odd number of switches are on else 0.
// At the end print the panel as one unsigned number (switch i is worth 2^i).
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int main() {
    int q;
    scanf("%d", &q);
    ull panel = 0;
    while (q--) {
        int c, i = 0;
        scanf("%d", &c);
        if (c != 5) scanf("%d", &i);
        if (c == 1) panel |= 1ULL << i;
        else if (c == 2) panel &= ~(1ULL << i);
        else if (c == 3) panel ^= 1ULL << i;
        else if (c == 4) printf("%d\n", (int)((panel >> i) & 1));
        else printf("%d\n", __builtin_parityll(panel));
    }
    printf("%llu\n", panel);
}
