#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int q;
    scanf("%d", &q);
    // [region snippet]
    auto str = [](__int128 v) {
        string s = v ? "" : "0";
        for (; v > 0; v /= 10) s += char('0' + (int)(v % 10));
        reverse(s.begin(), s.end());
        return s;
    };
    while (q--) {
        ll a, b, c, d;
        scanf("%lld %lld %lld %lld", &a, &b, &c, &d);
        __int128 l = (__int128)a * d, r = (__int128)c * b;
        printf("%c %s\n", "<=>"[(l >= r) + (l > r)], str((__int128)a * c).c_str());
    }
    // [endregion]
}
