#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        long long i, n;
        scanf("%lld %lld", &i, &n);
        long long count = 0, last = i;
        while (i <= n) {
            ++count; last = i;
            i = (i | (i - 1)) + 1;                       // another identity for "add the lowest set bit": fill the low zeros, then add 1
        }
        printf("%lld %lld\n", count, last);
    }
}
