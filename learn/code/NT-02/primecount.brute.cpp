#include <bits/stdc++.h>
using namespace std;
bool isPrime(int x) {
    if (x < 2) return false;
    for (int d = 2; d * d <= x; ++d) if (x % d == 0) return false;
    return true;
}
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        int l, r, c = 0;
        scanf("%d %d", &l, &r);
        for (int x = l; x <= r; ++x) c += isPrime(x);
        printf("%d\n", c);
    }
}
