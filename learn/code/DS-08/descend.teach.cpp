// Walking down a segment tree, teaching version.
// Every node keeps the sum, the maximum and the minimum of its range. Values are >= 0
// (the "kth" walk needs that: a running total of non-negative values never goes down).
// Input: n (n >= 1), n values, q, then q operations:
//   "set i v"    -> a[i] = v
//   "kth k"      -> the smallest i with a[0] + ... + a[i] >= k, or -1 if the whole sum is below k (k >= 1)
//   "first x p"  -> the smallest i >= p with a[i] >= x, or -1 if there is none
//   "minpos 0 0" -> the smallest i where a[i] equals the minimum of the whole array
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct WalkTree {
    int n;
    std::vector<long long> sum, mx, mn;   // per node (root = 1): sum, maximum and minimum of its range

    explicit WalkTree(const std::vector<long long>& a)
        : n((int)a.size()), sum(4 * a.size()), mx(4 * a.size()), mn(4 * a.size()) {
        build(a, 1, 0, n - 1);
    }
    void pull(int k) {                     // recompute node k from its two children
        sum[k] = sum[2 * k] + sum[2 * k + 1];
        mx[k] = std::max(mx[2 * k], mx[2 * k + 1]);
        mn[k] = std::min(mn[2 * k], mn[2 * k + 1]);
    }
    void build(const std::vector<long long>& a, int k, int lo, int hi) {
        if (lo == hi) { sum[k] = mx[k] = mn[k] = a[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(a, 2 * k, lo, mid);
        build(a, 2 * k + 1, mid + 1, hi);
        pull(k);
    }
    void update(int k, int lo, int hi, int i, long long v) {
        if (lo == hi) { sum[k] = mx[k] = mn[k] = v; return; }
        int mid = lo + (hi - lo) / 2;
        if (i <= mid) update(2 * k, lo, mid, i, v);
        else update(2 * k + 1, mid + 1, hi, i, v);
        pull(k);
    }
    void set(int i, long long v) { update(1, 0, n - 1, i, v); }

    // [region kth]
    // The smallest i whose running total a[0] + ... + a[i] reaches k.
    // For an array of 0s and 1s, that is the position of the k-th 1.
    int kth(long long k) const {
        if (sum[1] < k) return -1;                 // the whole array holds less than k
        int node = 1, lo = 0, hi = n - 1;          // stand on the root
        while (lo < hi) {                          // until we stand on a leaf
            int mid = lo + (hi - lo) / 2;
            if (sum[2 * node] >= k) {              // the left half alone reaches k: the answer is there
                node = 2 * node;
                hi = mid;
            } else {                               // the left half is not enough: skip it,
                k -= sum[2 * node];                // and what it held no longer has to be counted
                node = 2 * node + 1;
                lo = mid + 1;
            }
        }
        return lo;
    }
    // [endregion]

    // [region minpos]
    // The first position of the minimum of the whole array.
    int minPosition() const {
        int node = 1, lo = 0, hi = n - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (mn[2 * node] == mn[node]) {        // the minimum has a copy in the left half: go left for the first one
                node = 2 * node;
                hi = mid;
            } else {                               // otherwise every copy is in the right half
                node = 2 * node + 1;
                lo = mid + 1;
            }
        }
        return lo;
    }
    // [endregion]

    // [region first]
    // The smallest i in the range [lo, hi] of node k with i >= p and a[i] >= x, or -1.
    int first(int k, int lo, int hi, int p, long long x) const {
        if (hi < p || mx[k] < x) return -1;        // all of it lies before p, or nothing in it is big enough
        if (lo == hi) return lo;                   // a leaf that passed both tests: found
        int mid = lo + (hi - lo) / 2;
        int found = first(2 * k, lo, mid, p, x);   // the left half holds the smaller positions: try it first
        if (found != -1) return found;
        return first(2 * k + 1, mid + 1, hi, p, x);   // only if the left half had nothing, try the right half
    }
    int firstAtLeast(long long x, int p) const { return first(1, 0, n - 1, p, x); }
    // [endregion]
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    WalkTree tree(a);
    int q;
    std::cin >> q;
    for (int t = 0; t < q; t++) {
        std::string op;
        std::cin >> op;
        if (op == "set") { int i; long long v; std::cin >> i >> v; tree.set(i, v); }
        else if (op == "kth") { long long k; std::cin >> k; std::cout << tree.kth(k) << '\n'; }
        else if (op == "first") { long long x; int p; std::cin >> x >> p; std::cout << tree.firstAtLeast(x, p) << '\n'; }
        else { int unused1, unused2; std::cin >> unused1 >> unused2; std::cout << tree.minPosition() << '\n'; }
    }
    return 0;
}
