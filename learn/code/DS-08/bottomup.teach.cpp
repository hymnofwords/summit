// The bottom-up segment tree for range sums, teaching version. Same input and output as segtree.teach.cpp:
// n (n >= 1), n values, q, then "set i v" or "sum l r" (0 <= l <= r < n, both ends included).
#include <iostream>
#include <string>
#include <vector>

// [region tree]
struct BottomUpSum {
    int n;
    std::vector<long long> t;   // t[n + i] = a[i] (the leaves); t[k] = t[2k] + t[2k + 1] for 1 <= k < n; t[0] unused

    explicit BottomUpSum(const std::vector<long long>& a) : n((int)a.size()), t(2 * a.size()) {
        for (int i = 0; i < n; i++) t[n + i] = a[i];                       // the leaves sit at n .. 2n - 1
        for (int k = n - 1; k >= 1; k--) t[k] = t[2 * k] + t[2 * k + 1];  // from the back, so children come first
    }

    void set(int i, long long value) {
        int k = n + i;                                   // the leaf of a[i]
        t[k] = value;
        for (k /= 2; k >= 1; k /= 2) t[k] = t[2 * k] + t[2 * k + 1];   // repair every box on the way to the top
    }

    long long sum(int l, int r) const {                  // a[l] + ... + a[r]
        long long s = 0;
        for (l += n, r += n; l <= r; l /= 2, r /= 2) {    // l and r climb one level per round
            if (l % 2 == 1) s += t[l++];   // l is a right child: its parent also covers l - 1, which is outside. Take l alone.
            if (r % 2 == 0) s += t[r--];   // r is a left child: its parent also covers r + 1, which is outside. Take r alone.
        }
        return s;
    }
};
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    BottomUpSum tree(a);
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
