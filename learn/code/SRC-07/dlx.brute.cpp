#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<int> mask(m);
    for (int& r : mask) {
        int k; cin >> k;
        while (k--) { int c; cin >> c; r |= 1 << (c - 1); }
    }
    long long total = 0;
    for (int pick = 0; pick < (1 << m); pick++) {
        int covered = 0;
        bool ok = true;
        for (int i = 0; i < m; i++)
            if (pick >> i & 1) { ok = ok && !(covered & mask[i]); covered |= mask[i]; }
        total += ok && covered == (1 << n) - 1;
    }
    cout << total << '\n';
}
