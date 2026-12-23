// SRT-01.02: insertion sort. Slide each value left into the sorted part.
#include <bits/stdc++.h>
using namespace std;

// [region insertion]
// The part a[0 .. i-1] is already sorted. Take a[i], shift larger values one place right, drop it in the gap.
// `shifts` counts the moves; each shift removes exactly one inversion.
long long insertionSort(vector<int>& a) {
    long long shifts = 0;
    for (int i = 1; i < (int)a.size(); ++i) {
        int value = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > value) {             // strictly greater: equal values keep their order
            a[j + 1] = a[j];
            --j;
            ++shifts;
        }
        a[j + 1] = value;
    }
    return shifts;
}
// [endregion]

// [region insert-into-sorted]
// The same idea in one line: put a new value into an already sorted vector, in order.
void insertSorted(vector<int>& sortedValues, int value) {
    auto place = upper_bound(sortedValues.begin(), sortedValues.end(), value);    // after any equal values
    sortedValues.insert(place, value);
}
// [endregion]

static long long inversionsOf(const vector<int>& a) {
    long long c = 0;
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = i + 1; j < a.size(); ++j) c += a[i] > a[j];
    return c;
}

int main() {
    vector<int> cards = {7, 3, 9, 4, 8, 2};
    cout << "| step | row after inserting the value (the sorted part ends at the semicolon) | shifts so far |\n|---:|---|---:|\n";
    {
        vector<int> a = cards;
        long long shifts = 0;
        for (int i = 1; i < (int)a.size(); ++i) {
            int value = a[i], j = i - 1;
            while (j >= 0 && a[j] > value) { a[j + 1] = a[j]; --j; ++shifts; }
            a[j + 1] = value;
            cout << "| " << i << " |";
            for (int k = 0; k < (int)a.size(); ++k) cout << (k == i + 1 ? " ; " : " ") << a[k];
            cout << " | " << shifts << " |\n";
        }
    }
    {
        vector<int> a = cards;
        assert(insertionSort(a) == inversionsOf(cards));
        assert(is_sorted(a.begin(), a.end()));
    }
    mt19937 rng(77);
    for (int t = 0; t < 500; ++t) {
        vector<int> v(rng() % 12);
        for (int& x : v) x = rng() % 5;
        long long inv = inversionsOf(v);
        vector<int> w = v;
        assert(insertionSort(w) == inv);
        assert(is_sorted(w.begin(), w.end()));
        vector<int> s;
        for (int x : v) insertSorted(s, x);
        assert(s == w);
    }
    cout << "\nshifts equal inversions on 500 random arrays; inserting one by one into a sorted vector gives the same row\n\n";

    cout << "| n = 2000, the input is | shifts | compared with n(n-1)/2 = 1999000 |\n|---|---:|---:|\n";
    int n = 2000;
    vector<int> base(n);
    iota(base.begin(), base.end(), 1);
    auto row = [&](const string& name, vector<int> v) {
        long long s = insertionSort(v);
        cout << "| " << name << " | " << s << " | " << fixed << setprecision(1) << 100.0 * s / (n * (n - 1) / 2) << "% |\n";
    };
    row("already sorted", base);
    vector<int> few = base;
    for (int k = 0; k < 20; ++k) swap(few[rng() % (n - 1)], few[(rng() % (n - 1)) + 1]);
    row("sorted, then 20 random swaps", few);
    vector<int> shuffled = base;
    shuffle(shuffled.begin(), shuffled.end(), rng);
    row("shuffled", shuffled);
    row("reversed", vector<int>(base.rbegin(), base.rend()));
}
