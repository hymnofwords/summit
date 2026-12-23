#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    int c = 0;
    for (int k = 2; k <= n; ++k) {
        int x = k, w = 0;
        for (int d = 2; d <= k; ++d) if (x % d == 0) { ++w; while (x % d == 0) x /= d; }
        c += w == 3;
    }
    printf("%d\n", c);
}
