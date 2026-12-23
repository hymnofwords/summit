// SRT-01.04: quick sort, partitioning around a pivot, and quickselect.
#include <bits/stdc++.h>
using namespace std;

// [region partition]
// Rearrange a[lo..hi] so that values smaller than the pivot come first, then the pivot, then the rest.
// Returns the final position of the pivot. The pivot value is a[hi] when the function starts.
int partitionAround(vector<int>& a, int lo, int hi, long long& comparisons) {
    int pivot = a[hi];
    int boundary = lo;                               // a[lo..boundary-1] holds the values smaller than the pivot
    for (int i = lo; i < hi; ++i) {
        ++comparisons;
        if (a[i] < pivot) swap(a[i], a[boundary++]);
    }
    swap(a[boundary], a[hi]);                        // the pivot goes between the two groups
    return boundary;
}
// [endregion]

// [region quicksort]
// Sort a[lo..hi]: partition, then sort the two sides. A random pivot makes a bad split unlikely.
// With `randomPivot` false the last value is the pivot, which is slow on sorted input.
void quickSort(vector<int>& a, int lo, int hi, mt19937& rng, bool randomPivot, long long& comparisons) {
    if (lo >= hi) return;
    if (randomPivot) swap(a[hi], a[lo + (int)(rng() % (hi - lo + 1))]);
    int p = partitionAround(a, lo, hi, comparisons);
    quickSort(a, lo, p - 1, rng, randomPivot, comparisons);
    quickSort(a, p + 1, hi, rng, randomPivot, comparisons);
}
// [endregion]

// [region quickselect]
// The k-th smallest value (k counted from 1) without sorting everything: after a partition we know on which
// side the answer lies, and only that side is searched. About 2n steps on average.
int quickSelect(vector<int> a, int k, mt19937& rng) {
    int lo = 0, hi = (int)a.size() - 1;
    long long unused = 0;
    while (true) {
        swap(a[hi], a[lo + (int)(rng() % (hi - lo + 1))]);
        int p = partitionAround(a, lo, hi, unused);
        if (p == k - 1) return a[p];
        if (p > k - 1) hi = p - 1;
        else lo = p + 1;
    }
}
// [endregion]

int main() {
    mt19937 rng(11);
    vector<int> a = {5, 9, 2, 7, 1, 8, 3, 6};
    cout << "partition 5 9 2 7 1 8 3 6 around the last value (6):\n\n";
    cout << "| i | value | smaller than 6? | row afterwards |\n|---:|---:|:---:|---|\n";
    {
        vector<int> b = a;
        int pivot = b[7], boundary = 0;
        for (int i = 0; i < 7; ++i) {
            bool smaller = b[i] < pivot;
            if (smaller) swap(b[i], b[boundary++]);
            cout << "| " << i << " | " << a[i] << " | " << (smaller ? "yes" : "no") << " |";
            for (int x : b) cout << ' ' << x;
            cout << " |\n";
        }
        swap(b[boundary], b[7]);
        cout << "\nafter the last swap: ";
        for (int x : b) cout << x << ' ';
        cout << "(pivot at position " << boundary << ")\n\n";
        vector<int> c = a;
        long long cc = 0;
        assert(partitionAround(c, 0, 7, cc) == boundary && c == b);
    }

    cout << "| n = 3000, input | pivot rule | comparisons |\n|---|---|---:|\n";
    int n = 3000;
    vector<int> sortedV(n), shuffledV(n);
    iota(sortedV.begin(), sortedV.end(), 1);
    shuffledV = sortedV;
    shuffle(shuffledV.begin(), shuffledV.end(), rng);
    for (auto [name, base] : vector<pair<string, vector<int>>>{{"shuffled", shuffledV}, {"already sorted", sortedV}}) {
        for (bool randomPivot : {false, true}) {
            vector<int> v = base;
            long long c = 0;
            quickSort(v, 0, n - 1, rng, randomPivot, c);
            assert(is_sorted(v.begin(), v.end()));
            cout << "| " << name << " | " << (randomPivot ? "random value" : "last value") << " | " << c << " |\n";
        }
    }
    cout << "\nreference: n log2 n = " << (long long)llround(n * log2((double)n)) << ", n(n-1)/2 = " << (long long)n * (n - 1) / 2 << "\n";

    for (int t = 0; t < 300; ++t) {
        vector<int> v(1 + rng() % 40);
        for (int& x : v) x = rng() % 10;
        int k = 1 + rng() % v.size();
        vector<int> w = v;
        sort(w.begin(), w.end());
        assert(quickSelect(v, k, rng) == w[k - 1]);
        vector<int> u = v;
        long long c = 0;
        quickSort(u, 0, (int)u.size() - 1, rng, true, c);
        assert(u == w);
    }
    vector<int> d = {8, 3, 5, 1, 9, 2, 7};
    cout << "\nsmallest, 3rd smallest and largest of 8 3 5 1 9 2 7 by quickselect: " << quickSelect(d, 1, rng) << " " << quickSelect(d, 3, rng) << " " << quickSelect(d, 7, rng) << "\n";
}
