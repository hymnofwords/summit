#include <bits/stdc++.h>
using namespace std;
// [region snippet]
vector<long long> weightedSquares(const vector<int>& a, const vector<pair<int, int>>& queries) {
    vector<long long> count(*max_element(a.begin(), a.end()) + 1, 0);
    vector<long long> answer(queries.size());
    long long current = 0;      // sum of count * count * value
    auto add = [&](int i) { current += (2 * count[a[i]] + 1) * a[i]; ++count[a[i]]; };
    auto remove = [&](int i) { --count[a[i]]; current -= (2 * count[a[i]] + 1) * a[i]; };
    int q = queries.size(), block = max(1, (int)sqrt((double)a.size()));
    vector<int> order(q);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int i, int j) {
        auto [l1, r1] = queries[i];
        auto [l2, r2] = queries[j];
        if (l1 / block != l2 / block) return l1 < l2;
        return (l1 / block & 1) ? r1 > r2 : r1 < r2;   // snake through the right ends
    });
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
    for (long long x : weightedSquares(a, queries)) cout << x << "\n";
}
