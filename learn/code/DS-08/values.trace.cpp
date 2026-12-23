// Prints the traces for DS-08.04. The input names the part:
//   inversions  the tally-board walk over 3 1 4 0 2 1
//   compress    the ranks of 700 20 300 20 1000000000
//   nested      the four segments [9, 20] [11, 14] [10, 16] [13, 18]
//   facts       the inversion count of a reverse-sorted array of 200000 elements
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Board {   // the simplest tally board: a plain array, enough for a trace of 5 boxes
    std::vector<long long> box;
    explicit Board(int n) : box(n, 0) {}
    long long count(int l, int r) const { long long s = 0; for (int v = l; v <= r; v++) s += box[v]; return s; }
    std::string show() const { std::string s; for (size_t v = 0; v < box.size(); v++) s += (v ? " " : "") + std::to_string(box[v]); return s; }
};

int main() {
    std::string part;
    std::cin >> part;
    if (part == "inversions") {
        std::vector<int> a = {3, 1, 4, 0, 2, 1};
        Board b(5);
        long long total = 0;
        std::printf("| Step j | a[j] | Board before (boxes 0 1 2 3 4) | Earlier and bigger: boxes a[j] + 1 to 4 | Running total |\n|---:|---:|---|---:|---:|\n");
        for (int j = 0; j < (int)a.size(); j++) {
            long long bigger = b.count(a[j] + 1, 4);
            total += bigger;
            std::printf("| %d | %d | %s | %lld | %lld |\n", j, a[j], b.show().c_str(), bigger, total);
            b.box[a[j]]++;
        }
        long long check = 0;
        std::string pairs;
        for (int i = 0; i < 6; i++) for (int j = i + 1; j < 6; j++) if (a[i] > a[j]) { check++; pairs += (pairs.empty() ? "" : ", ") + std::string("(") + std::to_string(a[i]) + ", " + std::to_string(a[j]) + ")"; }
        std::printf("\nInversions: %lld. Check by listing every pair with the bigger value first: %s, which is %lld pairs.\n", total, pairs.c_str(), check);
    } else if (part == "compress") {
        std::vector<long long> a = {700, 20, 300, 20, 1000000000};
        std::vector<long long> s = a;
        std::sort(s.begin(), s.end());
        s.erase(std::unique(s.begin(), s.end()), s.end());
        std::printf("Distinct values in order:");
        for (auto v : s) std::printf(" %lld", v);
        std::printf("\n\n| Index i | a[i] | Rank: position among the distinct values |\n|---:|---:|---:|\n");
        for (int i = 0; i < 5; i++) std::printf("| %d | %lld | %d |\n", i, a[i], (int)(std::lower_bound(s.begin(), s.end(), a[i]) - s.begin()));
    } else if (part == "nested") {
        std::vector<std::pair<int, int>> seg = {{9, 20}, {11, 14}, {10, 16}, {13, 18}};
        std::sort(seg.begin(), seg.end());
        std::vector<int> ends;
        for (auto& x : seg) ends.push_back(x.second);
        std::vector<int> sorted = ends;
        std::sort(sorted.begin(), sorted.end());
        Board b(4);
        long long total = 0;
        std::printf("| Order by left end | Segment | Right end | Its rank | Earlier segments ending later | Running total |\n|---:|---|---:|---:|---:|---:|\n");
        for (int i = 0; i < 4; i++) {
            int r = (int)(std::lower_bound(sorted.begin(), sorted.end(), ends[i]) - sorted.begin());
            long long later = b.count(r + 1, 3);
            total += later;
            std::printf("| %d | [%d, %d] | %d | %d | %lld | %lld |\n", i, seg[i].first, seg[i].second, ends[i], r, later, total);
            b.box[r]++;
        }
        std::printf("\nNested pairs:");
        for (auto& A : seg) for (auto& B : seg) if (A.first < B.first && B.second < A.second) std::printf(" [%d, %d] inside [%d, %d];", B.first, B.second, A.first, A.second);
        std::printf(" %lld in all.\n", total);
    } else {
        long long n = 200000;
        // Reverse sorted: every pair is an inversion. The tree is not needed to count them; the formula is checked
        // against a direct sum over j of "earlier elements, all bigger" = j.
        long long sum = 0;
        for (long long j = 0; j < n; j++) sum += j;
        std::printf("| Array | Inversions | Fits in int (limit 2147483647)? |\n|---|---:|---|\n");
        std::printf("| %lld values in decreasing order | %lld | %s |\n", n, sum, sum > 2147483647LL ? "no" : "yes");
        std::printf("| n(n - 1) / 2 for n = %lld | %lld | |\n", n, n * (n - 1) / 2);
    }
    return 0;
}
