// fractions: q queries "a b c d" with 0 <= a, c <= 10^18 and 1 <= b, d <= 10^18.
// Print "<", "=" or ">" for a/b against c/d, then the exact product a*c (up to 10^36).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
using i128 = __int128;

string toString(i128 v) {                              // cout and printf cannot print __int128, so do it by hand
    if (v == 0) return "0";
    bool neg = v < 0;
    if (neg) v = -v;
    string s;
    while (v > 0) {
        s += char('0' + (int)(v % 10));
        v /= 10;
    }
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return s;
}

char compareFractions(ll a, ll b, ll c, ll d) {         // a/b against c/d: cross-multiply, both denominators are positive
    i128 left = (i128)a * d, right = (i128)c * b;       // each is at most 10^36, far below 1.7 * 10^38
    return left < right ? '<' : left > right ? '>' : '=';
}

string product(ll a, ll c) { return toString((i128)a * c); }
// [endregion]

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        ll a, b, c, d;
        scanf("%lld %lld %lld %lld", &a, &b, &c, &d);
        printf("%c %s\n", compareFractions(a, b, c, d), product(a, c).c_str());
    }
}
