#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        int n;
        scanf("%d", &n);
        vector<int> open(n + 1, 0);
        for (int s = 1; s <= n; ++s)
            for (int k = s; k <= n; k += s) open[k] ^= 1;
        int c = 0;
        for (int k = 1; k <= n; ++k) c += open[k];
        printf("%d\n", c);
    }
}
