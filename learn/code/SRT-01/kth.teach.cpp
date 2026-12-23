#include <bits/stdc++.h>
using namespace std;

// Partition a[lo..hi] around the value at `pivotIndex`; return the pivot's final place.
int partitionAround(vector<long long>& a, int lo, int hi, int pivotIndex) {
    swap(a[pivotIndex], a[hi]);
    long long pivot = a[hi];
    int boundary = lo;
    for (int i = lo; i < hi; ++i)
        if (a[i] < pivot) swap(a[i], a[boundary++]);
    swap(a[boundary], a[hi]);
    return boundary;
}

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    mt19937 rng(12345);
    int lo = 0, hi = n - 1;
    while (true) {
        int p = partitionAround(a, lo, hi, lo + (int)(rng() % (hi - lo + 1)));
        if (p == k - 1) { cout << a[p] << "\n"; return 0; }
        if (p > k - 1) hi = p - 1;
        else lo = p + 1;
    }
}
