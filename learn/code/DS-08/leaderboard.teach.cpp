// Example problem E1 of DS-08.04, "The leaderboard": teaching version.
// Input: n (n >= 1), the starting scores of players 0..n-1, then q messages:
//   "set p s"  -> player p's score becomes s
//   "above s"  -> print how many players have a score strictly greater than s
//   "top k"    -> print the k-th highest score (1 <= k <= n); equal scores count separately
// Scores are integers with |s| <= 10^9.
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct CountTree {   // the tally board of inversions.teach.cpp, plus the k-th walk of DS-08.03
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
    int kth(long long k) const {           // the box holding the k-th mark from the left (k >= 1, k <= total)
        int node1 = 1, lo = 0, hi = size - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (node[2 * node1] >= k) { node1 = 2 * node1; hi = mid; }
            else { k -= node[2 * node1]; node1 = 2 * node1 + 1; lo = mid + 1; }
        }
        return lo;
    }
};

struct Message { std::string kind; long long x, y; };

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> score(n);
    for (auto& s : score) std::cin >> s;
    int q;
    std::cin >> q;
    std::vector<Message> messages(q);
    for (auto& m : messages) {
        std::cin >> m.kind >> m.x;
        if (m.kind == "set") std::cin >> m.y;
    }

    // [region offline]
    // Read everything first: every score that will ever be on the board gets a box.
    std::vector<long long> values = score;
    for (auto& m : messages)
        if (m.kind == "set") values.push_back(m.y);
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    auto box = [&](long long s) {        // the box of a score that is in `values`
        return (int)(std::lower_bound(values.begin(), values.end(), s) - values.begin());
    };
    // [endregion]

    // [region answer]
    int boxes = (int)values.size();
    CountTree board(boxes);
    for (long long s : score) board.add(box(s), 1);
    for (auto& m : messages) {
        if (m.kind == "set") {
            board.add(box(score[m.x]), -1);      // the old score leaves the board
            score[m.x] = m.y;
            board.add(box(score[m.x]), 1);       // the new one arrives
        } else if (m.kind == "above") {
            // Boxes holding scores > x start at the first value bigger than x. x itself may have no box.
            int first = (int)(std::upper_bound(values.begin(), values.end(), m.x) - values.begin());
            std::cout << board.count(first, boxes - 1) << '\n';
        } else {
            // The k-th highest of n scores is the (n - k + 1)-th lowest.
            std::cout << values[board.kth(n - m.x + 1)] << '\n';
        }
    }
    // [endregion]
    return 0;
}
