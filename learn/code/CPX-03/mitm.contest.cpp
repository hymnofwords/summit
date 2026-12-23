#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// all sums of subsets of a[from..to)
vector<long long> sums(const vector<long long>& a, int from, int to) {
    vector<long long> s{0};
    for (int i = from; i < to; ++i) {
        size_t k = s.size();
        for (size_t j = 0; j < k; ++j) s.push_back(s[j] + a[i]);
    }
    return s;
}
// largest subset sum that does not exceed limit (items are non-negative)
long long bestUnder(const vector<long long>& a, long long limit) {
    int n = a.size();
    vector<long long> left = sums(a, 0, n / 2), right = sums(a, n / 2, n);
    sort(right.begin(), right.end());
    long long best = 0;
    for (long long x : left) {
        if (x > limit) continue;
        auto it = upper_bound(right.begin(), right.end(), limit - x);   // first y that is too big
        if (it != right.begin()) best = max(best, x + *prev(it));
    }
    return best;
}
// [endregion]
int main() {
    int n;
    long long limit;
    cin >> n >> limit;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << bestUnder(a, limit) << "\n";
}
