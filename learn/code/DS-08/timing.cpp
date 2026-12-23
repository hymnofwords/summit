// Timing demo for DS-08.01 (not run by stress.js: the times depend on the machine).
// Run by hand with the release flags: n = 200000 values, then 100000 corrections and
// 100000 questions about random ranges, mixed. Prints the time of adding up each range
// and the time of the segment tree, and checks that both gave the same answers.
#include <chrono>
#include <cstdio>
#include <random>
#include <vector>

struct SumTree {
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
    void update(int k, int lo, int hi, int i, long long v) {
        if (lo == hi) { node[k] = v; return; }
        int mid = lo + (hi - lo) / 2;
        if (i <= mid) update(2 * k, lo, mid, i, v); else update(2 * k + 1, mid + 1, hi, i, v);
        node[k] = node[2 * k] + node[2 * k + 1];
    }
};

int main() {
    const int n = 200000, ops = 200000;
    std::mt19937 rng(20261218);
    std::vector<long long> a(n);
    for (auto& v : a) v = rng() % 1000000000;
    struct Op { bool isSet; int x, y; long long v; };
    std::vector<Op> list;
    for (int t = 0; t < ops; t++) {
        if (t % 2 == 0) list.push_back({true, (int)(rng() % n), 0, (long long)(rng() % 1000000000)});
        else { int l = (int)(rng() % n), r = (int)(rng() % n); if (l > r) std::swap(l, r); list.push_back({false, l, r, 0}); }
    }

    auto start = std::chrono::steady_clock::now();
    std::vector<long long> plain = a, answersPlain;
    for (const Op& o : list) {
        if (o.isSet) plain[o.x] = o.v;
        else { long long s = 0; for (int i = o.x; i <= o.y; i++) s += plain[i]; answersPlain.push_back(s); }
    }
    double plainSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

    start = std::chrono::steady_clock::now();
    SumTree tree(a);
    std::vector<long long> answersTree;
    for (const Op& o : list) {
        if (o.isSet) tree.update(1, 0, n - 1, o.x, o.v);
        else answersTree.push_back(tree.query(1, 0, n - 1, o.x, o.y));
    }
    double treeSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

    std::printf("add up each range: %.2f s\nsegment tree:      %.2f s\nsame answers: %s\n",
                plainSeconds, treeSeconds, answersPlain == answersTree ? "yes" : "NO");
    return 0;
}
