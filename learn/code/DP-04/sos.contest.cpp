#include <bits/stdc++.h>
using namespace std;
int main() {
    int k;
    cin >> k;
    vector<long long> a(1 << k);
    for (auto& v : a) cin >> v;
    // [region snippet]
    for (int h = 1; h < (1 << k); h <<= 1)         // the same sums, block by block
        for (int start = 0; start < (1 << k); start += 2 * h)
            for (int i = 0; i < h; ++i) a[start + h + i] += a[start + i];
    // [endregion]
    for (size_t i = 0; i < a.size(); ++i) cout << a[i] << " \n"[i + 1 == a.size()];
}
