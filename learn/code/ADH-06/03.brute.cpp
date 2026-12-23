#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<pair<long long, long long>> a(n);
    for (auto& [w, s] : a) cin >> w >> s;
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    long long best = LLONG_MAX;
    do {
        long long above = 0, worst = LLONG_MIN;
        for (int i : p) worst = max(worst, above - a[i].second), above += a[i].first;
        best = min(best, worst);
    } while (next_permutation(p.begin(), p.end()));
    cout << best << '\n';
}
