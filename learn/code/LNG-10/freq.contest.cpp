#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Counting values in [-LIM, LIM]: shift every value by LIM so the smallest lands in box 0.
const int LIM = 1'000'000;
int cnt[2 * LIM + 2];                  // global: zero-filled, 8 MB
inline int& at(int v) { return cnt[v + LIM]; }   // usage: at(x)++;  at(x) reads the count of x
// [endregion]

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) { int x; cin >> x; at(x)++; }
    int distinct = 0, mode = -LIM;
    ll pairs = 0;
    for (int v = -LIM; v <= LIM; v++) {
        distinct += at(v) > 0;
        if (at(v) > at(mode)) mode = v;
        pairs += at(v) / 2;
    }
    int mex = 0;
    while (at(mex) > 0) mex++;
    cout << distinct << '\n' << mode << ' ' << at(mode) << '\n' << mex << '\n' << pairs << '\n';
    int printed = 0;
    for (int v = -LIM; v <= LIM; v++)
        for (int k = 0; k < at(v); k++) cout << v << (++printed < n ? ' ' : '\n');
}
