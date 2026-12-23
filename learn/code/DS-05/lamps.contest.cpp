// Switch panel, contest version: sort the endpoints and sweep.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    // [region snippet]
    // Each operation is an event at l and an event at r + 1. Between two neighbouring events the parity does not change.
    vector<int> ev;
    for (int i = 0; i < q; ++i) { int l, r; scanf("%d %d", &l, &r); ev.push_back(l); ev.push_back(r + 1); }
    sort(ev.begin(), ev.end());
    long long lit = 0;
    int parity = 0, prev = 1;
    for (int pos : ev) {
        int p = min(pos, n + 1);                     // events past the last lamp do not matter
        if (parity) lit += p - prev;                 // lamps prev .. p-1 have an odd number of covering operations
        prev = p;
        parity ^= 1;                                 // every event flips the parity of what comes after it
    }
    // [endregion]
    printf("%lld\n", lit);
}
