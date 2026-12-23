// Segment tree that stores a "card" in every node, teaching version.
// Two kinds of card: the minimum with how often it appears, and the four numbers that find
// the best run of neighbours (the maximum subarray sum).
// Input: n (n >= 1), n values, q, then q operations (0 <= l <= r < n, both ends included):
//   "set i v"   -> a[i] = v
//   "min l r"   -> print the minimum of a[l..r] and how many times it appears there
//   "best l r"  -> print the largest sum of a non-empty run of neighbours inside a[l..r]
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// [region mincount]
// Card 1: the smallest value in a range and how many times it appears there.
struct MinCount {
    long long value;  // the minimum of the range
    int count;        // how many elements of the range equal it

    // The card of one element: it is its own minimum, once.
    static MinCount leaf(long long v) { return {v, 1}; }

    // The card of two neighbouring ranges joined, from their two cards (left range first).
    static MinCount merge(const MinCount& left, const MinCount& right) {
        if (left.value < right.value) return left;           // the left part holds the smaller minimum
        if (right.value < left.value) return right;          // the right part holds it
        return {left.value, left.count + right.count};       // a tie: both parts hold copies, add the counts
    }
};
// [endregion]

// [region stretch]
// Card 2: what a range must report so that its parent can find the best run of neighbours.
struct Stretch {
    long long total;   // sum of the whole range
    long long prefix;  // best sum of a non-empty run that starts at the range's left end
    long long suffix;  // best sum of a non-empty run that ends at the range's right end
    long long best;    // best sum of any non-empty run inside the range

    // One element: the only run is the element itself, so all four numbers equal it.
    static Stretch leaf(long long v) { return {v, v, v, v}; }

    static Stretch merge(const Stretch& left, const Stretch& right) {
        Stretch joined;
        joined.total = left.total + right.total;
        // A run starting at the left end either stays inside the left part,
        // or covers all of the left part and continues into the right part.
        joined.prefix = std::max(left.prefix, left.total + right.prefix);
        // The mirror image: stays inside the right part, or covers all of it and reaches into the left part.
        joined.suffix = std::max(right.suffix, right.total + left.suffix);
        // The best run lies in the left part, in the right part, or crosses the middle.
        // A run that crosses = a run ending at the left part's right end + a run starting at the right part's left end.
        joined.best = std::max({left.best, right.best, left.suffix + right.prefix});
        return joined;
    }
};
// [endregion]

// [region tree]
// The tree does not care what is written on the cards. It only needs Card::leaf(v), the card
// of one element, and Card::merge(left, right), the card of two neighbouring ranges joined.
template <class Card>
struct SegTree {
    int n;                    // number of array elements
    std::vector<Card> node;   // node[k] = the card of the range node k covers; the root is node 1

    explicit SegTree(const std::vector<long long>& a) : n((int)a.size()), node(4 * a.size()) {
        build(a, 1, 0, n - 1);
    }

    void build(const std::vector<long long>& a, int k, int lo, int hi) {
        if (lo == hi) {
            node[k] = Card::leaf(a[lo]);
            return;
        }
        int mid = lo + (hi - lo) / 2;
        build(a, 2 * k, lo, mid);
        build(a, 2 * k + 1, mid + 1, hi);
        node[k] = Card::merge(node[2 * k], node[2 * k + 1]);   // left child first: the order matters
    }

    // The card of a[l..r]. It is only ever called on a node whose range overlaps [l, r],
    // so it never has to invent a card for "nothing".
    Card query(int k, int lo, int hi, int l, int r) const {
        if (l <= lo && hi <= r) return node[k];                      // inside: use the stored card
        int mid = lo + (hi - lo) / 2;
        if (r <= mid) return query(2 * k, lo, mid, l, r);            // the question lies in the left half only
        if (l > mid) return query(2 * k + 1, mid + 1, hi, l, r);     // or in the right half only
        return Card::merge(query(2 * k, lo, mid, l, r),              // it overlaps both halves:
                           query(2 * k + 1, mid + 1, hi, l, r));     // glue the two answers, left first
    }

    void update(int k, int lo, int hi, int i, long long v) {
        if (lo == hi) {
            node[k] = Card::leaf(v);
            return;
        }
        int mid = lo + (hi - lo) / 2;
        if (i <= mid) update(2 * k, lo, mid, i, v);
        else update(2 * k + 1, mid + 1, hi, i, v);
        node[k] = Card::merge(node[2 * k], node[2 * k + 1]);   // repair this card on the way back up
    }

    Card get(int l, int r) const { return query(1, 0, n - 1, l, r); }
    void set(int i, long long v) { update(1, 0, n - 1, i, v); }
};
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    SegTree<MinCount> minTree(a);     // one tree per kind of card, over the same array
    SegTree<Stretch> bestTree(a);
    int q;
    std::cin >> q;
    for (int t = 0; t < q; t++) {
        std::string op;
        long long x, y;
        std::cin >> op >> x >> y;
        if (op == "set") {
            minTree.set((int)x, y);
            bestTree.set((int)x, y);
        } else if (op == "min") {
            MinCount c = minTree.get((int)x, (int)y);
            std::cout << c.value << ' ' << c.count << '\n';
        } else {
            std::cout << bestTree.get((int)x, (int)y).best << '\n';
        }
    }
    return 0;
}
