#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll a, b;
        scanf("%lld %lld", &a, &b);
        ll m = ((a % b) + b) % b;
        ll fl = (a - m) / b;
        printf("%lld %lld %lld\n", fl, fl + (m != 0), m);
    }
}
