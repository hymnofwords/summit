// Four variants of the two-marker template. Input: t, then t tests, each starting with a mode word:
//   peak n a...        -> index of the highest element of a mountain (rises strictly, then falls strictly)
//   rotmin n a...      -> index of the smallest element of a rotated sorted array of distinct values
//   gallop n x a...    -> first index with a[i] >= x in a sorted array, found without using n (n if none)
//   prefix n p w...    -> how many sorted words start with p, and the index of the first one (where it would go)
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// [region peak]
// Mountain: a[0] < ... < a[k] > ... > a[n-1]. "Does the mountain fall after i (a[i] > a[i+1])?"
// is no ... no yes ... yes for i = 0 .. n-2. The peak is the first "yes".
int peakIndex(const std::vector<long long>& a) {
    int lo = -1;                           // imaginary "no" before the array
    int hi = (int)a.size() - 1;            // the last index: nothing comes after it, so count it as a "yes"
    while (hi - lo > 1) {
        int mid = lo + (hi - lo) / 2;      // mid < hi = n - 1, so a[mid + 1] exists
        if (a[mid] > a[mid + 1]) hi = mid; // falling here: the peak is at mid or to its left
        else lo = mid;                     // rising here: the peak is to the right of mid
    }
    return hi;
}
// [endregion]

// [region rotmin]
// A sorted array of distinct values, rotated: for example 15 19 22 3 5 8 12.
// "Is a[i] <= a[n-1]?" is no on the big part before the drop and yes from the smallest element on.
int rotatedMinIndex(const std::vector<long long>& a) {
    int n = (int)a.size();
    int lo = -1, hi = n - 1;               // a[n-1] <= a[n-1]: the last index is a sure "yes"
    while (hi - lo > 1) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] <= a[n - 1]) hi = mid; else lo = mid;
    }
    return hi;
}
// [endregion]

// [region gallop]
// One-sided search: the list may be endless, so the code may only ask for single values.
// valueAt(i) plays the endless list: past the real data it answers "bigger than anything".
int looks = 0;                             // how many values the search asked for
long long valueAt(const std::vector<long long>& a, long long i) {
    looks++;
    return i < (long long)a.size() ? a[i] : (long long)4e18;
}
long long firstAtLeast(const std::vector<long long>& a, long long x) {
    if (valueAt(a, 0) >= x) return 0;
    long long lo = 0, hi = 1;              // lo is a known "no" (a[lo] < x)
    while (valueAt(a, hi) < x) {           // gallop: test 1, 2, 4, 8, ... until a "yes"
        lo = hi;
        hi *= 2;
    }
    while (hi - lo > 1) {                  // now lo is a "no" and hi a "yes": the usual template
        long long mid = lo + (hi - lo) / 2;
        if (valueAt(a, mid) >= x) hi = mid; else lo = mid;
    }
    return hi;
}
// [endregion]

// [region prefix]
// Sorted words: those smaller than p, then those that start with p, then the rest.
bool startsWith(const std::string& word, const std::string& p) {
    return word.compare(0, p.size(), p) == 0;
}
// Returns {first index of a word >= p, number of words that start with p}.
std::pair<int, int> prefixBlock(const std::vector<std::string>& w, const std::string& p) {
    int n = (int)w.size();
    int lo = -1, hi = n;                   // first word >= p (this is lower_bound)
    while (hi - lo > 1) {
        int mid = lo + (hi - lo) / 2;
        if (w[mid] >= p) hi = mid; else lo = mid;
    }
    int first = hi;
    lo = first - 1, hi = n;                // first word after the block: >= p and not starting with p
    while (hi - lo > 1) {
        int mid = lo + (hi - lo) / 2;
        if (!startsWith(w[mid], p)) hi = mid; else lo = mid;
    }
    return {first, hi - first};
}
// [endregion]

int main() {
    int t;
    std::cin >> t;
    for (int k = 0; k < t; k++) {
        std::string mode;
        int n;
        std::cin >> mode >> n;
        if (mode == "prefix") {
            std::string p;
            std::cin >> p;
            std::vector<std::string> w(n);
            for (auto& s : w) std::cin >> s;
            auto [first, count] = prefixBlock(w, p);
            std::cout << count << ' ' << first << '\n';
            continue;
        }
        long long x = 0;
        if (mode == "gallop") std::cin >> x;
        std::vector<long long> a(n);
        for (auto& v : a) std::cin >> v;
        if (mode == "peak") std::cout << peakIndex(a) << '\n';
        else if (mode == "rotmin") std::cout << rotatedMinIndex(a) << '\n';
        else {
            looks = 0;
            long long p = firstAtLeast(a, x);
            int bound = 2;                                     // at most 2 * ceil(log2(p + 1)) + 2 looks
            for (long long s = 1; s < p + 1; s *= 2) bound += 2;
            assert(looks <= bound);
            std::cout << p << '\n';
        }
    }
    return 0;
}
