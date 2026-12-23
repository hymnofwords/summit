// Prints the traces for DS-08.02. The input names the part:
//   min       the minimum tree over 4 7 2 9 5 1 8 3 and the question min(2, 6)
//   mincount  the (minimum, count) tree over the temperatures 5 2 7 2 9 2 4 6 and min(1, 5)
//   stretch   the four-number tree over the profits 3 -4 5 -1 2 -6 4 1 and best(1, 6)
//   sizes     the memory of one card and of a whole tree for n = 200000
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct MinCount {
    long long value; int count;
    static MinCount leaf(long long v) { return {v, 1}; }
    static MinCount merge(const MinCount& l, const MinCount& r) {
        if (l.value < r.value) return l;
        if (r.value < l.value) return r;
        return {l.value, l.count + r.count};
    }
    std::string show() const { return std::to_string(value) + " ×" + std::to_string(count); }
};
struct Stretch {
    long long total, prefix, suffix, best;
    static Stretch leaf(long long v) { return {v, v, v, v}; }
    static Stretch merge(const Stretch& l, const Stretch& r) {
        return {l.total + r.total, std::max(l.prefix, l.total + r.prefix), std::max(r.suffix, r.total + l.suffix),
                std::max({l.best, r.best, l.suffix + r.prefix})};
    }
    std::string show() const {
        return std::to_string(total) + " | " + std::to_string(prefix) + " | " + std::to_string(suffix) + " | " + std::to_string(best);
    }
};
struct Min {
    long long value;
    static Min leaf(long long v) { return {v}; }
    static Min merge(const Min& l, const Min& r) { return {std::min(l.value, r.value)}; }
    std::string show() const { return std::to_string(value); }
};

std::string rng(int lo, int hi) { return "[" + std::to_string(lo) + ", " + std::to_string(hi) + "]"; }

template <class Card>
struct Traced {
    int n; std::vector<Card> node; std::vector<std::pair<int, int>> range;
    explicit Traced(const std::vector<long long>& a) : n((int)a.size()), node(4 * a.size()), range(4 * a.size()) { build(a, 1, 0, n - 1); }
    void build(const std::vector<long long>& a, int k, int lo, int hi) {
        range[k] = {lo, hi};
        if (lo == hi) { node[k] = Card::leaf(a[lo]); return; }
        int mid = lo + (hi - lo) / 2;
        build(a, 2 * k, lo, mid); build(a, 2 * k + 1, mid + 1, hi);
        node[k] = Card::merge(node[2 * k], node[2 * k + 1]);
    }
    void table() const {
        for (int k = 1; k < 2 * n; k++)
            std::cout << "| " << k << " | " << rng(range[k].first, range[k].second) << " | " << node[k].show() << " |\n";
    }
    std::vector<std::string> steps;
    // The query of merge.teach.cpp, logging each stored card used and each glue step.
    Card query(int k, int lo, int hi, int l, int r) {
        if (l <= lo && hi <= r) {
            steps.push_back("| use node " + std::to_string(k) + " | " + rng(lo, hi) + " | " + node[k].show() + " |");
            return node[k];
        }
        int mid = lo + (hi - lo) / 2;
        if (r <= mid) return query(2 * k, lo, mid, l, r);
        if (l > mid) return query(2 * k + 1, mid + 1, hi, l, r);
        Card left = query(2 * k, lo, mid, l, r), right = query(2 * k + 1, mid + 1, hi, l, r);
        Card glued = Card::merge(left, right);
        steps.push_back("| glue at node " + std::to_string(k) + " | " + rng(std::max(lo, l), std::min(hi, r)) + " | " + glued.show() + " |");
        return glued;
    }
};

int main() {
    std::string part;
    std::cin >> part;
    if (part == "min") {
        Traced<Min> t({4, 7, 2, 9, 5, 1, 8, 3});
        Min m = t.query(1, 0, 7, 2, 6);
        std::cout << "| Step | Range | Minimum |\n|---|---|---:|\n";
        for (auto& s : t.steps) std::cout << s << "\n";
        std::cout << "\nmin(2, 6) = " << m.value << ". Check: the smallest of 2 9 5 1 8 is " << std::min({2, 9, 5, 1, 8}) << ".\n";
    } else if (part == "mincount") {
        std::vector<long long> a = {5, 2, 7, 2, 9, 2, 4, 6};
        Traced<MinCount> t(a);
        std::cout << "| Node k | Covers | Card: minimum ×count |\n|---:|---|---|\n";
        t.table();
        MinCount c = t.query(1, 0, 7, 1, 5);
        std::cout << "\n| Step | Range | Card |\n|---|---|---|\n";
        for (auto& s : t.steps) std::cout << s << "\n";
        std::cout << "\nmin(1, 5) = " << c.value << ", appearing " << c.count << " times (a[1..5] = 2 7 2 9 2).\n";
    } else if (part == "stretch") {
        std::vector<long long> a = {3, -4, 5, -1, 2, -6, 4, 1};
        Traced<Stretch> t(a);
        std::cout << "| Node k | Covers | total | prefix | suffix | best |\n|---:|---|---:|---:|---:|---:|\n";
        t.table();
        Stretch s = t.query(1, 0, 7, 1, 6);
        std::cout << "\n| Step | Range | total | prefix | suffix | best |\n|---|---|---:|---:|---:|---:|\n";
        for (auto& st : t.steps) std::cout << st << "\n";
        long long check = a[1];
        int bi = 1, bj = 1;
        for (int i = 1; i <= 6; i++) { long long sum = 0; for (int j = i; j <= 6; j++) { sum += a[j]; if (sum > check) { check = sum; bi = i; bj = j; } } }
        std::cout << "\nbest(1, 6) = " << s.best << ". Check by trying every run: the best is a[" << bi << ".." << bj << "] with sum " << check << ".\n";
    } else {
        long long n = 200000;
        std::cout << "| Card | Bytes per card | Cards in the tree (4n) | Total memory |\n|---|---:|---:|---:|\n";
        auto row = [&](const char* name, long long bytes) {
            std::cout << "| " << name << " | " << bytes << " | " << 4 * n << " | " << 4 * n * bytes / 1000000.0 << " MB |\n";
        };
        row("long long (sum, min)", sizeof(long long));
        row("MinCount", sizeof(MinCount));
        row("Stretch", sizeof(Stretch));
    }
    return 0;
}
