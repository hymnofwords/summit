// "Lamps in a corridor". Input: n lamps (0 = off, 1 = on), then q operations:
//   "flip i"   -> lamp i changes state
//   "count l r" -> print how many lamps from l to r (both included) are on
#include <iostream>
#include <string>
#include <vector>

struct SumTree {                       // the sum tree of DS-08.01, unchanged
    int n;
    std::vector<long long> node;
    explicit SumTree(const std::vector<long long>& a) : n((int)a.size()), node(4 * a.size()) { build(a, 1, 0, n - 1); }
    void build(const std::vector<long long>& a, int k, int lo, int hi) {
        if (lo == hi) { node[k] = a[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(a, 2 * k, lo, mid);
        build(a, 2 * k + 1, mid + 1, hi);
        node[k] = node[2 * k] + node[2 * k + 1];
    }
    long long query(int k, int lo, int hi, int l, int r) const {
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return node[k];
        int mid = lo + (hi - lo) / 2;
        return query(2 * k, lo, mid, l, r) + query(2 * k + 1, mid + 1, hi, l, r);
    }
    void update(int k, int lo, int hi, int i, long long value) {
        if (lo == hi) { node[k] = value; return; }
        int mid = lo + (hi - lo) / 2;
        if (i <= mid) update(2 * k, lo, mid, i, value); else update(2 * k + 1, mid + 1, hi, i, value);
        node[k] = node[2 * k] + node[2 * k + 1];
    }
    long long sum(int l, int r) const { return query(1, 0, n - 1, l, r); }
    void set(int i, long long value) { update(1, 0, n - 1, i, value); }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n;
    // [region lamps]
    std::vector<long long> lamp(n);          // lamp[i] = 1 if lamp i is on: "how many are on" becomes a sum
    for (auto& s : lamp) std::cin >> s;
    SumTree tree(lamp);
    std::cin >> q;
    for (int t = 0; t < q; t++) {
        std::string op;
        std::cin >> op;
        if (op == "flip") {
            int i;
            std::cin >> i;
            lamp[i] = 1 - lamp[i];           // keep our own copy so we know the current state
            tree.set(i, lamp[i]);            // a flip is a point update to the new value
        } else {
            int l, r;
            std::cin >> l >> r;
            std::cout << tree.sum(l, r) << '\n';   // lamps on in [l, r] = sum of the 0s and 1s
        }
    }
    // [endregion]
    return 0;
}
