#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    long long n, k; cin >> n >> k;
    vector<long long> r(n);
    for (auto& x : r) { cin >> x; x %= k; }
    sort(r.begin(), r.end());
    long long pairs = 0;
    for (size_t i = 0; i < r.size();) {
        size_t j = i;
        while (j < r.size() && r[j] == r[i]) ++j;
        long long c = (long long)(j - i), v = r[i], w = (k - v) % k;
        if (v == w) pairs += c * (c - 1) / 2;            // v + v is a multiple of k
        else if (v < w) pairs += c * (long long)(upper_bound(r.begin(), r.end(), w) - lower_bound(r.begin(), r.end(), w));
        i = j;
    }
    cout << pairs << "\n";
}
