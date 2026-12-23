// A binary search that never stops, found by printing its state to cerr.
#include <bits/stdc++.h>
using namespace std;

#define dbg(x) cerr << #x << " = " << (x) << "  "

// first index with a[i] >= t, or n when there is none. This version is wrong.
int firstAtLeastBad(const vector<int>& a, int t) {
    int lo = 0, hi = (int)a.size() - 1;
    int rounds = 0;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        dbg(lo); dbg(mid); dbg(hi); cerr << "\n";
        if (++rounds == 6) { cerr << "(stopped by hand: the loop does not end)\n"; return -1; }
        if (a[mid] < t) lo = mid;                  // the bug is on this line
        else hi = mid;
    }
    return a[lo] >= t ? lo : (int)a.size();
}

int firstAtLeastFixed(const vector<int>& a, int t) {
    int lo = 0, hi = (int)a.size();                // half-open range [lo, hi)
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < t) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int main() {
    int n, t;
    cin >> n >> t;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << "bad search answer: " << firstAtLeastBad(a, t) << "\n";
    cout << "fixed search answer: " << firstAtLeastFixed(a, t) << "\n";
}
