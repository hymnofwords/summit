#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// point additions and range sums: a prefix array plus a short list of recent changes
struct Rebuilding {
    vector<long long> a, prefix;
    vector<pair<int, long long>> pending;
    size_t limit;
    Rebuilding(const vector<long long>& values, size_t every) : a(values), prefix(values.size() + 1, 0), limit(every) { rebuild(); }
    void rebuild() {                                 // O(n)
        for (auto [i, d] : pending) a[i] += d;
        pending.clear();
        for (size_t i = 0; i < a.size(); ++i) prefix[i + 1] = prefix[i] + a[i];
    }
    void add(int i, long long d) {
        pending.push_back({i, d});
        if (pending.size() >= limit) rebuild();
    }
    long long sum(int l, int r) const {              // inclusive, O(limit)
        long long result = prefix[r + 1] - prefix[l];
        for (auto [i, d] : pending)
            if (l <= i && i <= r) result += d;
        return result;
    }
};
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    Rebuilding store(a, max(1, (int)sqrt((double)q)));
    while (q--) {
        int type, x;
        long long y;
        cin >> type >> x >> y;
        if (type == 1) store.add(x - 1, y);
        else cout << store.sum(x - 1, y - 1) << "\n";
    }
}
