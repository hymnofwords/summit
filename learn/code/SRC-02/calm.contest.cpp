#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    ll D;
    scanf("%d %lld", &n, &D);
    vector<ll> a(n);
    for (ll& x : a) scanf("%lld", &x);
    deque<int> hi, lo;                       // indices, values decreasing / increasing
    int l = 0, longest = 0;
    ll count = 0;
    for (int r = 0; r < n; ++r) {
        while (!hi.empty() && a[hi.back()] <= a[r]) hi.pop_back();
        hi.push_back(r);
        while (!lo.empty() && a[lo.back()] >= a[r]) lo.pop_back();
        lo.push_back(r);
        while (a[hi.front()] - a[lo.front()] > D) {
            ++l;
            if (hi.front() < l) hi.pop_front();
            if (lo.front() < l) lo.pop_front();
        }
        longest = max(longest, r - l + 1);
        count += r - l + 1;
    }
    printf("%d %lld\n", longest, count);
}
