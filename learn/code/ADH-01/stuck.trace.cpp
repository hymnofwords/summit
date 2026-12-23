// Prints the traces for ADH-01.07. The input names the part:
//   sample   the sample 3 5 2 7 9 1: every stretch with its parity, then the count-the-opposite version
//   runs     the blocks of odd numbers and how many odd stretches each one gives
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string part;
    std::cin >> part;
    std::vector<long long> a = {3, 5, 2, 7, 9, 1};
    long long n = (long long)a.size();
    if (part == "sample") {
        long long even = 0, odd = 0;
        std::printf("| Start l | Stretches a[l..r] with an even product (r values) | With an odd product (r values) |\n|---:|---|---|\n");
        for (int l = 0; l < n; l++) {
            std::string ev, od;
            bool hasEven = false;
            for (int r = l; r < n; r++) {
                if (a[r] % 2 == 0) hasEven = true;
                std::string &s = hasEven ? ev : od;
                s += (s.empty() ? "" : " ") + std::to_string(r + 1);
                (hasEven ? even : odd)++;
            }
            std::printf("| %d | %s | %s |\n", l + 1, ev.empty() ? "none" : ev.c_str(), od.empty() ? "none" : od.c_str());
        }
        std::printf("\nEven: %lld. Odd: %lld. All stretches: %lld*%lld/2 = %lld.\n", even, odd, n, n + 1, n * (n + 1) / 2);
    } else if (part == "runs") {
        std::printf("| Block of odd numbers | Length L | Odd stretches inside: L(L+1)/2 |\n|---|---:|---:|\n");
        long long total = 0;
        for (long long i = 0; i < n;) {
            if (a[i] % 2 == 0) { i++; continue; }
            long long j = i;
            std::string vals;
            while (j < n && a[j] % 2 == 1) { vals += (vals.empty() ? "" : " ") + std::to_string(a[j]); j++; }
            long long L = j - i;
            total += L * (L + 1) / 2;
            std::printf("| %s | %lld | %lld |\n", vals.c_str(), L, L * (L + 1) / 2);
            i = j;
        }
        std::printf("\nOdd stretches: %lld. Even stretches: %lld - %lld = %lld.\n", total, n * (n + 1) / 2, total, n * (n + 1) / 2 - total);
    }
    return 0;
}
