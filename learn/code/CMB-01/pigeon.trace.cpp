// Prints the traces for CMB-01.07. The input names the part:
//   remainders  six numbers and their remainders modulo 5
//   prefix      prefix sums modulo 5 of the array 4 9 2 6 8
//   samesum     nine numbers from 1..60: how many sums occur; two subsets with the same sum that share a number, made disjoint
//   decimal     long division 5 / 13: the remainders repeat
//   divides     six numbers from 1..10 sorted into holes by their odd part
#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <vector>

std::string setText(const std::vector<int>& v, int mask) {
    std::string s = "{";
    bool first = true;
    for (size_t i = 0; i < v.size(); i++) if (mask >> i & 1) { s += (first ? "" : ", ") + std::to_string(v[i]); first = false; }
    return s + "}";
}

int main() {
    std::string part;
    std::cin >> part;
    if (part == "remainders") {
        std::vector<int> v = {17, 42, 8, 33, 91, 64};
        std::map<int, std::string> holes;
        std::printf("| Number | Remainder mod 5 |\n|---:|---:|\n");
        for (int x : v) { std::printf("| %d | %d |\n", x, x % 5); holes[x % 5] += (holes[x % 5].empty() ? "" : ", ") + std::to_string(x); }
        std::printf("\nHoles used:");
        for (auto& [r, xs] : holes) std::printf(" %d: {%s}", r, xs.c_str());
        std::printf("\n");
    } else if (part == "prefix") {
        std::vector<int> a = {4, 9, 2, 6, 8};
        int n = (int)a.size();
        long long p = 0;
        std::printf("| j | a[j] | prefix(j) | prefix(j) mod %d |\n|---:|---:|---:|---:|\n| 0 | | 0 | 0 |\n", n);
        for (int j = 1; j <= n; j++) { p += a[j - 1]; std::printf("| %d | %d | %lld | %lld |\n", j, a[j - 1], p, p % n); }
    } else if (part == "samesum") {
        std::vector<int> v = {7, 13, 22, 29, 31, 38, 44, 51, 59};
        int total = 0;
        for (int x : v) total += x;
        std::vector<std::vector<int>> bySum(total + 1);
        for (int mask = 0; mask < (1 << v.size()); mask++) {
            int sum = 0;
            for (size_t i = 0; i < v.size(); i++) if (mask >> i & 1) sum += v[i];
            bySum[sum].push_back(mask);
        }
        int usedSums = 0;
        for (auto& b : bySum) usedSums += !b.empty();
        std::printf("Numbers:");
        for (int x : v) std::printf(" %d", x);
        std::printf("\n\n%d subsets, but only %d different sums (from 0 to %d).\n\n", 1 << (int)v.size(), usedSums, total);
        int A = -1, B = -1, s = -1;            // the first pair (in order of sum) whose subsets share a number
        for (int sum = 0; sum <= total && A < 0; sum++)
            for (size_t x = 0; x < bySum[sum].size() && A < 0; x++)
                for (size_t y = x + 1; y < bySum[sum].size() && A < 0; y++)
                    if (bySum[sum][x] & bySum[sum][y]) { A = bySum[sum][x]; B = bySum[sum][y]; s = sum; }
        int common = A & B, sa = 0, sb = 0;
        for (size_t i = 0; i < v.size(); i++) { if ((A & ~common) >> i & 1) sa += v[i]; if ((B & ~common) >> i & 1) sb += v[i]; }
        std::printf("| Step | First subset | Second subset | Sums |\n|---|---|---|---|\n");
        std::printf("| Two subsets with the same sum | %s | %s | %d = %d |\n", setText(v, A).c_str(), setText(v, B).c_str(), s, s);
        std::printf("| Shared numbers %s removed | %s | %s | %d = %d |\n", setText(v, common).c_str(), setText(v, A & ~common).c_str(), setText(v, B & ~common).c_str(), sa, sb);
    } else if (part == "decimal") {
        int num = 5, den = 13, r = num % den;
        std::map<int, int> firstSeen;
        std::string digits;
        std::printf("| Step | Remainder | Next digit |\n|---:|---:|---:|\n");
        for (int step = 0; ; step++) {
            if (firstSeen.count(r)) { std::printf("\nRemainder %d appeared first at step %d, so the digits repeat with period %d: 0.%s%s...\n", r, firstSeen[r], step - firstSeen[r], digits.c_str(), digits.c_str()); break; }
            firstSeen[r] = step;
            int d = r * 10 / den;
            std::printf("| %d | %d | %d |\n", step, r, d);
            digits += char('0' + d);
            r = r * 10 % den;
        }
    } else if (part == "divides") {
        std::vector<int> v = {3, 5, 6, 7, 9, 10};
        std::map<int, std::string> holes;
        for (int x : v) { int o = x; while (o % 2 == 0) o /= 2; holes[o] += (holes[o].empty() ? "" : ", ") + std::to_string(x); }
        std::printf("| Hole (odd part) | Numbers in it |\n|---:|---|\n");
        for (int o = 1; o <= 9; o += 2) std::printf("| %d | %s |\n", o, holes.count(o) ? holes[o].c_str() : "");
    }
    return 0;
}
