// Segment tree for range sums with point updates, teaching version.
// Input: n (n >= 1), n values, q, then q operations:
//   "set i v"  -> a[i] = v
//   "sum l r"  -> print a[l] + a[l + 1] + ... + a[r]   (0 <= l <= r < n, both ends included)
#include <iostream>
#include <string>
#include <vector>

struct SumTree {
    int n;                            // number of array elements
    std::vector<long long> node;      // node[k] = sum of the range node k covers; node 1 is the root (1-indexed)

    explicit SumTree(const std::vector<long long>& a) : n((int)a.size()), node(4 * a.size()) {
        build(a, 1, 0, n - 1);        // the root covers the whole array [0, n - 1]
    }

    // [region build]
    // Fill node k, which covers a[lo..hi], and everything below it.
    void build(const std::vector<long long>& a, int k, int lo, int hi) {
        if (lo == hi) {                       // a leaf: its range is one element
            node[k] = a[lo];
            return;
        }
        int mid = lo + (hi - lo) / 2;
        build(a, 2 * k, lo, mid);             // left child covers a[lo..mid]
        build(a, 2 * k + 1, mid + 1, hi);     // right child covers a[mid + 1..hi]
        node[k] = node[2 * k] + node[2 * k + 1];   // a manager's total = the totals of the two teams
    }
    // [endregion]

    // [region query]
    // Sum of a[l..r] restricted to the range a[lo..hi] that node k covers.
    long long query(int k, int lo, int hi, int l, int r) const {
        if (r < lo || hi < l) return 0;       // no overlap: this team adds nothing
        if (l <= lo && hi <= r) return node[k];   // the whole team is inside the question: use its total
        int mid = lo + (hi - lo) / 2;         // partly inside: ask both children
        return query(2 * k, lo, mid, l, r) + query(2 * k + 1, mid + 1, hi, l, r);
    }
    long long sum(int l, int r) const { return query(1, 0, n - 1, l, r); }
    // [endregion]

    // [region update]
    // Set a[i] = value inside the range a[lo..hi] of node k, then repair the totals on the way back up.
    void update(int k, int lo, int hi, int i, long long value) {
        if (lo == hi) {                       // the leaf for index i
            node[k] = value;
            return;
        }
        int mid = lo + (hi - lo) / 2;
        if (i <= mid) update(2 * k, lo, mid, i, value);       // i lives in the left team
        else update(2 * k + 1, mid + 1, hi, i, value);        // or in the right team
        node[k] = node[2 * k] + node[2 * k + 1];              // one child changed: recompute this total
    }
    void set(int i, long long value) { update(1, 0, n - 1, i, value); }
    // [endregion]
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    SumTree tree(a);
    int q;
    std::cin >> q;
    for (int t = 0; t < q; t++) {
        std::string op;
        long long x, y;
        std::cin >> op >> x >> y;
        if (op == "set") tree.set((int)x, y);
        else std::cout << tree.sum((int)x, (int)y) << '\n';
    }
    return 0;
}
