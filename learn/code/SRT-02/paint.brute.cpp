#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<int> l(n), r(n);
    set<int> ends;
    for (int i = 0; i < n; ++i) { scanf("%d %d", &l[i], &r[i]); ends.insert(l[i]); ends.insert(r[i]); }
    vector<int> xs(ends.begin(), ends.end());
    ll one = 0, two = 0;
    for (size_t i = 0; i + 1 < xs.size(); ++i) {              // for every stretch between neighbouring ends, scan all segments
        int c = 0;
        for (int j = 0; j < n; ++j) c += l[j] <= xs[i] && xs[i + 1] <= r[j];
        if (c >= 1) one += xs[i + 1] - xs[i];
        if (c >= 2) two += xs[i + 1] - xs[i];
    }
    printf("%lld %lld\n", one, two);
}
