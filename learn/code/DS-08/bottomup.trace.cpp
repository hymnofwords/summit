// Prints the traces for DS-08.05. The input names the part:
//   layout   the array t[1..15] of the bottom-up tree over 4 7 2 9 5 1 8 3
//   query    the rounds of sum(2, 6)
//   odd      the array t[1..11] for n = 6 (not a power of two) over 4 7 2 9 5 1, and sum(0, 5)
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string part;
    std::cin >> part;
    std::vector<long long> a = part == "odd" ? std::vector<long long>{4, 7, 2, 9, 5, 1} : std::vector<long long>{4, 7, 2, 9, 5, 1, 8, 3};
    int n = (int)a.size();
    std::vector<long long> t(2 * n);
    for (int i = 0; i < n; i++) t[n + i] = a[i];
    for (int k = n - 1; k >= 1; k--) t[k] = t[2 * k] + t[2 * k + 1];
    if (part == "layout" || part == "odd") {
        std::printf("| k |");
        for (int k = 1; k < 2 * n; k++) std::printf(" %d |", k);
        std::printf("\n|---|");
        for (int k = 1; k < 2 * n; k++) std::printf("---:|");
        std::printf("\n| t[k] |");
        for (int k = 1; k < 2 * n; k++) std::printf(" %lld |", t[k]);
        std::printf("\n| holds |");
        for (int k = 1; k < 2 * n; k++) {
            if (k >= n) std::printf(" a[%d] |", k - n);
            else std::printf(" t[%d] + t[%d] |", 2 * k, 2 * k + 1);
        }
        std::printf("\n");
    }
    int l = 2, r = 6;
    if (part == "odd") { l = 0; r = 5; }
    if (part == "query" || part == "odd") {
        std::printf("\n| Round | l | r | l odd? | r even? | Taken | Sum so far |\n|---:|---:|---:|---|---|---|---:|\n");
        long long s = 0;
        int round = 1;
        for (l += n, r += n; l <= r; l /= 2, r /= 2, round++) {
            std::string taken;
            int l0 = l, r0 = r;
            bool lo = l % 2 == 1, re = r % 2 == 0;
            if (lo) { s += t[l]; taken += "t[" + std::to_string(l) + "] = " + std::to_string(t[l]); l++; }
            if (re) { s += t[r]; taken += (taken.empty() ? "" : ", ") + std::string("t[") + std::to_string(r) + "] = " + std::to_string(t[r]); r--; }
            std::printf("| %d | %d | %d | %s | %s | %s | %lld |\n", round, l0, r0, lo ? "yes" : "no", re ? "yes" : "no", taken.empty() ? "nothing" : taken.c_str(), s);
        }
        long long check = 0;
        int L = part == "odd" ? 0 : 2, R = part == "odd" ? 5 : 6;
        for (int i = L; i <= R; i++) check += a[i];
        std::printf("\nsum(%d, %d) = %lld. Check by adding a[%d..%d]: %lld.\n", L, R, s, L, R, check);
    }
    return 0;
}
