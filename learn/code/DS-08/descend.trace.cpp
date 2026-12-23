// Prints the traces for DS-08.03. The input names the part:
//   kth     the k-th free seat: seats 1 0 1 1 0 1 0 1 (1 = free), k = 4
//   first   the first value >= 24 at or after position 1 in 26 18 21 19 17 24 20 25
//   minpos  the first position of the minimum of 4 7 2 9 5 1 8 3
//   visits  node visits on n = 200000: binary search with sum queries against the walk down
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct T {
    int n; std::vector<long long> sum, mx, mn;
    long long visits = 0;
    explicit T(const std::vector<long long>& a) : n((int)a.size()), sum(4 * a.size()), mx(4 * a.size()), mn(4 * a.size()) { build(a, 1, 0, n - 1); }
    void build(const std::vector<long long>& a, int k, int lo, int hi) {
        if (lo == hi) { sum[k] = mx[k] = mn[k] = a[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(a, 2 * k, lo, mid); build(a, 2 * k + 1, mid + 1, hi);
        sum[k] = sum[2 * k] + sum[2 * k + 1]; mx[k] = std::max(mx[2 * k], mx[2 * k + 1]); mn[k] = std::min(mn[2 * k], mn[2 * k + 1]);
    }
    long long query(int k, int lo, int hi, int l, int r) {          // sum query of DS-08.01, counting visits
        visits++;
        if (r < lo || hi < l) return 0;
        if (l <= lo && hi <= r) return sum[k];
        int mid = lo + (hi - lo) / 2;
        return query(2 * k, lo, mid, l, r) + query(2 * k + 1, mid + 1, hi, l, r);
    }
    int kthBySearch(long long k) {                                  // two-marker binary search of SRC-03 on r
        int lo = -1, hi = n;                                        // ok(lo) is "no", ok(hi) is "yes" (or past the end)
        while (hi - lo > 1) {
            int mid = lo + (hi - lo) / 2;
            if (query(1, 0, n - 1, 0, mid) >= k) hi = mid; else lo = mid;
        }
        return hi == n ? -1 : hi;
    }
    bool log = false;
    int kth(long long k) {
        if (sum[1] < k) return -1;
        int node = 1, lo = 0, hi = n - 1;
        visits++;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            visits++;
            if (log) std::printf("| %d | [%d, %d] | %lld | %lld | ", node, lo, hi, k, sum[2 * node]);
            if (sum[2 * node] >= k) {
                if (log) std::printf("%lld ≥ %lld: go left to node %d | %lld |\n", sum[2 * node], k, 2 * node, k);
                node = 2 * node; hi = mid;
            } else {
                if (log) std::printf("%lld < %lld: skip the left half, go right to node %d | %lld − %lld = %lld |\n", sum[2 * node], k, 2 * node + 1, k, sum[2 * node], k - sum[2 * node]);
                k -= sum[2 * node]; node = 2 * node + 1; lo = mid + 1;
            }
        }
        if (log) std::printf("| %d | [%d, %d] | %lld | | a leaf: the answer is index %d | |\n", node, lo, hi, k, lo);
        return lo;
    }
    int first(int k, int lo, int hi, int p, long long x) {
        visits++;
        if (hi < p) { if (log) std::printf("| %lld | %d | [%d, %d] | %lld | all before p = %d: give up here | −1 |\n", visits, k, lo, hi, mx[k], p); return -1; }
        if (mx[k] < x) { if (log) std::printf("| %lld | %d | [%d, %d] | %lld | %lld < %lld: nothing big enough | −1 |\n", visits, k, lo, hi, mx[k], mx[k], x); return -1; }
        if (lo == hi) { if (log) std::printf("| %lld | %d | [%d, %d] | %lld | a leaf that passes both tests | %d |\n", visits, k, lo, hi, mx[k], lo); return lo; }
        if (log) std::printf("| %lld | %d | [%d, %d] | %lld | could hold it: try the left half first | |\n", visits, k, lo, hi, mx[k]);
        int mid = lo + (hi - lo) / 2;
        int f = first(2 * k, lo, mid, p, x);
        if (f != -1) return f;
        return first(2 * k + 1, mid + 1, hi, p, x);
    }
    int firstNoPrune(int k, int lo, int hi, int p, long long x) {   // prunes only by position, not by maximum
        visits++;
        if (hi < p) return -1;
        if (lo == hi) return sum[k] >= x ? lo : -1;
        int mid = lo + (hi - lo) / 2;
        int f = firstNoPrune(2 * k, lo, mid, p, x);
        if (f != -1) return f;
        return firstNoPrune(2 * k + 1, mid + 1, hi, p, x);
    }
};

int main() {
    std::string part;
    std::cin >> part;
    if (part == "kth") {
        T t({1, 0, 1, 1, 0, 1, 0, 1});
        t.log = true;
        std::printf("| Node | Covers | k here | Free seats in the left half | Decision | k for the next step |\n|---:|---|---:|---:|---|---:|\n");
        int ans = t.kth(4);
        std::printf("\nkth(4) = %d. Check: the free seats are at 0, 2, 3, 5, 7, and the 4th of them is %d.\n", ans, 5);
    } else if (part == "first") {
        T t({26, 18, 21, 19, 17, 24, 20, 25});
        t.log = true;
        std::printf("| Visit | Node | Covers | Max | What happens | Returns |\n|---:|---:|---|---:|---|---:|\n");
        int ans = t.first(1, 0, 7, 1, 24);
        int check = -1;
        std::vector<long long> a = {26, 18, 21, 19, 17, 24, 20, 25};
        for (int i = 1; i < 8; i++) if (a[i] >= 24) { check = i; break; }
        std::printf("\nfirst(24, from 1) = %d, after %lld visits. Check by scanning from index 1: %d.\n", ans, t.visits, check);
    } else if (part == "minpos") {
        T t({4, 7, 2, 9, 5, 1, 8, 3});
        std::printf("| Node | Covers | Its minimum | Left child's minimum | Decision |\n|---:|---|---:|---:|---|\n");
        int node = 1, lo = 0, hi = 7;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            bool left = t.mn[2 * node] == t.mn[node];
            std::printf("| %d | [%d, %d] | %lld | %lld | %s |\n", node, lo, hi, t.mn[node], t.mn[2 * node], left ? "equal: go left" : "bigger: go right");
            if (left) { node = 2 * node; hi = mid; } else { node = 2 * node + 1; lo = mid + 1; }
        }
        std::printf("| %d | [%d, %d] | %lld | | a leaf: index %d |\n", node, lo, hi, t.mn[node], lo);
    } else {
        const int n = 200000;
        std::mt19937 rng(20261218);
        std::vector<long long> bits(n), vals(n);
        for (auto& b : bits) b = rng() % 2;
        for (auto& v : vals) v = rng() % 1000000000;
        T tb(bits), tv(vals);
        long long total = tb.sum[1];
        const int Q = 200000;
        long long searchVisits = 0, searchMax = 0, walkVisits = 0, walkMax = 0, firstMax = 0, firstSum = 0, noPruneMax = 0;
        bool same = true;
        for (int i = 0; i < Q; i++) {
            long long k = 1 + rng() % total;
            tb.visits = 0; int a1 = tb.kthBySearch(k); searchVisits += tb.visits; searchMax = std::max(searchMax, tb.visits);
            tb.visits = 0; int a2 = tb.kth(k); walkVisits += tb.visits; walkMax = std::max(walkMax, tb.visits);
            same = same && a1 == a2;
            long long x = rng() % 1000000000; int p = rng() % n;
            tv.visits = 0; tv.first(1, 0, n - 1, p, x); firstSum += tv.visits; firstMax = std::max(firstMax, tv.visits);
        }
        for (int i = 0; i < 200; i++) {                     // the unpruned walk is slow: fewer questions
            long long x = rng() % 1000000000; int p = rng() % n;
            tv.visits = 0; tv.firstNoPrune(1, 0, n - 1, p, x); noPruneMax = std::max(noPruneMax, tv.visits);
        }
        std::printf("| Method (n = %d, %d random questions) | Average nodes visited | Most nodes visited |\n|---|---:|---:|\n", n, Q);
        std::printf("| k-th 1 by binary search on r, one sum query per round | %.0f | %lld |\n", (double)searchVisits / Q, searchMax);
        std::printf("| k-th 1 by walking down | %.0f | %lld |\n", (double)walkVisits / Q, walkMax);
        std::printf("| first(x, from p) with both tests | %.1f | %lld |\n", (double)firstSum / Q, firstMax);
        std::printf("| first(x, from p) without the maximum test (200 questions) | | %lld |\n", noPruneMax);
        tv.visits = 0; int w1 = tv.first(1, 0, n - 1, 0, 1000000000); long long withTest = tv.visits;
        tv.visits = 0; int w2 = tv.firstNoPrune(1, 0, n - 1, 0, 1000000000); long long withoutTest = tv.visits;
        std::printf("| first(10^9, from 0), larger than every value: with both tests | | %lld |\n", withTest);
        std::printf("| the same question without the maximum test | | %lld |\n", withoutTest);
        same = same && w1 == -1 && w2 == -1;
        std::printf("\nBoth k-th methods gave the same answers: %s.\n", same ? "yes" : "NO");
    }
    return 0;
}
