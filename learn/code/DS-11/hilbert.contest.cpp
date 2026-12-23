#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// position of point (x, y) along a Hilbert curve filling a 2^bits square
long long hilbert(int x, int y, int bits) {
    long long d = 0;
    for (int s = 1 << (bits - 1); s > 0; s >>= 1) {
        int rx = (x & s) > 0, ry = (y & s) > 0;
        d += 1LL * s * s * ((3 * rx) ^ ry);
        if (!ry) {                                    // rotate the quadrant
            if (rx) x = s - 1 - x, y = s - 1 - y;
            swap(x, y);
        }
        x &= s - 1;
        y &= s - 1;
    }
    return d;
}
vector<long long> distinctHilbert(const vector<int>& a, const vector<pair<int, int>>& queries) {
    vector<int> count(*max_element(a.begin(), a.end()) + 1, 0);
    vector<long long> answer(queries.size());
    long long current = 0;
    auto add = [&](int i) { if (count[a[i]]++ == 0) ++current; };
    auto remove = [&](int i) { if (--count[a[i]] == 0) --current; };
    int q = queries.size();
    vector<long long> key(q);
    for (int i = 0; i < q; ++i) key[i] = hilbert(queries[i].first, queries[i].second, 20);
    vector<int> order(q);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) { return key[i] < key[j]; });
    int left = 0, right = -1;                        // the current window is empty
    for (int id : order) {
        auto [l, r] = queries[id];
        while (left > l) add(--left);
        while (right < r) add(++right);
        while (left < l) remove(left++);
        while (right > r) remove(right--);
        answer[id] = current;
    }
    return answer;
}
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<pair<int, int>> queries(q);
    for (auto& [l, r] : queries) cin >> l >> r, --l, --r;
    for (long long x : distinctHilbert(a, queries)) cout << x << "\n";
}
