// Counting inversions with a tree over values, teaching version.
// Input: n (n >= 1), then n integers (|a[i]| <= 10^9).
// Output: the number of pairs i < j with a[i] > a[j].
#include <algorithm>
#include <iostream>
#include <vector>

// [region board]
// A sum tree whose positions are values 0..size-1 (a "tally board"). All boxes start at 0.
struct CountTree {
    int size;
    std::vector<long long> node;   // node[k] = number of marks in the boxes of node k's range (root = 1)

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
    // Marks in boxes l..r; an empty range (l > r) holds no marks.
    long long count(int l, int r) const { return l > r ? 0 : count(1, 0, size - 1, l, r); }
};
// [endregion]

// [region compress]
// Replace every value by its rank among the distinct values: the smallest becomes 0,
// the next different one 1, and so on. Order and equality are kept.
std::vector<int> compress(const std::vector<long long>& a) {
    std::vector<long long> sorted = a;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());   // each distinct value once
    std::vector<int> rank(a.size());
    for (size_t i = 0; i < a.size(); i++)   // where a[i] sits among the distinct values
        rank[i] = (int)(std::lower_bound(sorted.begin(), sorted.end(), a[i]) - sorted.begin());
    return rank;
}
// [endregion]

// [region count]
long long countInversions(const std::vector<long long>& a) {
    std::vector<int> rank = compress(a);
    int distinct = *std::max_element(rank.begin(), rank.end()) + 1;
    CountTree board(distinct);                 // box v = how many earlier elements have rank v
    long long inversions = 0;                  // up to n(n-1)/2, about 2*10^10 for n = 2*10^5: long long
    for (int r : rank) {
        inversions += board.count(r + 1, distinct - 1);   // earlier elements that are strictly bigger
        board.add(r, 1);                                   // from now on this element is an earlier one
    }
    return inversions;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    std::cout << countInversions(a) << '\n';
    return 0;
}
