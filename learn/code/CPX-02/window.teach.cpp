// Input: n S, then n non-negative numbers. Output: length of the longest block with sum at most S.
#include <bits/stdc++.h>
using namespace std;
// [region solve]
int longestBlock(const vector<long long>& a, long long S) {
    int best = 0, l = 0;
    long long sum = 0;
    for (int r = 0; r < (int)a.size(); ++r) {
        sum += a[r];
        while (sum > S) sum -= a[l++];             // l only ever moves right
        best = max(best, r - l + 1);
    }
    return best;
}
// [endregion]
int main() {
    int n; long long S;
    cin >> n >> S;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << longestBlock(a, S) << "\n";
}
