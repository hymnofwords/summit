#include <bits/stdc++.h>
using namespace std;

// Count pairs i < j with a[i] > a[j] while merge sorting a[lo..hi).
long long sortAndCount(vector<long long>& a, vector<long long>& scratch, int lo, int hi) {
    if (hi - lo < 2) return 0;
    int mid = (lo + hi) / 2;
    long long count = sortAndCount(a, scratch, lo, mid) + sortAndCount(a, scratch, mid, hi);
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (a[j] < a[i]) {                          // strictly smaller: it jumps over every value left in the left run
            count += mid - i;
            scratch[k++] = a[j++];
        } else {
            scratch[k++] = a[i++];
        }
    }
    while (i < mid) scratch[k++] = a[i++];
    while (j < hi) scratch[k++] = a[j++];
    copy(scratch.begin() + lo, scratch.begin() + hi, a.begin() + lo);
    return count;
}

int main() {
    int n;
    cin >> n;
    vector<long long> a(n), scratch(n);
    for (auto& x : a) cin >> x;
    cout << sortAndCount(a, scratch, 0, n) << "\n";
}
