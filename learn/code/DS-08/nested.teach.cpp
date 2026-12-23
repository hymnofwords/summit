// Counting nested pairs of segments with a tree over values, teaching version.
// Input: n (n >= 1), then n lines "l r" with l < r; all 2n endpoints are different numbers (|x| <= 10^9).
// Output: the number of ordered pairs (A, B) where B lies inside A: lA < lB and rB < rA.
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

struct CountTree {   // the tally board of inversions.teach.cpp
    int size;
    std::vector<long long> node;
    explicit CountTree(int boxes) : size(boxes), node(4 * boxes, 0) {}
    void add(int k, int lo, int hi, int box, long long delta) {
        if (lo == hi) { node[k] += delta; return; }
        int mid = lo + (hi - lo) / 2;
        if (box <= mid) add(2 * k, lo, mid, box, delta);
        else add(2 * k + 1, mid + 1, hi, box, delta);
        node[k] = node[2 * k] + node[2 * k + 1];
    }
    long long count(int k, int lo, int hi, int l, int r) const {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return node[k];
        int mid = lo + (hi - lo) / 2;
        return count(2 * k, lo, mid, l, r) + count(2 * k + 1, mid + 1, hi, l, r);
    }
    void add(int box, long long delta) { add(1, 0, size - 1, box, delta); }
    long long count(int l, int r) const { return l > r ? 0 : count(1, 0, size - 1, l, r); }
};

// [region nested]
long long countNested(std::vector<std::pair<long long, long long>> seg) {
    int n = (int)seg.size();
    std::sort(seg.begin(), seg.end());              // by left end: every possible container comes earlier
    std::vector<long long> ends;                    // the right ends, to compress
    for (auto& s : seg) ends.push_back(s.second);
    std::sort(ends.begin(), ends.end());            // all different, so no unique() is needed
    CountTree board(n);                             // box v = an earlier segment whose right end has rank v
    long long nested = 0;
    for (auto& s : seg) {
        int r = (int)(std::lower_bound(ends.begin(), ends.end(), s.second) - ends.begin());
        nested += board.count(r + 1, n - 1);        // earlier segments that end later: they contain s
        board.add(r, 1);
    }
    return nested;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<std::pair<long long, long long>> seg(n);
    for (auto& s : seg) std::cin >> s.first >> s.second;
    std::cout << countNested(seg) << '\n';
    return 0;
}
