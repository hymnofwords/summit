#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    map<int, int> delta;                                       // a sorted map of "+1 at l, -1 at r" is a compressed difference array
    for (int i = 0; i < n; ++i) {
        int l, r;
        scanf("%d %d", &l, &r);
        ++delta[l];
        --delta[r];
    }
    ll one = 0, two = 0;
    int cover = 0, prevX = 0;
    for (auto [x, d] : delta) {
        if (cover >= 1) one += x - prevX;
        if (cover >= 2) two += x - prevX;
        cover += d;
        prevX = x;
    }
    printf("%lld %lld\n", one, two);
    // [endregion]
}
