// Reference: answer every question by scanning the whole array.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> a(n); for (auto& v : a) cin >> v;
    int q; cin >> q;
    while (q--) {
        long long x; cin >> x;
        int lower = n, upper = n, count = 0, last = -1;
        for (int i = n - 1; i >= 0; i--) { if (a[i] >= x) lower = i; if (a[i] > x) upper = i; }
        for (int i = 0; i < n; i++) { if (a[i] == x) count++; if (a[i] <= x) last = i; }
        cout << lower << ' ' << upper << ' ' << count << ' ' << (count > 0 ? 1 : 0) << ' ' << last << ' ';
        if (n == 0) { cout << "none\n"; continue; }
        long long best = a[0];
        for (int i = 0; i < n; i++) {
            long long d = llabs(a[i] - x), bd = llabs(best - x);
            if (d < bd || (d == bd && a[i] < best)) best = a[i];
        }
        cout << best << '\n';
    }
}
