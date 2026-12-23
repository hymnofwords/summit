#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// a fair summary of repeated timings: the smallest and the median
pair<long long, long long> summarise(vector<long long> t) {
    sort(t.begin(), t.end());
    return {t.front(), t[(t.size() - 1) / 2]};
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<long long> t(n);
    for (auto& x : t) cin >> x;
    auto [best, middle] = summarise(t);
    cout << best << " " << middle << "\n";
}
