// For each wrong walk of DS-08.03, searches for the smallest array (shortest first, values in
// increasing order) and the first question where it disagrees with a scan from the left.
#include <algorithm>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

using Arr = std::vector<long long>;

struct Tree {
    int n; std::vector<long long> sum, mx, mn;
    explicit Tree(const Arr& a) : n((int)a.size()), sum(4 * a.size()), mx(4 * a.size()), mn(4 * a.size()) { build(a, 1, 0, n - 1); }
    void build(const Arr& a, int k, int lo, int hi) {
        if (lo == hi) { sum[k] = mx[k] = mn[k] = a[lo]; return; }
        int mid = lo + (hi - lo) / 2;
        build(a, 2 * k, lo, mid); build(a, 2 * k + 1, mid + 1, hi);
        sum[k] = sum[2 * k] + sum[2 * k + 1]; mx[k] = std::max(mx[2 * k], mx[2 * k + 1]); mn[k] = std::min(mn[2 * k], mn[2 * k + 1]);
    }
    // kth with switches for the mistakes
    int kth(long long k, bool subtract, bool checkTotal) const {
        if (checkTotal && sum[1] < k) return -1;
        int node = 1, lo = 0, hi = n - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (sum[2 * node] >= k) { node = 2 * node; hi = mid; }
            else { if (subtract) k -= sum[2 * node]; node = 2 * node + 1; lo = mid + 1; }
        }
        return lo;
    }
    int first(int k, int lo, int hi, int p, long long x, bool rightFirst, bool strict) const {
        if (hi < p || mx[k] < x || (strict && mx[k] == x)) return -1;
        if (lo == hi) return lo;
        int mid = lo + (hi - lo) / 2;
        int a = rightFirst ? first(2 * k + 1, mid + 1, hi, p, x, rightFirst, strict) : first(2 * k, lo, mid, p, x, rightFirst, strict);
        if (a != -1) return a;
        return rightFirst ? first(2 * k, lo, mid, p, x, rightFirst, strict) : first(2 * k + 1, mid + 1, hi, p, x, rightFirst, strict);
    }
    int firstOnePath(int k, int lo, int hi, int p, long long x) const {   // picks one child by its maximum, never comes back
        if (hi < p || mx[k] < x) return -1;
        if (lo == hi) return lo;
        int mid = lo + (hi - lo) / 2;
        if (mid >= p && mx[2 * k] >= x) return firstOnePath(2 * k, lo, mid, p, x);
        return firstOnePath(2 * k + 1, mid + 1, hi, p, x);
    }
    int minposTieRight() const {
        int node = 1, lo = 0, hi = n - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (mn[2 * node + 1] == mn[node]) { node = 2 * node + 1; lo = mid + 1; } else { node = 2 * node; hi = mid; }
        }
        return lo;
    }
};

int scanKth(const Arr& a, long long k) { long long run = 0; for (int i = 0; i < (int)a.size(); i++) { run += a[i]; if (run >= k) return i; } return -1; }
int scanFirst(const Arr& a, long long x, int p) { for (int i = p; i < (int)a.size(); i++) if (a[i] >= x) return i; return -1; }

std::string show(const Arr& a) {
    std::string s = "{";
    for (size_t i = 0; i < a.size(); i++) s += (i ? ", " : "") + std::to_string(a[i]);
    return s + "}";
}

// Tries arrays of length 1..maxLen with values lo..hi in increasing order; `check` returns
// "" when the walk agrees on every question for this array, or "question | wrong | right".
void search(const char* mistake, int maxLen, long long lo, long long hi, std::function<std::string(const Arr&)> check) {
    for (int len = 1; len <= maxLen; len++) {
        Arr a(len, lo);
        while (true) {
            std::string bad = check(a);
            if (!bad.empty()) { std::printf("| %s | %s | %s |\n", mistake, show(a).c_str(), bad.c_str()); return; }
            int i = len - 1;
            while (i >= 0 && a[i] == hi) a[i--] = lo;
            if (i < 0) break;
            a[i]++;
        }
    }
    std::printf("| %s | none up to length %d | | | |\n", mistake, maxLen);
}

