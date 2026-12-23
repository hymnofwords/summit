#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int q;
    scanf("%d", &q);
    deque<ll> all, cand;                                     // cand keeps values in non-decreasing order; its front is the minimum
    while (q--) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            ll x;
            scanf("%lld", &x);
            all.push_back(x);
            while (!cand.empty() && cand.back() > x) cand.pop_back();
            cand.push_back(x);
        } else if (t == 2) {
            if (all.empty()) continue;
            if (cand.front() == all.front()) cand.pop_front();
            all.pop_front();
        } else {
            printf("%lld\n", all.empty() ? -1 : cand.front());
        }
    }
}
