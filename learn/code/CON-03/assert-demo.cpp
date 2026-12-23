#line 1 "assert-demo.cpp"   // keeps the file name in the message short and the same on every machine
// assert states what must be true. A search on an unsorted array is caught on the first call.
#include <bits/stdc++.h>
using namespace std;

// [region assert-search]
int firstAtLeast(const vector<int>& a, int t) {
    assert(is_sorted(a.begin(), a.end()));          // precondition: the caller sorted it
    int lo = 0, hi = (int)a.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < t) lo = mid + 1;
        else hi = mid;
    }
    assert(lo == (int)a.size() || a[lo] >= t);      // postcondition: what we found is big enough
    assert(lo == 0 || a[lo - 1] < t);               // and nothing before it is
    return lo;
}
// [endregion]

int main() {
    int n, t;
    cin >> n >> t;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << "first index with value at least " << t << ": " << firstAtLeast(a, t) << "\n";
}
