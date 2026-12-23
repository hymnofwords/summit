#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    // [region snippet]
    vector<long long> starts(n), ends(n);
    for (int i = 0; i < n; ++i) scanf("%lld %lld", &starts[i], &ends[i]);
    sort(starts.begin(), starts.end());
    sort(ends.begin(), ends.end());
    while (q--) {
        long long x;
        scanf("%lld", &x);
        int started = upper_bound(starts.begin(), starts.end(), x) - starts.begin();    // intervals with l <= x
        int finished = lower_bound(ends.begin(), ends.end(), x) - ends.begin();         // intervals with r < x
        printf("%d\n", started - finished);
    }
    // [endregion]
}
