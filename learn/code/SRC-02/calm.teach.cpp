// calm: n readings and a limit D. A stretch is calm if (largest - smallest) <= D.
// Print the length of the longest calm stretch and how many calm stretches there are.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    ll D;
    scanf("%d %lld", &n, &D);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    multiset<ll> w;
    int l = 0, longest = 0;
    ll count = 0;
    for (int r = 0; r < n; ++r) {
        w.insert(a[r]);
        while (*w.rbegin() - *w.begin() > D) w.erase(w.find(a[l++]));
        longest = max(longest, r - l + 1);
        count += r - l + 1;
    }
    printf("%d %lld\n", longest, count);
}
