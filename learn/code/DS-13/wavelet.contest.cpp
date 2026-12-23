#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// the values are split bit by bit; each level remembers how many of the first i values went left
struct Wavelet {
    static const int BITS = 30;                        // values from 0 to 2^30 - 1
    vector<vector<int>> zeros;                         // zeros[bit][i]
    explicit Wavelet(vector<int> a) : zeros(BITS, vector<int>(a.size() + 1, 0)) {
        for (int bit = BITS - 1; bit >= 0; --bit) {
            for (size_t i = 0; i < a.size(); ++i) zeros[bit][i + 1] = zeros[bit][i] + !(a[i] >> bit & 1);
            stable_partition(a.begin(), a.end(), [bit](int x) { return !(x >> bit & 1); });
        }
    }
    int kth(int l, int r, int k) const {              // half-open [l, r), k from 1
        int value = 0;
        for (int bit = BITS - 1; bit >= 0; --bit) {
            int zl = zeros[bit][l], zr = zeros[bit][r], total = zeros[bit].back();
            if (k <= zr - zl) l = zl, r = zr;
            else {
                k -= zr - zl;
                l = total + (l - zl);
                r = total + (r - zr);
                value |= 1 << bit;
            }
        }
        return value;
    }
};
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    Wavelet w(a);
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        cout << w.kth(l - 1, r, k) << "\n";
    }
}
