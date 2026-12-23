// SRT-01.01: bubble sort, inversions, and why swapping neighbours is slow.
#include <bits/stdc++.h>
using namespace std;

// [region bubble]
// Each round walks along the row and swaps any neighbours that are in the wrong order.
// After round k the k largest values sit at the end, so the walk can stop earlier each time.
long long bubbleSort(vector<int>& a, bool show = false) {
    long long swaps = 0;
    int n = a.size();
    for (int round = 0; round < n - 1; ++round) {
        bool swapped = false;
        for (int j = 0; j + 1 < n - round; ++j) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                ++swaps;
                swapped = true;
            }
        }
        if (show) {
            cout << "| " << round + 1 << " |";
            for (int x : a) cout << ' ' << x;
            cout << " | " << swaps << " |\n";
        }
        if (!swapped) break;                         // a round with no swap: the row is sorted
    }
    return swaps;
}
// [endregion]

// [region inversions]
// An inversion is a pair of positions i < j with a[i] > a[j]. Count them the slow, obvious way.
long long countInversions(const vector<int>& a) {
    long long count = 0;
    int n = a.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (a[i] > a[j]) ++count;
    return count;
}
// [endregion]

int main() {
    vector<int> a = {4, 7, 1, 9, 3, 5, 2};
    cout << "start: 4 7 1 9 3 5 2, inversions: " << countInversions(a) << "\n\n";
    cout << "| round | row after the round | swaps so far |\n|---:|---|---:|\n";
    vector<int> b = a;
    long long swaps = bubbleSort(b, true);
    assert(is_sorted(b.begin(), b.end()));
    assert(swaps == countInversions(a));
    cout << "\ntotal swaps: " << swaps << " = the number of inversions\n";

    mt19937 rng(2024);
    for (int t = 0; t < 500; ++t) {
        vector<int> v(rng() % 12);
        for (int& x : v) x = rng() % 6;
        long long inv = countInversions(v);
        assert(bubbleSort(v) == inv);
        assert(is_sorted(v.begin(), v.end()));
    }
    cout << "swaps equal inversions on 500 random small arrays (with repeated values)\n\n";

    cout << "| n | order of the input | swaps | most swaps possible, n(n-1)/2 |\n|---:|---|---:|---:|\n";
    for (int n : {10, 100, 1000}) {
        vector<int> sorted(n), reversed(n), shuffled(n);
        iota(sorted.begin(), sorted.end(), 1);
        reversed.assign(sorted.rbegin(), sorted.rend());
        shuffled = sorted;
        shuffle(shuffled.begin(), shuffled.end(), rng);
        for (auto [name, v] : vector<pair<string, vector<int>>>{{"sorted", sorted}, {"reversed", reversed}, {"shuffled", shuffled}}) {
            long long s = bubbleSort(v);
            cout << "| " << n << " | " << name << " | " << s << " | " << (long long)n * (n - 1) / 2 << " |\n";
        }
    }
}
