// LNG-02.06 Lines between #ifdef LOCAL and #endif exist only when you compile with -DLOCAL.
// [region local]
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        total += x;
#ifdef LOCAL
        cerr << "after " << i + 1 << " numbers: " << total << "\n";
#endif
    }
    cout << total << "\n";
}
// [endregion]
