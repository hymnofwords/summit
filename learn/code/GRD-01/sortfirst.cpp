// GRD-01.01: sort first, then answer by looking at neighbours.
#include <bits/stdc++.h>
using namespace std;

// [region adjacent-duplicates]
// Equal values end up next to each other after sorting, so "is any value repeated?" is one scan.
// Compare with checking every pair: n(n-1)/2 steps.
bool hasDuplicate(vector<int> a) {
    sort(a.begin(), a.end());
    for (size_t i = 1; i < a.size(); ++i)
        if (a[i] == a[i - 1]) return true;
    return false;
}
// [endregion]

// [region closest-pair]
// The two values closest to each other must be neighbours in sorted order: if something sat between them,
// it would be closer to both. So only n - 1 differences need checking.
int smallestGap(vector<int> a) {
    sort(a.begin(), a.end());
    int best = INT_MAX;
    for (size_t i = 1; i < a.size(); ++i) best = min(best, a[i] - a[i - 1]);
    return best;
}
// [endregion]

// [region merge-ranges]
// Merge overlapping time ranges [start, end]. Sorted by start, a range either overlaps the current block
// (extend its end) or begins after it (close the block and open a new one).
vector<pair<int, int>> mergeRanges(vector<pair<int, int>> ranges) {
    sort(ranges.begin(), ranges.end());
    vector<pair<int, int>> merged;
    for (auto [start, end] : ranges) {
        if (!merged.empty() && start <= merged.back().second) merged.back().second = max(merged.back().second, end);
        else merged.push_back({start, end});
    }
    return merged;
}
// [endregion]

int main() {
    vector<int> a = {41, 8, 19, 8, 30, 52};
    vector<int> sorted = a;
    sort(sorted.begin(), sorted.end());
    cout << "values 41 8 19 8 30 52, sorted:";
    for (int x : sorted) cout << ' ' << x;
    cout << "\n\n| neighbours | difference | equal? |\n|---|---:|:---:|\n";
    for (size_t i = 1; i < sorted.size(); ++i)
        cout << "| " << sorted[i - 1] << ", " << sorted[i] << " | " << sorted[i] - sorted[i - 1] << " | " << (sorted[i] == sorted[i - 1] ? "yes" : "no") << " |\n";
    assert(hasDuplicate(a));
    assert(smallestGap(a) == 0);
    assert(!hasDuplicate({3, 9, 1, 7}));
    assert(smallestGap({3, 9, 1, 7}) == 2);

    mt19937 rng(8);
    for (int t = 0; t < 500; ++t) {
        vector<int> v(1 + rng() % 12);
        for (int& x : v) x = rng() % 40;
        bool dup = false;
        int gap = INT_MAX;
        if (v.size() == 1) gap = INT_MAX;
        for (size_t i = 0; i < v.size(); ++i)
            for (size_t j = i + 1; j < v.size(); ++j) {
                dup |= v[i] == v[j];
                gap = min(gap, abs(v[i] - v[j]));
            }
        assert(hasDuplicate(v) == dup);
        assert(smallestGap(v) == gap);
    }
    cout << "\nboth checks agree with the all-pairs version on 500 random arrays\n\n";

    vector<pair<int, int>> shifts = {{9, 12}, {1, 4}, {3, 6}, {11, 15}, {20, 22}, {5, 5}};
    cout << "time ranges (start, end): (9,12) (1,4) (3,6) (11,15) (20,22) (5,5)\n\n| after sorting by start | block so far |\n|---|---|\n";
    vector<pair<int, int>> sortedShifts = shifts;
    sort(sortedShifts.begin(), sortedShifts.end());
    vector<pair<int, int>> merged;
    for (auto [start, end] : sortedShifts) {
        if (!merged.empty() && start <= merged.back().second) merged.back().second = max(merged.back().second, end);
        else merged.push_back({start, end});
        cout << "| (" << start << "," << end << ") |";
        for (auto [s, e] : merged) cout << " [" << s << "," << e << "]";
        cout << " |\n";
    }
    assert(mergeRanges(shifts) == merged);
    cout << "\nmerged ranges: " << merged.size() << "\n\n";

    cout << "| n | pairs checked without sorting | neighbours checked after sorting |\n|---:|---:|---:|\n";
    for (long long n : {1000, 100000, 1000000}) cout << "| " << n << " | " << n * (n - 1) / 2 << " | " << n - 1 << " |\n";
}
