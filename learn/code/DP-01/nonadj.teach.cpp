// Best pick with no two neighbours, teaching version.
// Input: n, then n integers (they may be negative). Choose some positions, no two next to each other
// (choosing none is allowed). Output the largest possible sum of the chosen values.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
long long bestPick(const vector<long long>& a) {
    int n = (int)a.size();
    // best[i] = the largest sum we can make using only the first i numbers
    vector<long long> best(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long skip = best[i - 1];                       // leave number i alone
        long long take = a[i - 1] + (i >= 2 ? best[i - 2] : 0);   // take it, so number i - 1 is off limits
        best[i] = max(skip, take);
    }
    return best[n];
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << bestPick(a) << "\n";
}
