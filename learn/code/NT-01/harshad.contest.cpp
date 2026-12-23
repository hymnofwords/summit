#include <bits/stdc++.h>
int main() {
    int n, c = 0;
    scanf("%d", &n);
    for (int x = 1; x <= n; ++x) {
        int s = 0;
        for (int t = x; t; t /= 10) s += t % 10;
        c += x % s == 0;
    }
    printf("%d\n", c);
}
