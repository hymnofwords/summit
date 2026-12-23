// Four lists, contest version: both pair-sum lists are sorted and swept from opposite ends.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n;
    scanf("%d", &n);
    vector<ll> A(n), B(n), C(n), D(n);
    for (auto* v : {&A, &B, &C, &D}) for (ll& x : *v) scanf("%lld", &x);
    // [region snippet]
    vector<ll> ab, cd;
    for (ll a : A) for (ll b : B) ab.push_back(a + b);
    for (ll c : C) for (ll d : D) cd.push_back(c + d);
    sort(ab.begin(), ab.end());
    sort(cd.begin(), cd.end());
    ll total = 0;
    size_t i = 0, j = cd.size();                         // i walks ab upwards, j walks cd downwards
    while (i < ab.size() && j > 0) {
        ll s = ab[i] + cd[j - 1];
        if (s < 0) ++i;
        else if (s > 0) --j;
        else {                                          // a run of equal values on each side: multiply the run lengths
            size_t i2 = i, j2 = j;
            while (i2 < ab.size() && ab[i2] == ab[i]) ++i2;
            while (j2 > 0 && cd[j2 - 1] == cd[j - 1]) --j2;
            total += (ll)(i2 - i) * (ll)(j - j2);
            i = i2; j = j2;
        }
    }
    // [endregion]
    printf("%lld\n", total);
}
