// For each wrong bottom-up tree of DS-08.05, searches for the smallest array (shortest first,
// values in increasing order) and the first question where it disagrees with a direct answer.
#include <algorithm>
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

using Arr = std::vector<long long>;
std::string show(const Arr& a) {
    std::string s = "{";
    for (size_t i = 0; i < a.size(); i++) s += (i ? ", " : "") + std::to_string(a[i]);
    return s + "}";
}

struct Stretch { long long sum, pre, suf, best; };
const long long NEG = -2000000000000000000LL;
Stretch leaf(long long x) { return {x, x, x, x}; }
Stretch id() { return {0, NEG, NEG, NEG}; }
Stretch merge(const Stretch& a, const Stretch& b) {
    return {a.sum + b.sum, std::max(a.pre, a.sum + b.pre), std::max(b.suf, b.sum + a.suf), std::max({a.best, b.best, a.suf + b.pre})};
}
long long bestRun(const Arr& a, int l, int r) {
    long long best = a[l];
    for (int i = l; i <= r; i++) { long long s = 0; for (int j = i; j <= r; j++) { s += a[j]; best = std::max(best, s); } }
    return best;
}

// mistake 1: one result for both sides (the CPH loop with a non-commutative merge)
long long bestOneResult(const Arr& a, int l, int r) {
    int n = (int)a.size();
    std::vector<Stretch> t(2 * n);
    for (int i = 0; i < n; i++) t[n + i] = leaf(a[i]);
    for (int k = n - 1; k >= 1; k--) t[k] = merge(t[2 * k], t[2 * k + 1]);
    Stretch s = id();
    for (l += n, r += n; l <= r; l /= 2, r /= 2) {
        if (l % 2 == 1) s = merge(s, t[l++]);
        if (r % 2 == 0) s = merge(s, t[r--]);
    }
    return s.best;
}
// mistake 2: the build loop runs upwards, so a parent is computed before its children
long long sumBuildUpwards(const Arr& a, int l, int r) {
    int n = (int)a.size();
    std::vector<long long> t(2 * n);
    for (int i = 0; i < n; i++) t[n + i] = a[i];
    for (int k = 1; k < n; k++) t[k] = t[2 * k] + t[2 * k + 1];
    long long s = 0;
    for (l += n, r += n; l <= r; l /= 2, r /= 2) {
        if (l % 2 == 1) s += t[l++];
        if (r % 2 == 0) s += t[r--];
    }
    return s;
}
// mistake 3: the half-open loop called with r + n instead of r + n + 1
long long sumHalfOpenOffByOne(const Arr& a, int l, int r) {
    int n = (int)a.size();
    std::vector<long long> t(2 * n);
    for (int i = 0; i < n; i++) t[n + i] = a[i];
    for (int k = n - 1; k >= 1; k--) t[k] = t[2 * k] + t[2 * k + 1];
    long long s = 0;
    for (l += n, r += n; l < r; l /= 2, r /= 2) {
        if (l & 1) s += t[l++];
        if (r & 1) s += t[--r];
    }
    return s;
}
long long sumOf(const Arr& a, int l, int r) { long long s = 0; for (int i = l; i <= r; i++) s += a[i]; return s; }

void search(const char* mistake, const char* question, long long lo, long long hi,
            std::function<long long(const Arr&, int, int)> wrong, std::function<long long(const Arr&, int, int)> right) {
    for (int len = 1; len <= 6; len++) {
        Arr a(len, lo);
        while (true) {
            for (int l = 0; l < len; l++)
                for (int r = l; r < len; r++)
                    if (wrong(a, l, r) != right(a, l, r)) {
                        std::printf("| %s | %s | %s(%d, %d) | %lld | %lld |\n", mistake, show(a).c_str(), question, l, r, wrong(a, l, r), right(a, l, r));
                        return;
                    }
            int i = len - 1;
            while (i >= 0 && a[i] == hi) a[i--] = lo;
            if (i < 0) break;
            a[i]++;
        }
    }
    std::printf("| %s | none up to length 6 | | | |\n", mistake);
}

int main() {
    std::printf("| Mistake | Smallest array that breaks it | Question | Wrong tree says | Right answer |\n|---|---|---|---:|---:|\n");
    search("One result for both sides, with the best-run card", "best", -2, 2, bestOneResult, bestRun);
    search("Build loop running upwards (k = 1 to n - 1)", "sum", 0, 2, sumBuildUpwards, sumOf);
    search("Half-open loop started with r + n instead of r + n + 1", "sum", 0, 2, sumHalfOpenOffByOne, sumOf);
    return 0;
}
