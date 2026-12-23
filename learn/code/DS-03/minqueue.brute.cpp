#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int q;
    scanf("%d", &q);
    deque<ll> d;
    while (q--) {
        int t;
        scanf("%d", &t);
        if (t == 1) { ll x; scanf("%lld", &x); d.push_back(x); }
        else if (t == 2) { if (!d.empty()) d.pop_front(); }
        else printf("%lld\n", d.empty() ? -1 : *min_element(d.begin(), d.end()));
    }
}
