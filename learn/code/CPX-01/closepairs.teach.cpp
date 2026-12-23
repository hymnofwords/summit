#include <bits/stdc++.h>
using namespace std;

// After sorting, the numbers within d of a[left] are a contiguous block that starts right after it.
// The right end of that block only moves forward as left moves forward, so the whole scan is O(n).
long long closePairs(vector<long long> a, long long d) {
    sort(a.begin(), a.end());
    long long pairs = 0;
    size_t right = 0;                                    // a[right] is the first number too far from a[left]
    for (size_t left = 0; left < a.size(); ++left) {
        if (right < left + 1) right = left + 1;
        while (right < a.size() && a[right] - a[left] <= d) ++right;
        pairs += (long long)(right - left - 1);          // the numbers a[left+1 .. right-1]
    }
    return pairs;
}

int main() {
    long long n, d;
    cin >> n >> d;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << closePairs(a, d) << "\n";
}
