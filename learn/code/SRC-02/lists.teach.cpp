// lists: two sorted lists a (n values) and b (m values), duplicates allowed.
// Print: how many distinct values occur in either list, how many in both, the smallest |a_i - b_j|, and the
// number of pairs (i, j) with a_i < b_j.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<ll> a(n), b(m);
    for (ll& x : a) scanf("%lld", &x);
    for (ll& x : b) scanf("%lld", &x);
    int i = 0, j = 0;
    ll either = 0, both = 0, gap = LLONG_MAX;
    while (i < n || j < m) {
        ll x = (j == m || (i < n && a[i] < b[j])) ? a[i] : b[j];
        bool inA = false, inB = false;
        while (i < n && a[i] == x) { inA = true; ++i; }
        while (j < m && b[j] == x) { inB = true; ++j; }
        ++either;
        if (inA && inB) ++both;
    }
    i = j = 0;
    while (i < n && j < m) {
        gap = min(gap, llabs(a[i] - b[j]));
        if (a[i] < b[j]) ++i; else ++j;
    }
    ll less = 0;
    i = 0;
    for (int q = 0; q < m; ++q) {
        while (i < n && a[i] < b[q]) ++i;
        less += i;
    }
    printf("%lld %lld %lld %lld\n", either, both, gap, less);
}
