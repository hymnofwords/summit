#include <bits/stdc++.h>
using namespace std;
// Work of the two longest-increasing-subsequence methods on random sequences. Steps = comparisons made.
int main() {
    mt19937_64 rng(20270601);
    printf("| n | pairs compared by the double loop, n(n-1)/2 | comparisons by the tails list (binary searches) | ratio |\n|---:|---:|---:|---:|\n");
    for (int n : {100, 1000, 10000, 100000, 200000}) {
        vector<int> x(n);
        for (auto& v : x) v = rng() % 1000000000;
        long long cmp = 0;
        vector<int> tails;
        for (int v : x) {
            int lo = 0, hi = tails.size();
            while (lo < hi) { int mid = (lo + hi) / 2; ++cmp; if (tails[mid] < v) lo = mid + 1; else hi = mid; }
            if (lo == (int)tails.size()) tails.push_back(v); else tails[lo] = v;
        }
        long long pairs = (long long)n * (n - 1) / 2;
        printf("| %d | %lld | %lld | %.0f to 1 |\n", n, pairs, cmp, (double)pairs / cmp);
    }
}
