#include <bits/stdc++.h>
using namespace std;

// Smallest difference between two of the numbers: after sorting, the closest pair sit next to each other.
long long smallestGap(vector<long long> a) {
    sort(a.begin(), a.end());
    long long best = LLONG_MAX;
    for (size_t i = 1; i < a.size(); ++i) best = min(best, a[i] - a[i - 1]);
    return best;
}

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << smallestGap(a) << "\n";
}
