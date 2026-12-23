// Brute force: merge any two neighbouring piles on the actual circle, in every possible order.
#include <bits/stdc++.h>
using namespace std;
long long go(const vector<long long>& v) {
    int m = v.size();
    if (m == 1) return 0;
    long long best = LLONG_MAX;
    for (int i = 0; i < m; ++i) {
        if (m == 2 && i == 1) break;                  // two piles are neighbours both ways; one try is enough
        int j = (i + 1) % m;
        long long merged = v[i] + v[j];
        vector<long long> ring;                       // drop pile j, put the merged pile where pile i was
        for (int t = 0; t < m; ++t) {
            if (t == j) continue;
            ring.push_back(t == i ? merged : v[t]);
        }
        best = min(best, merged + go(ring));
    }
    return best;
}
int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << go(a) << "\n";
}
