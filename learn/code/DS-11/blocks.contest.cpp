#include <bits/stdc++.h>
using namespace std;
// [region snippet]
struct Blocks {
    int n, size;
    vector<long long> a, best;                       // best[b] = minimum of block b
    Blocks(const vector<long long>& values) : n(values.size()), size(max(1, (int)sqrt((double)n))), a(values), best((n + size - 1) / size, LLONG_MAX) {
        for (int i = 0; i < n; ++i) best[i / size] = min(best[i / size], a[i]);
    }
    void set(int i, long long v) {                   // O(size)
        a[i] = v;
        int b = i / size;
        best[b] = LLONG_MAX;
        for (int j = b * size; j < min(n, (b + 1) * size); ++j) best[b] = min(best[b], a[j]);
    }
    long long minimum(int l, int r) const {          // inclusive, O(size + n / size)
        long long result = LLONG_MAX;
        for (int i = l; i <= r;) {
            if (i % size == 0 && i + size - 1 <= r) result = min(result, best[i / size]), i += size;
            else result = min(result, a[i]), ++i;
        }
        return result;
    }
};
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    Blocks blocks(a);
    while (q--) {
        int type, x;
        long long y;
        cin >> type >> x >> y;
        if (type == 1) blocks.set(x - 1, y);
        else cout << blocks.minimum(x - 1, y - 1) << "\n";
    }
}
