#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    int best = -1;
    vector<int> x(n - 1, 0);
    function<void(int, int)> go = [&](int i, int sum) {
        if (i == n - 1) {
            int h0 = a[0] + (n > 1 ? x[0] : 0);
            for (int k = 1; k < n; ++k)
                if (a[k] + x[k - 1] + (k < n - 1 ? x[k] : 0) != h0) return;
            if (best < 0 || sum < best) best = sum;
            return;
        }
        for (int v = 0; v <= 14; ++v) x[i] = v, go(i + 1, sum + v);
    };
    go(0, 0);
    cout << best << "\n";
}
