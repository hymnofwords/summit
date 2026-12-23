// For each wrong merge or wrong "outside" value of DS-08.02, searches for the smallest array
// (shortest first, then values in increasing order) and the first question [l, r] where the
// tree's answer differs from a direct scan. Prints one table row per mistake.
#include <algorithm>
#include <cstdio>
#include <functional>
#include <numeric>
#include <string>
#include <vector>

using Arr = std::vector<long long>;

// A recursive tree over long long cards (or doubles, through T) with a pluggable merge.
// useNeutral: "outside" nodes return `neutral` (the style of DS-08.01);
// otherwise outside children are never asked (the style of DS-08.02).
template <class T>
struct Tree {
    int n; std::vector<T> node; std::function<T(T, T)> merge; bool useNeutral; T neutral;
    Tree(const std::vector<T>& a, std::function<T(T, T)> m, bool un, T ne)
        : n((int)a.size()), node(4 * a.size()), merge(m), useNeutral(un), neutral(ne) { build(a, 1, 0, n - 1); }
    void build(const std::vector<T>& a, int k, int lo, int hi) {
        if (lo == hi) { node[k] = a[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(a, 2 * k, lo, mid); build(a, 2 * k + 1, mid + 1, hi);
        node[k] = merge(node[2 * k], node[2 * k + 1]);
    }
    T query(int k, int lo, int hi, int l, int r) const {
        if (useNeutral && (r < lo || hi < l)) return neutral;
        if (l <= lo && hi <= r) return node[k];
        int mid = lo + (hi - lo) / 2;
        if (!useNeutral && r <= mid) return query(2 * k, lo, mid, l, r);
        if (!useNeutral && l > mid) return query(2 * k + 1, mid + 1, hi, l, r);
        return merge(query(2 * k, lo, mid, l, r), query(2 * k + 1, mid + 1, hi, l, r));
    }
};

std::string show(const Arr& a) {
    std::string s = "{";
    for (size_t i = 0; i < a.size(); i++) s += (i ? ", " : "") + std::to_string(a[i]);
    return s + "}";
}

// Tries every array of length 1..maxLen with values from lo to hi, in order, and every [l, r].
// answer(a, l, r) returns {buggy, right} as text; the first pair that differs is printed.
void search(const char* mistake, const char* question, int maxLen, long long lo, long long hi,
            std::function<std::pair<std::string, std::string>(const Arr&, int, int)> answer) {
    for (int len = 1; len <= maxLen; len++) {
        Arr a(len, lo);
        while (true) {
            for (int l = 0; l < len; l++)
                for (int r = l; r < len; r++) {
                    auto [bug, right] = answer(a, l, r);
                    if (bug != right) {
                        std::printf("| %s | %s | %s(%d, %d) | %s | %s |\n", mistake, show(a).c_str(), question, l, r, bug.c_str(), right.c_str());
                        return;
                    }
                }
            int i = len - 1;                                  // next array in increasing order
            while (i >= 0 && a[i] == hi) a[i--] = lo;
            if (i < 0) break;
            a[i]++;
        }
    }
    std::printf("| %s | none up to length %d | | | |\n", mistake, maxLen);
}

struct Stretch { long long total, prefix, suffix, best; };
Stretch leafS(long long v) { return {v, v, v, v}; }
Stretch mergeS(Stretch l, Stretch r) {
    return {l.total + r.total, std::max(l.prefix, l.total + r.prefix), std::max(r.suffix, r.total + l.suffix), std::max({l.best, r.best, l.suffix + r.prefix})};
}
Stretch mergeSwapped(Stretch l, Stretch r) {   // prefix and suffix built from the wrong sides
    return {l.total + r.total, std::max(r.prefix, r.total + l.prefix), std::max(l.suffix, l.total + r.suffix), std::max({l.best, r.best, l.suffix + r.prefix})};
}
long long bestRun(const Arr& a, int l, int r) {
    long long best = a[l];
    for (int i = l; i <= r; i++) { long long s = 0; for (int j = i; j <= r; j++) { s += a[j]; best = std::max(best, s); } }
    return best;
}
long long minOf(const Arr& a, int l, int r) { return *std::min_element(a.begin() + l, a.begin() + r + 1); }

int main() {
    std::printf("| Mistake | Smallest array that breaks it | Question | Wrong tree says | Right answer |\n|---|---|---|---|---|\n");
    auto str = [](long long x) { return std::to_string(x); };

    search("The best-run card keeps only \"best\"", "best", 4, -2, 2, [&](const Arr& a, int l, int r) {
        Tree<long long> t(a, [](long long x, long long y) { return std::max(x, y); }, false, 0);
        return std::make_pair(str(t.query(1, 0, (int)a.size() - 1, l, r)), str(bestRun(a, l, r)));
    });
    search("0 as the outside value of a min tree", "min", 4, 1, 3, [&](const Arr& a, int l, int r) {
        Tree<long long> t(a, [](long long x, long long y) { return std::min(x, y); }, true, 0);
        return std::make_pair(str(t.query(1, 0, (int)a.size() - 1, l, r)), str(minOf(a, l, r)));
    });
    search("-1 as the mark for \"nothing\", but -1 is a real value", "min", 4, -2, 2, [&](const Arr& a, int l, int r) {
        auto conquer = [](long long x, long long y) { if (x == -1) return y; if (y == -1) return x; return std::min(x, y); };
        Tree<long long> t(a, conquer, true, -1);
        return std::make_pair(str(t.query(1, 0, (int)a.size() - 1, l, r)), str(minOf(a, l, r)));
    });
    search("1 as the outside value of a gcd tree", "gcd", 4, 1, 4, [&](const Arr& a, int l, int r) {
        Tree<long long> t(a, [](long long x, long long y) { return std::gcd(x, y); }, true, 1);
        long long g = 0;
        for (int i = l; i <= r; i++) g = std::gcd(g, a[i]);
        return std::make_pair(str(t.query(1, 0, (int)a.size() - 1, l, r)), str(g));
    });
    search("A node stores the average of its two children", "average", 4, 0, 3, [&](const Arr& a, int l, int r) {
        std::vector<double> d(a.begin(), a.end());
        Tree<double> t(d, [](double x, double y) { return (x + y) / 2; }, false, 0);
        double right = 0;
        for (int i = l; i <= r; i++) right += a[i];
        right /= (r - l + 1);
        char b1[32], b2[32];
        std::snprintf(b1, sizeof b1, "%.2f", t.query(1, 0, (int)a.size() - 1, l, r));
        std::snprintf(b2, sizeof b2, "%.2f", right);
        return std::make_pair(std::string(b1), std::string(b2));
    });
    search("A tie keeps only the left count", "min", 4, 1, 2, [&](const Arr& a, int l, int r) {
        // Cards packed as value * 100 + count; counts stay below 100 here.
        Arr packed;
        for (long long v : a) packed.push_back(v * 100 + 1);
        Tree<long long> t(packed, [](long long x, long long y) { return x / 100 <= y / 100 ? x : y; }, false, 0);
        long long c = t.query(1, 0, (int)a.size() - 1, l, r);
        long long m = minOf(a, l, r);
        long long cnt = std::count(a.begin() + l, a.begin() + r + 1, m);
        return std::make_pair(str(c / 100) + " ×" + str(c % 100), str(m) + " ×" + str(cnt));
    });
    search("Left and right swapped in the prefix and suffix rules", "best", 6, -2, 2, [&](const Arr& a, int l, int r) {
        std::vector<Stretch> s;
        for (long long v : a) s.push_back(leafS(v));
        Tree<Stretch> t(s, mergeSwapped, false, Stretch{});
        return std::make_pair(str(t.query(1, 0, (int)a.size() - 1, l, r).best), str(bestRun(a, l, r)));
    });
    // Sanity check of the correct card on everything up to length 6: no row should appear.
    search("(control) the correct four-number card", "best", 6, -2, 2, [&](const Arr& a, int l, int r) {
        std::vector<Stretch> s;
        for (long long v : a) s.push_back(leafS(v));
        Tree<Stretch> t(s, mergeS, false, Stretch{});
        return std::make_pair(str(t.query(1, 0, (int)a.size() - 1, l, r).best), str(bestRun(a, l, r)));
    });
    return 0;
}
