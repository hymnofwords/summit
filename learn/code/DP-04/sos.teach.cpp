#include <bits/stdc++.h>
using namespace std;
// [region solve]
void sumOverSubsets(vector<long long>& a, int k) {
    for (int bit = 0; bit < k; ++bit)              // one bit at a time
        for (int mask = 0; mask < (1 << k); ++mask)
            if (mask >> bit & 1) a[mask] += a[mask ^ 1 << bit];
}
// [endregion]
int main() {
    int k;
    cin >> k;
    vector<long long> a(1 << k);
    for (auto& v : a) cin >> v;
    sumOverSubsets(a, k);
    for (size_t i = 0; i < a.size(); ++i) cout << a[i] << " \n"[i + 1 == a.size()];
}
