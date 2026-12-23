#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, count = 0;
    scanf("%d", &n);
    while (n--) {
        long long a;
        scanf("%lld", &a);
        int c = 0;
        for (int b = 0; b < 63; ++b) c += a >> b & 1;
        count += c <= 2;
    }
    printf("%d\n", count);
}
