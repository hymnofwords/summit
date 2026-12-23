#include <cstdio>
#include <string>
#include "divide.hpp"
int main() {
    std::printf("| n | New number | List | Total | Each entry divides the total? |\n|---:|---:|---|---:|---|\n");
    for (int n = 3; n <= 7; ++n) {
        auto a = all_divide_the_sum(n);
        long long sum = 0;
        std::string list;
        for (auto x : a) { sum += x; list += (list.empty() ? "" : ", ") + std::to_string(x); }
        bool ok = true;
        for (auto x : a) ok &= sum % x == 0;
        std::string added = n == 3 ? "start" : std::to_string(a.back());
        std::printf("| %d | %s | %s | %lld | %s |\n", n, added.c_str(), list.c_str(), sum, ok ? "yes" : "no");
    }
    auto big = all_divide_the_sum(60);
    long long total = 0;
    for (auto x : big) total += x;
    std::printf("\nAt n = 60 the largest entry is %lld and the total is %lld.\n", big.back(), total);
}
