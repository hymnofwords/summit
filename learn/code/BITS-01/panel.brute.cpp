#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    bool on[64] = {};
    while (q--) {
        int c, i = 0;
        scanf("%d", &c);
        if (c != 5) scanf("%d", &i);
        if (c == 1) on[i] = true;
        else if (c == 2) on[i] = false;
        else if (c == 3) on[i] = !on[i];
        else if (c == 4) printf("%d\n", on[i] ? 1 : 0);
        else { int cnt = 0; for (int k = 0; k < 64; ++k) cnt += on[k]; printf("%d\n", cnt % 2); }
    }
    unsigned long long v = 0, p = 1;
    for (int k = 0; k < 64; ++k) { if (on[k]) v += p; p *= 2; }
    printf("%llu\n", v);
}
