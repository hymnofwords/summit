// SRT-01.06: how many comparisons does sorting need? Count them for every possible input order.
#include <bits/stdc++.h>
using namespace std;

// [region min-comparisons]
// Sorting must tell apart n! orders. Each comparison has two outcomes, so k comparisons can tell apart 2^k orders.
// The least k with 2^k >= n! is a floor that no comparison sort can beat in the worst case.
int minComparisons(int n) {
    long long orders = 1;
    for (int i = 2; i <= n; ++i) orders *= i;
    int k = 0;
    while ((1LL << k) < orders) ++k;
    return k;
}
// [endregion]

// [region worst-case-search]
// Run merge sort on every order of 1..n and record the most comparisons it ever needs.
static void mergeCount(vector<int>& a, vector<int>& scratch, int lo, int hi, int& comparisons) {
    if (hi - lo < 2) return;
    int mid = (lo + hi) / 2;
    mergeCount(a, scratch, lo, mid, comparisons);
    mergeCount(a, scratch, mid, hi, comparisons);
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        ++comparisons;
        scratch[k++] = a[j] < a[i] ? a[j++] : a[i++];
    }
    while (i < mid) scratch[k++] = a[i++];
    while (j < hi) scratch[k++] = a[j++];
    copy(scratch.begin() + lo, scratch.begin() + hi, a.begin() + lo);
}

int worstCaseMergeSort(int n) {
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    int worst = 0;
    do {
        vector<int> a = order, scratch(n);
        int comparisons = 0;
        mergeCount(a, scratch, 0, n, comparisons);
        worst = max(worst, comparisons);
    } while (next_permutation(order.begin(), order.end()));
    return worst;
}
// [endregion]

int main() {
    cout << "| n | orders n! | floor: least k with 2^k >= n! | merge sort, worst case over all orders | insertion sort worst case n(n-1)/2 |\n|---:|---:|---:|---:|---:|\n";
    for (int n = 1; n <= 9; ++n) {
        long long f = 1;
        for (int i = 2; i <= n; ++i) f *= i;
        int worst = worstCaseMergeSort(n);
        assert(worst >= minComparisons(n));
        cout << "| " << n << " | " << f << " | " << minComparisons(n) << " | " << worst << " | " << n * (n - 1) / 2 << " |\n";
    }
    cout << "\n| n | least k with 2^k >= n! | n log2 n |\n|---:|---:|---:|\n";
    for (int n : {10, 12, 16, 20}) {
        double bits = 0;
        for (int i = 2; i <= n; ++i) bits += log2((double)i);
        cout << "| " << n << " | " << (int)ceil(bits) << " | " << llround(n * log2((double)n)) << " |\n";
    }
}
