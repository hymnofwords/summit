#include <bits/stdc++.h>
using namespace std;
// Builds each subset as a vector, then adds it up.
int main() {
    int n;
    long long S;
    cin >> n >> S;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long count = 0;
    for (long long mask = 1; mask < (1LL << n); ++mask) {
        vector<long long> subset;
        for (int i = 0; i < n; ++i) if ((mask >> i) & 1) subset.push_back(a[i]);
        if (accumulate(subset.begin(), subset.end(), 0LL) == S) ++count;
    }
    cout << count << "\n";
}
