// Prints the traces for CMB-01.01. The input names the part:
//   menu     every lunch deal "(soup or sandwich) and a drink"
//   tree     every 2-letter code from a, b, c, d with two different letters
//   codes    the door-code count for 26 letters, 10 digits, lengths 4 to 6, length by length
//   overlap  3-symbol codes over a, b, 1, 2 that start or end with a digit, counted both ways
//   pow      std::pow against exact multiplication for 35^11
#include <cctype>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

long long power(long long b, int e) { long long r = 1; for (int i = 0; i < e; i++) r *= b; return r; }

int main() {
    std::string part;
    std::cin >> part;
    if (part == "menu") {
        std::vector<std::string> soups = {"tomato soup", "lentil soup", "onion soup"};
        std::vector<std::string> sandwiches = {"cheese", "egg", "ham", "tuna"};
        std::vector<std::string> drinks = {"tea", "juice"};
        std::vector<std::string> mains = soups;
        for (auto& s : sandwiches) mains.push_back(s + " sandwich");
        std::printf("| # | First choice | Drink |\n|---:|---|---|\n");
        int n = 0;
        for (auto& m : mains) for (auto& d : drinks) std::printf("| %d | %s | %s |\n", ++n, m.c_str(), d.c_str());
        std::printf("\nCounted: %d. Rule: (%zu + %zu) x %zu = %zu.\n", n, soups.size(), sandwiches.size(), drinks.size(),
                    (soups.size() + sandwiches.size()) * drinks.size());
    } else if (part == "tree") {
        std::string letters = "abcd";
        std::printf("| First letter | Codes | How many |\n|---|---|---:|\n");
        int total = 0;
        for (char f : letters) {
            std::string list;
            int c = 0;
            for (char s : letters) if (s != f) { list += (list.empty() ? "" : ", ") + std::string(1, f) + s; c++; }
            std::printf("| %c | %s | %d |\n", f, list.c_str(), c);
            total += c;
        }
        std::printf("\nCounted: %d. Rule: 4 x 3 = %d.\n", total, 4 * 3);
    } else if (part == "codes") {
        long long a = 26, d = 10, total = 0;
        std::printf("| Length | Start with a letter: 26 x 36^(len-1) | Letters only: 26^len | Wanted |\n|---:|---:|---:|---:|\n");
        for (int len = 4; len <= 6; len++) {
            long long all = a * power(a + d, len - 1), none = power(a, len);
            total += all - none;
            std::printf("| %d | %lld | %lld | %lld |\n", len, all, none, all - none);
        }
        std::printf("\nTotal for lengths 4 to 6: %lld.\n", total);
    } else if (part == "overlap") {
        std::string sym = "ab12";
        int start = 0, end = 0, both = 0, either = 0;
        for (char x : sym) for (int middle = 0; middle < 4; middle++) for (char z : sym) {
            bool s = std::isdigit((unsigned char)x), e = std::isdigit((unsigned char)z);
            start += s; end += e; (void)middle; both += s && e; either += s || e;
        }
        std::printf("| Set | Count |\n|---|---:|\n| Start with a digit | %d |\n| End with a digit | %d |\n| Both | %d |\n| Start or end with a digit (listed one by one) | %d |\n", start, end, both, either);
        std::printf("\n%d + %d - %d = %d.\n", start, end, both, start + end - both);
    } else if (part == "pow") {
        long long exact = power(35, 11);
        long long viaPow = (long long)std::pow(35, 11);
        std::printf("| Method | 35^11 |\n|---|---:|\n| Multiply 11 times in long long | %lld |\n| (long long)std::pow(35, 11) | %lld |\n", exact, viaPow);
        std::printf("\nDifference: %lld.\n", viaPow - exact);
    }
    return 0;
}
