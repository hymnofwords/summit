#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> d(n, 0);
    for (;;) {
        bool ok = true;
        for (int i = 1; i < n; ++i) ok = ok && d[i] != d[i - 1];
        if (ok) { for (int x : d) cout << (char)('a' + x); cout << "\n"; }
        int i = n - 1;
        while (i >= 0 && d[i] == k - 1) d[i--] = 0;       // odometer: carry to the left
        if (i < 0) break;
        ++d[i];
    }
}
