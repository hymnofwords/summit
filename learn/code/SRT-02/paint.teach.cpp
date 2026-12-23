// paint: n segments [l, r) on a line with coordinates up to 10^9. Print two numbers: the total length covered by at least one segment,
// and the total length covered by at least two segments.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region solve]
// Compression: only the segment ends matter, so keep them sorted and unique. Between two neighbouring ends the cover count never changes.
pair<ll, ll> covered(const vector<pair<int, int>>& seg) {
    vector<int> xs;
    for (auto [l, r] : seg) { xs.push_back(l); xs.push_back(r); }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int m = (int)xs.size();
    vector<int> diff(m + 1, 0);                               // difference array over the compressed places
    for (auto [l, r] : seg) {
        int a = lower_bound(xs.begin(), xs.end(), l) - xs.begin();
        int b = lower_bound(xs.begin(), xs.end(), r) - xs.begin();
        ++diff[a];
        --diff[b];
    }
    ll one = 0, two = 0;
    int cover = 0;
    for (int i = 0; i + 1 < m; ++i) {
        cover += diff[i];                                    // cover count on the stretch [xs[i], xs[i + 1])
        ll len = xs[i + 1] - xs[i];
        if (cover >= 1) one += len;
        if (cover >= 2) two += len;
    }
    return {one, two};
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<pair<int, int>> seg(n);
    for (auto& [l, r] : seg) scanf("%d %d", &l, &r);
    auto [one, two] = covered(seg);
    printf("%lld %lld\n", one, two);
}