std::string row(const std::string& q, int wrong, int right) { return q + " | " + std::to_string(wrong) + " | " + std::to_string(right); }

int main() {
    std::printf("| Mistake | Smallest array that breaks it | Question | Wrong walk says | Right answer |\n|---|---|---|---:|---:|\n");
    search("Going right without subtracting the left half", 5, 0, 2, [](const Arr& a) -> std::string {
        Tree t(a); long long total = t.sum[1];
        for (long long k = 1; k <= total; k++) { int w = t.kth(k, false, true), r = scanKth(a, k); if (w != r) return row("kth(" + std::to_string(k) + ")", w, r); }
        return "";
    });
    search("No check that the whole array reaches k", 5, 0, 2, [](const Arr& a) -> std::string {
        Tree t(a); long long total = t.sum[1];
        for (long long k = 1; k <= total + 1; k++) { int w = t.kth(k, true, false), r = scanKth(a, k); if (w != r) return row("kth(" + std::to_string(k) + ")", w, r); }
        return "";
    });
    search("kth on an array with negative values", 5, -1, 2, [](const Arr& a) -> std::string {
        Tree t(a);
        for (long long k = 1; k <= 3; k++) { int w = t.kth(k, true, true), r = scanKth(a, k); if (w != r) return row("kth(" + std::to_string(k) + ")", w, r); }
        return "";
    });
    search("Trying the right half first", 5, 0, 2, [](const Arr& a) -> std::string {
        Tree t(a); int n = (int)a.size();
        for (int p = 0; p < n; p++) for (long long x = 0; x <= 3; x++) {
            int w = t.first(1, 0, n - 1, p, x, true, false), r = scanFirst(a, x, p);
            if (w != r) return row("first(" + std::to_string(x) + ", from " + std::to_string(p) + ")", w, r);
        }
        return "";
    });
    search("Rejecting a node whose maximum equals x", 5, 0, 2, [](const Arr& a) -> std::string {
        Tree t(a); int n = (int)a.size();
        for (int p = 0; p < n; p++) for (long long x = 0; x <= 3; x++) {
            int w = t.first(1, 0, n - 1, p, x, false, true), r = scanFirst(a, x, p);
            if (w != r) return row("first(" + std::to_string(x) + ", from " + std::to_string(p) + ")", w, r);
        }
        return "";
    });
    search("Choosing one child and never coming back", 5, 0, 2, [](const Arr& a) -> std::string {
        Tree t(a); int n = (int)a.size();
        for (int p = 0; p < n; p++) for (long long x = 0; x <= 3; x++) {
            int w = t.firstOnePath(1, 0, n - 1, p, x), r = scanFirst(a, x, p);
            if (w != r) return row("first(" + std::to_string(x) + ", from " + std::to_string(p) + ")", w, r);
        }
        return "";
    });
    search("On a tie, going to the right child", 5, 0, 2, [](const Arr& a) -> std::string {
        Tree t(a);
        int w = t.minposTieRight(), r = (int)(std::min_element(a.begin(), a.end()) - a.begin());
        if (w != r) return row("minpos", w, r);
        return "";
    });
    search("(control) the walks of descend.teach.cpp", 6, 0, 3, [](const Arr& a) -> std::string {
        Tree t(a); int n = (int)a.size(); long long total = t.sum[1];
        for (long long k = 1; k <= total + 1; k++) { int w = t.kth(k, true, true), r = scanKth(a, k); if (w != r) return row("kth", w, r); }
        for (int p = 0; p < n; p++) for (long long x = 0; x <= 4; x++) {
            int w = t.first(1, 0, n - 1, p, x, false, false), r = scanFirst(a, x, p);
            if (w != r) return row("first", w, r);
        }
        return "";
    });
    return 0;
}
