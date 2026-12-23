// Prints the traces for CMB-01.05. The input names the part:
//   subsets       subsets of {a, b, c} and their bit strings
//   compositions  ways to write 4 as an ordered sum of positive parts, and the gaps they cut
//   paths         shortest grid paths from (0, 0) to (2, 2) and their words
//   handshakes    a party: who shook hands with whom, degrees, and the degree sum
//   sheet         stretches of an array of length 4 against the positions they cover
//   sevenEleven   a sequence of 16 numbers: all sums of 7 and of 11 consecutive numbers
//   overflow      one contribution near the limits, with and without reducing first
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string part;
    std::cin >> part;
    if (part == "subsets") {
        std::string names = "abc";
        std::printf("| Bit string (a b c) | Subset |\n|---|---|\n");
        for (int mask = 0; mask < 8; mask++) {
            std::string bits, set;
            for (int i = 0; i < 3; i++) {
                bool in = (mask >> (2 - i)) & 1;
                bits += in ? '1' : '0';
                if (in) set += std::string(set.empty() ? "" : ", ") + names[i];
            }
            std::printf("| %s | {%s} |\n", bits.c_str(), set.c_str());
        }
    } else if (part == "compositions") {
        int n = 4;
        std::printf("| Cuts between the 4 dots (1 = cut) | Dots, / = cut | Sum |\n|---|---|---|\n");
        for (int mask = 0; mask < (1 << (n - 1)); mask++) {
            std::string cuts, stars = "o", sum;
            int part1 = 1;
            for (int g = 0; g < n - 1; g++) {
                bool cut = (mask >> (n - 2 - g)) & 1;
                cuts += cut ? '1' : '0';
                if (cut) { stars += " / o"; sum += std::to_string(part1) + " + "; part1 = 1; }
                else { stars += "o"; part1++; }
            }
            sum += std::to_string(part1);
            std::printf("| %s | %s | %s |\n", cuts.c_str(), stars.c_str(), sum.c_str());
        }
        std::printf("\n%d compositions = 2^%d.\n", 1 << (n - 1), n - 1);
    } else if (part == "paths") {
        std::printf("| Word | Points visited |\n|---|---|\n");
        int count = 0;
        for (int mask = 0; mask < 16; mask++) {
            if (__builtin_popcount(mask) != 2) continue;
            std::string word, pts = "(0,0)";
            int x = 0, y = 0;
            for (int s = 3; s >= 0; s--) {
                if ((mask >> s) & 1) { word += 'R'; x++; } else { word += 'U'; y++; }
                pts += " (" + std::to_string(x) + "," + std::to_string(y) + ")";
            }
            std::printf("| %s | %s |\n", word.c_str(), pts.c_str());
            count++;
        }
        std::printf("\n%d paths = C(4, 2).\n", count);
    } else if (part == "handshakes") {
        std::vector<std::pair<char, char>> shakes = {{'A','B'},{'A','C'},{'B','C'},{'C','D'},{'D','E'},{'B','E'},{'A','E'}};
        std::string people = "ABCDEF";
        std::printf("Handshakes: ");
        for (size_t i = 0; i < shakes.size(); i++) std::printf("%c%c%s", shakes[i].first, shakes[i].second, i + 1 < shakes.size() ? ", " : "\n\n");
        std::printf("| Person | Shook hands with | Degree |\n|---|---|---:|\n");
        int total = 0, odd = 0;
        for (char p : people) {
            std::string with; int d = 0;
            for (auto [x, y] : shakes) {
                if (x == p) { with += std::string(with.empty() ? "" : ", ") + y; d++; }
                if (y == p) { with += std::string(with.empty() ? "" : ", ") + x; d++; }
            }
            std::printf("| %c | %s | %d |\n", p, with.empty() ? "nobody" : with.c_str(), d);
            total += d; odd += d % 2;
        }
        std::printf("\nDegree sum %d = 2 x %zu handshakes. People with an odd degree: %d.\n", total, shakes.size(), odd);
    } else if (part == "sheet") {
        int n = 4;
        std::vector<int> col(n, 0);
        int all = 0;
        std::printf("| Stretch | pos 0 | pos 1 | pos 2 | pos 3 | Row sum (length) |\n|---|:-:|:-:|:-:|:-:|---:|\n");
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
            std::printf("| [%d..%d] |", l, r);
            for (int i = 0; i < n; i++) { bool in = l <= i && i <= r; std::printf(" %s |", in ? "x" : " "); col[i] += in; }
            std::printf(" %d |\n", r - l + 1);
            all += r - l + 1;
        }
        std::printf("| **Column sum** |");
        for (int i = 0; i < n; i++) std::printf(" **%d** |", col[i]);
        std::printf(" **%d** |\n\nColumn i has (i + 1)(n - i) marks:", all);
        for (int i = 0; i < n; i++) std::printf(" %d x %d = %d%s", i + 1, n - i, (i + 1) * (n - i), i + 1 < n ? "," : ".\n");
    } else if (part == "sevenEleven") {
        std::vector<int> a = {10, 10, -26, 10, 10, 10, -26, 10, 10, -26, 10, 10, 10, -26, 10, 10};
        std::printf("Sequence (%zu numbers):", a.size());
        for (int x : a) std::printf(" %d", x);
        std::printf("\n\n| Window length | Window sums | All of the right sign? |\n|---:|---|---|\n");
        for (int w : {7, 11}) {
            std::string sums; bool ok = true;
            for (size_t s = 0; s + w <= a.size(); s++) {
                int sum = 0;
                for (int t = 0; t < w; t++) sum += a[s + t];
                sums += (sums.empty() ? "" : " ") + std::to_string(sum);
                if (w == 7 ? sum >= 0 : sum <= 0) ok = false;
            }
            std::printf("| %d | %s | %s |\n", w, sums.c_str(), ok ? (w == 7 ? "yes, all negative" : "yes, all positive") : "no");
        }
    } else if (part == "overflow") {
        const long long MOD = 1000000007;
        long long n = 200000, i = 100000, x = 1000000000;
        long long covering = (i + 1) * (n - i);
        uint64_t wrapped = (uint64_t)x * (uint64_t)covering;
        std::printf("| Step | Value |\n|---|---:|\n| covering = (i + 1)(n - i) | %lld |\n", covering);
        std::printf("| a[i] x covering, 64-bit wrap-around, then mod | %llu |\n", (unsigned long long)((int64_t)wrapped % MOD + MOD) % MOD);
        std::printf("| a[i] x (covering mod p) mod p | %lld |\n", x % MOD * (covering % MOD) % MOD);
        unsigned __int128 exact = (unsigned __int128)x * covering;
        std::printf("| exact product mod p (128 bits) | %llu |\n", (unsigned long long)(exact % MOD));
    }
    return 0;
}
