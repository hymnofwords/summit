// SRT-01.08: partitioning. Split values into groups in one pass; three groups need three pointers.
#include <bits/stdc++.h>
using namespace std;

// [region dutch-flag]
// Sort a row of 0s, 1s and 2s in one pass. Invariant: a[0..low) are 0, a[low..mid) are 1,
// a[mid..high] is unknown, a[high+1..) are 2.
void dutchFlag(vector<int>& a) {
    int low = 0, mid = 0, high = (int)a.size() - 1;
    while (mid <= high) {
        if (a[mid] == 0) swap(a[low++], a[mid++]);
        else if (a[mid] == 1) ++mid;
        else swap(a[mid], a[high--]);                // the value swapped in is unknown, so mid stays
    }
}
// [endregion]

// [region partition-by-test]
// Two groups: everything that passes a test first. std::partition does it in one pass (not stable);
// stable_partition keeps the order inside each group.
int moveEvensFirst(vector<int>& a) {
    auto firstOdd = stable_partition(a.begin(), a.end(), [](int x) { return x % 2 == 0; });
    return int(firstOdd - a.begin());               // how many evens
}
// [endregion]

// [region three-way-quicksort]
// Quick sort with a three-way split: smaller, equal, larger. The equal group is finished at once,
// so a row with many equal values no longer makes the recursion slow.
void quickSort3(vector<int>& a, int lo, int hi, mt19937& rng, long long& comparisons) {
    if (lo >= hi) return;
    int pivot = a[lo + (int)(rng() % (hi - lo + 1))];
    int low = lo, mid = lo, high = hi;
    while (mid <= high) {
        ++comparisons;
        if (a[mid] < pivot) swap(a[low++], a[mid++]);
        else if (a[mid] > pivot) swap(a[mid], a[high--]);
        else ++mid;
    }
    quickSort3(a, lo, low - 1, rng, comparisons);
    quickSort3(a, high + 1, hi, rng, comparisons);
}
// [endregion]

static void twoWay(vector<int>& a, int lo, int hi, long long& comparisons) {
    if (lo >= hi) return;
    int pivot = a[hi], boundary = lo;
    for (int i = lo; i < hi; ++i) {
        ++comparisons;
        if (a[i] < pivot) swap(a[i], a[boundary++]);
    }
    swap(a[boundary], a[hi]);
    twoWay(a, lo, boundary - 1, comparisons);
    twoWay(a, boundary + 1, hi, comparisons);
}

int main() {
    vector<int> a = {2, 0, 1, 2, 1, 0, 0, 2, 1};
    cout << "| step | low | mid | high | a[mid] | row |\n|---:|---:|---:|---:|---:|---|\n";
    {
        vector<int> b = a;
        int low = 0, mid = 0, high = (int)b.size() - 1, step = 0;
        while (mid <= high) {
            int value = b[mid];
            ++step;
            cout << "| " << step << " | " << low << " | " << mid << " | " << high << " | " << value << " |";
            for (int x : b) cout << ' ' << x;
            cout << " |\n";
            if (b[mid] == 0) swap(b[low++], b[mid++]);
            else if (b[mid] == 1) ++mid;
            else swap(b[mid], b[high--]);
        }
        cout << "\nfinal row:";
        for (int x : b) cout << ' ' << x;
        cout << "\n\n";
    }
    mt19937 rng(3);
    for (int t = 0; t < 500; ++t) {
        vector<int> v(rng() % 30);
        for (int& x : v) x = rng() % 3;
        vector<int> w = v;
        dutchFlag(v);
        sort(w.begin(), w.end());
        assert(v == w);
    }
    vector<int> nums = {5, 2, 8, 3, 6, 1, 4, 7};
    int evens = moveEvensFirst(nums);
    cout << "evens first, order kept: ";
    for (int x : nums) cout << x << ' ';
    cout << "(" << evens << " evens)\n\n";
    assert(evens == 4 && nums == vector<int>({2, 8, 6, 4, 5, 3, 1, 7}));

    cout << "| n = 4000 | two-way quick sort, comparisons | three-way quick sort, comparisons |\n|---|---:|---:|\n";
    int n = 4000;
    for (auto [name, distinct] : vector<pair<string, int>>{{"all values equal", 1}, {"3 different values", 3}, {"all values different", n}}) {
        vector<int> v(n);
        for (int& x : v) x = (int)(rng() % distinct);
        vector<int> u = v, w = v;
        long long c2 = 0, c3 = 0;
        twoWay(u, 0, n - 1, c2);
        quickSort3(w, 0, n - 1, rng, c3);
        sort(v.begin(), v.end());
        assert(u == v && w == v);
        cout << "| " << name << " | " << c2 << " | " << c3 << " |\n";
    }
}
