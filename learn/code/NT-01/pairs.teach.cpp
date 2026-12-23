// pairs: n integers (possibly negative). Count the pairs i < j whose sum is even.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    ll even = 0, odd = 0;
    for (int i = 0; i < n; ++i) {
        ll x;
        scanf("%lld", &x);
        if (x % 2 == 0) ++even;          // -4 % 2 is 0, and -3 % 2 is -1, so "not zero" means odd
        else ++odd;
    }
    printf("%lld\n", even * (even - 1) / 2 + odd * (odd - 1) / 2);
}
