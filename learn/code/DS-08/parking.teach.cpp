// Example problem E1 of DS-08.03, "The car park": teaching version.
// Input: n, then the clearances h[0..n-1] (>= 1), then q messages:
//   "arrive x p" -> a car of height x (>= 1) takes the first free spot i >= p with h[i] >= x;
//                   print i, or -1 if there is none (the car leaves)
//   "leave i"    -> the car in spot i leaves (the spot is taken when this message comes)
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// [region tree]
// A maximum tree whose value for a spot is its clearance when free and 0 when taken.
struct SpotTree {
    int n;
    std::vector<long long> mx;   // mx[k] = the largest value in the range of node k (root = 1)

    explicit SpotTree(const std::vector<long long>& h) : n((int)h.size()), mx(4 * h.size()) { build(h, 1, 0, n - 1); }
    void build(const std::vector<long long>& h, int k, int lo, int hi) {
        if (lo == hi) { mx[k] = h[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(h, 2 * k, lo, mid);
        build(h, 2 * k + 1, mid + 1, hi);
        mx[k] = std::max(mx[2 * k], mx[2 * k + 1]);
    }
    void update(int k, int lo, int hi, int i, long long v) {
        if (lo == hi) { mx[k] = v; return; }
        int mid = lo + (hi - lo) / 2;
        if (i <= mid) update(2 * k, lo, mid, i, v);
        else update(2 * k + 1, mid + 1, hi, i, v);
        mx[k] = std::max(mx[2 * k], mx[2 * k + 1]);
    }
    void set(int i, long long v) { update(1, 0, n - 1, i, v); }

    // The first spot i >= p in node k's range [lo, hi] with value >= x, or -1.
    int first(int k, int lo, int hi, int p, long long x) const {
        if (hi < p || mx[k] < x) return -1;          // behind the driver, or no spot here is tall enough
        if (lo == hi) return lo;
        int mid = lo + (hi - lo) / 2;
        int found = first(2 * k, lo, mid, p, x);     // nearer spots first
        if (found != -1) return found;
        return first(2 * k + 1, mid + 1, hi, p, x);
    }
    int firstFrom(int p, long long x) const { return first(1, 0, n - 1, p, x); }
};
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> clearance(n);
    for (auto& c : clearance) std::cin >> c;
    // [region messages]
    SpotTree tree(clearance);          // at the start every spot is free
    int q;
    std::cin >> q;
    for (int t = 0; t < q; t++) {
        std::string kind;
        std::cin >> kind;
        if (kind == "arrive") {
            long long height;
            int from;
            std::cin >> height >> from;
            int spot = tree.firstFrom(from, height);
            if (spot != -1) tree.set(spot, 0);       // taken: no car fits under a clearance of 0
            std::cout << spot << '\n';
        } else {
            int spot;
            std::cin >> spot;
            tree.set(spot, clearance[spot]);         // free again: its clearance comes back
        }
    }
    // [endregion]
    return 0;
}
