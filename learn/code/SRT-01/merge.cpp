// SRT-01.03: merge sort, merging two sorted halves, and counting inversions on the way.
#include <bits/stdc++.h>
using namespace std;

// [region merge]
// Combine two sorted runs a[lo..mid) and a[mid..hi) into one sorted run, using a scratch vector.
// On equal values the left run goes first, so equal values keep their order: the sort is stable.
void mergeRuns(vector<int>& a, vector<int>& scratch, int lo, int mid, int hi, long long& comparisons) {
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        ++comparisons;
        if (a[j] < a[i]) scratch[k++] = a[j++];      // take from the right only if strictly smaller
        else scratch[k++] = a[i++];
    }
    while (i < mid) scratch[k++] = a[i++];
    while (j < hi) scratch[k++] = a[j++];
    copy(scratch.begin() + lo, scratch.begin() + hi, a.begin() + lo);
}

void mergeSort(vector<int>& a, vector<int>& scratch, int lo, int hi, long long& comparisons) {
    if (hi - lo < 2) return;                         // zero or one value: already sorted
    int mid = (lo + hi) / 2;
    mergeSort(a, scratch, lo, mid, comparisons);
    mergeSort(a, scratch, mid, hi, comparisons);
    mergeRuns(a, scratch, lo, mid, hi, comparisons);
}
// [endregion]

// [region merge-inversions]
// Same shape, but count the inversions that cross the middle. When a value from the right run is taken
// before the remaining left values, it is smaller than every one of them: that is (mid - i) inversions.
long long sortAndCount(vector<int>& a, vector<int>& scratch, int lo, int hi) {
    if (hi - lo < 2) return 0;
    int mid = (lo + hi) / 2;
    long long count = sortAndCount(a, scratch, lo, mid) + sortAndCount(a, scratch, mid, hi);
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (a[j] < a[i]) { count += mid - i; scratch[k++] = a[j++]; }
        else scratch[k++] = a[i++];
    }
    while (i < mid) scratch[k++] = a[i++];
    while (j < hi) scratch[k++] = a[j++];
    copy(scratch.begin() + lo, scratch.begin() + hi, a.begin() + lo);
    return count;
}
// [endregion]

static void showLevels(vector<int> a, int lo, int hi, int depth, vector<string>& lines) {
    if (hi - lo < 1) return;
    string s(depth * 2, ' ');
    s += "[";
    for (int i = lo; i < hi; ++i) s += (i > lo ? " " : "") + to_string(a[i]);
    lines.push_back(s + "]");
    if (hi - lo < 2) return;
    int mid = (lo + hi) / 2;
    showLevels(a, lo, mid, depth + 1, lines);
    showLevels(a, mid, hi, depth + 1, lines);
}

int main() {
    vector<int> a = {6, 2, 8, 1, 7, 3, 5, 4};
    cout << "splitting 6 2 8 1 7 3 5 4:\n\n";
    vector<string> lines;
    showLevels(a, 0, (int)a.size(), 0, lines);
    for (auto& l : lines) cout << "    " << l << "\n";
    vector<int> scratch(a.size());
    long long cmp = 0;
    vector<int> b = a;
    mergeSort(b, scratch, 0, (int)b.size(), cmp);
    cout << "\nsorted: ";
    for (int x : b) cout << x << ' ';
    cout << "after " << cmp << " comparisons\n\n";
    assert(is_sorted(b.begin(), b.end()));

    cout << "| n | comparisons | n * log2(n) |\n|---:|---:|---:|\n";
    mt19937 rng(5);
    for (int n : {8, 64, 1024, 100000}) {
        vector<int> v(n);
        iota(v.begin(), v.end(), 0);
        shuffle(v.begin(), v.end(), rng);
        vector<int> sc(n);
        long long c = 0;
        mergeSort(v, sc, 0, n, c);
        assert(is_sorted(v.begin(), v.end()));
        cout << "| " << n << " | " << c << " | " << (long long)llround(n * log2((double)n)) << " |\n";
    }

    for (int t = 0; t < 500; ++t) {
        vector<int> v(rng() % 30);
        for (int& x : v) x = rng() % 8;
        long long slow = 0;
        for (size_t i = 0; i < v.size(); ++i)
            for (size_t j = i + 1; j < v.size(); ++j) slow += v[i] > v[j];
        vector<int> sc(v.size());
        vector<int> w = v;
        assert(sortAndCount(w, sc, 0, (int)w.size()) == slow);
        assert(is_sorted(w.begin(), w.end()));
    }
    vector<int> c = {4, 7, 1, 9, 3, 5, 2};
    vector<int> sc(c.size());
    long long inv = sortAndCount(c, sc, 0, (int)c.size());
    cout << "\ninversions of 4 7 1 9 3 5 2 counted by merging: " << inv << " (checked against the double loop on 500 random arrays)\n";
    assert(inv == 12);
}
