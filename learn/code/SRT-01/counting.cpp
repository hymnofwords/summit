// SRT-01.05: counting sort and radix sort. No comparisons between values at all.
#include <bits/stdc++.h>
using namespace std;

// [region counting-sort]
// Sort whole numbers in 0..maxValue by counting how many times each value occurs, then writing them out in order.
vector<int> countingSort(const vector<int>& a, int maxValue) {
    vector<int> count(maxValue + 1, 0);
    for (int x : a) ++count[x];
    vector<int> result;
    result.reserve(a.size());
    for (int value = 0; value <= maxValue; ++value)
        result.insert(result.end(), count[value], value);        // `count[value]` copies of `value`
    return result;
}
// [endregion]

// [region counting-stable]
// Sort records by a small key, keeping the input order among equal keys (a stable sort).
// `start[key]` is the first output position for that key; each record takes the next free place.
struct Record { int key; int id; };

vector<Record> countingSortStable(const vector<Record>& records, int maxKey) {
    vector<int> start(maxKey + 2, 0);
    for (const Record& r : records) ++start[r.key + 1];
    for (int key = 0; key <= maxKey; ++key) start[key + 1] += start[key];      // prefix sums: where each key starts
    vector<Record> result(records.size());
    for (const Record& r : records) result[start[r.key]++] = r;                // in input order, so ties keep their order
    return result;
}
// [endregion]

// [region radix-sort]
// Radix sort: sort by the last digit, then the next digit, and so on, each pass stable. Numbers below 10^digits.
void radixSort(vector<int>& a, int digits, bool show = false) {
    int divisor = 1;
    for (int pass = 0; pass < digits; ++pass, divisor *= 10) {
        vector<Record> records;
        for (int x : a) records.push_back({x / divisor % 10, x});             // key = the current digit
        records = countingSortStable(records, 9);
        for (size_t i = 0; i < a.size(); ++i) a[i] = records[i].id;
        if (show) {
            cout << "| " << pass + 1 << " | digit worth " << divisor << " |";
            for (int x : a) cout << ' ' << x;
            cout << " |\n";
        }
    }
}
// [endregion]

int main() {
    vector<int> a = {3, 1, 4, 1, 5, 2, 6, 2, 5, 3, 5};
    cout << "values 3 1 4 1 5 2 6 2 5 3 5 (all in 0..6)\n\n| value | how many |\n|---:|---:|\n";
    vector<int> c(7, 0);
    for (int x : a) ++c[x];
    for (int v = 0; v <= 6; ++v) cout << "| " << v << " | " << c[v] << " |\n";
    vector<int> s = countingSort(a, 6);
    cout << "\nsorted: ";
    for (int x : s) cout << x << ' ';
    cout << "\n\n";
    assert(is_sorted(s.begin(), s.end()) && s.size() == a.size());

    vector<Record> recs = {{2, 1}, {0, 2}, {2, 3}, {1, 4}, {0, 5}, {2, 6}, {1, 7}};
    cout << "records (key, id): (2,1) (0,2) (2,3) (1,4) (0,5) (2,6) (1,7)\n\n| key | first output place |\n|---:|---:|\n";
    vector<int> start(5, 0);
    for (auto& r : recs) ++start[r.key + 1];
    for (int k = 0; k < 3; ++k) start[k + 1] += start[k];
    for (int k = 0; k < 3; ++k) cout << "| " << k << " | " << start[k] << " |\n";
    vector<Record> sorted = countingSortStable(recs, 2);
    cout << "\nstable result (key, id):";
    for (auto& r : sorted) cout << " (" << r.key << "," << r.id << ")";
    cout << "\n\n";
    vector<Record> expected = recs;
    stable_sort(expected.begin(), expected.end(), [](const Record& x, const Record& y) { return x.key < y.key; });
    for (size_t i = 0; i < recs.size(); ++i) assert(sorted[i].key == expected[i].key && sorted[i].id == expected[i].id);

    vector<int> numbers = {507, 38, 214, 9, 382, 77, 450, 123};
    cout << "radix sort of 507 38 214 9 382 77 450 123, one digit at a time:\n\n| pass | sorting by | row after the pass |\n|---:|---|---|\n";
    radixSort(numbers, 3, true);
    assert(is_sorted(numbers.begin(), numbers.end()));

    mt19937 rng(9);
    for (int t = 0; t < 300; ++t) {
        vector<int> v(rng() % 40);
        for (int& x : v) x = rng() % 1000;
        vector<int> w = v;
        radixSort(v, 3);
        sort(w.begin(), w.end());
        assert(v == w);
        vector<int> u(v.size());
        for (int& x : u) x = rng() % 20;
        vector<int> z = countingSort(u, 19);
        sort(u.begin(), u.end());
        assert(z == u);
    }
    cout << "\nchecked against std::sort on 300 random arrays\n\n";

    cout << "| n | largest value | counting sort steps (n + max) | n log2 n |\n|---:|---:|---:|---:|\n";
    for (auto [n, mx] : vector<pair<long long, long long>>{{1000000, 100}, {1000000, 1000000}, {1000, 1000000000}})
        cout << "| " << n << " | " << mx << " | " << n + mx << " | " << llround(n * log2((double)n)) << " |\n";
}
