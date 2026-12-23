// Prints the traces for CMB-01.02. The input names the part:
//   factorials  n! for n = 0..21, with what int and long long make of it
//   stirling    n! against Stirling's formula
//   pins        4-digit PINs with all digits different, by listing and by the formula
//   rotations   the 24 row seatings of guests A B C D, grouped into round-table seatings
//   flags       two identical flags on a 5 x 5 field, no shared row or column
//   pairs       5-letter codes from 6 letters made of two pairs and a single: listing vs ordered counting
//   prizes      3 different prizes for 4 boys and 5 girls, at least two boys: listing vs the "leftover" method
//   nextperm    next_permutation started from a sorted and from an unsorted vector
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    std::string part;
    std::cin >> part;
    if (part == "factorials") {
        std::printf("| n | n! (exact) | n! in int | n! in long long |\n|---:|---:|---:|---:|\n");
        unsigned __int128 exact = 1;
        unsigned int asInt = 1;              // unsigned arithmetic wraps without undefined behaviour;
        unsigned long long asLL = 1;         // the casts below show what a signed type would hold
        for (int n = 0; n <= 21; n++) {
            if (n > 0) { exact *= n; asInt *= n; asLL *= n; }
            char buf[64]; int len = 0; unsigned __int128 x = exact;
            do { buf[len++] = char('0' + int(x % 10)); x /= 10; } while (x > 0);
            std::string s(buf, len); std::reverse(s.begin(), s.end());
            std::printf("| %d | %s | %d | %lld |\n", n, s.c_str(), (int)asInt, (long long)asLL);
        }
    } else if (part == "stirling") {
        const double PI = std::acos(-1.0);
        std::printf("| n | n! | sqrt(2 pi n) (n/e)^n | ratio |\n|---:|---:|---:|---:|\n");
        for (int n : {1, 2, 3, 5, 10, 15, 20}) {
            double f = 1;
            for (int i = 2; i <= n; i++) f *= i;
            double st = std::sqrt(2 * PI * n) * std::pow(n / std::exp(1.0), n);
            std::printf("| %d | %.0f | %.1f | %.4f |\n", n, f, st, f / st);
        }
    } else if (part == "pins") {
        int listed = 0;
        for (int p = 0; p < 10000; p++) {
            int d[4] = {p / 1000, p / 100 % 10, p / 10 % 10, p % 10};
            std::set<int> s(d, d + 4);
            if (s.size() == 4) listed++;
        }
        std::printf("| Method | PINs with 4 different digits |\n|---|---:|\n| Listing all 10000 PINs | %d |\n| 10 x 9 x 8 x 7 | %d |\n", listed, 10 * 9 * 8 * 7);
        std::printf("\nShare of all PINs: %d / 10000 = %.1f%%.\n", listed, listed / 100.0);
    } else if (part == "rotations") {
        std::vector<char> g = {'A', 'B', 'C', 'D'};
        std::vector<std::string> classOrder;
        std::vector<std::vector<std::string>> members;
        do {
            std::string s(g.begin(), g.end()), best = s, r = s;
            for (int i = 0; i < 4; i++) { std::rotate(r.begin(), r.begin() + 1, r.end()); best = std::min(best, r); }
            auto it = std::find(classOrder.begin(), classOrder.end(), best);
            if (it == classOrder.end()) { classOrder.push_back(best); members.push_back({s}); }
            else members[it - classOrder.begin()].push_back(s);
        } while (std::next_permutation(g.begin(), g.end()));
        std::printf("| Round-table seating (clockwise from A) | The 4 row seatings that give it |\n|---|---|\n");
        for (size_t i = 0; i < classOrder.size(); i++) {
            std::string list;
            for (auto& m : members[i]) list += (list.empty() ? "" : ", ") + m;
            std::printf("| %s | %s |\n", classOrder[i].c_str(), list.c_str());
        }
        std::printf("\n24 row seatings, %zu round seatings, 24 / 4 = %d.\n", classOrder.size(), 24 / 4);
    } else if (part == "flags") {
        int ordered = 0;
        std::set<std::pair<int, int>> unordered;
        for (int a = 0; a < 25; a++) for (int b = 0; b < 25; b++) {
            if (a == b || a / 5 == b / 5 || a % 5 == b % 5) continue;
            ordered++;
            unordered.insert({std::min(a, b), std::max(a, b)});
        }
        std::printf("| Count | Value |\n|---|---:|\n| Ordered (first flag, second flag), listed | %d |\n| 25 x 16 | %d |\n| Different placements of two identical flags, listed | %zu |\n| 400 / 2 | %d |\n", ordered, 25 * 16, unordered.size(), 400 / 2);
    } else if (part == "pairs") {
        int listed = 0;
        int code[5];
        for (int c = 0; c < 6 * 6 * 6 * 6 * 6; c++) {
            int x = c, cnt[6] = {0, 0, 0, 0, 0, 0};
            for (int i = 0; i < 5; i++) { code[i] = x % 6; x /= 6; cnt[code[i]]++; }
            int twos = 0, ones = 0;
            for (int v : cnt) { if (v == 2) twos++; if (v == 1) ones++; }
            if (twos == 2 && ones == 1) listed++;
        }
        int ordered = 6 * 5 * 4 * 30;
        std::printf("| Method | Count |\n|---|---:|\n| Listing all 6^5 = 7776 codes | %d |\n| First pair letter (6) x second pair letter (5) x single (4) x orders 5!/(2! 2!) = 30 | %d |\n| The same, divided by 2 | %d |\n", listed, ordered, ordered / 2);
    } else if (part == "prizes") {
        int listed = 0;
        for (int a = 0; a < 9; a++) for (int b = 0; b < 9; b++) for (int c = 0; c < 9; c++) {
            if (a == b || b == c || a == c) continue;
            int boys = (a < 4) + (b < 4) + (c < 4);       // children 0..3 are the boys
            if (boys >= 2) listed++;
        }
        int leftover = 4 * 3 * 7 * 3;
        int byCases = 6 * 5 * 6 + 4 * 3 * 2;
        std::printf("| Method | Count |\n|---|---:|\n| Listing all 9 x 8 x 7 = 504 ways to hand out the prizes | %d |\n| \"Leftover\" method: 4 x 3 x 7, times 3 for the leftover prize | %d |\n| Cases: exactly 2 boys (6 x 5 x 3!) + exactly 3 boys (4 x 3 x 2) | %d |\n", listed, leftover, byCases);
    } else if (part == "nextperm") {
        std::printf("| Start | Orders visited |\n|---|---|\n");
        for (std::vector<int> v : {std::vector<int>{1, 2, 3}, std::vector<int>{3, 1, 2}}) {
            std::string start = std::to_string(v[0]) + " " + std::to_string(v[1]) + " " + std::to_string(v[2]);
            std::string list; int count = 0;
            do { list += (list.empty() ? "" : ", ") + std::to_string(v[0]) + std::to_string(v[1]) + std::to_string(v[2]); count++; }
            while (std::next_permutation(v.begin(), v.end()));
            std::printf("| %s | %s (%d) |\n", start.c_str(), list.c_str(), count);
        }
    }
    return 0;
}
