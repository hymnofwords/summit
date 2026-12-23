// Each row runs a deliberately broken variant on a tiny input and compares it with the truth.
#include <iostream>
#include <string>
#include <vector>
#include "sevens.hpp"
#include "distinct.hpp"
#include "zeros.hpp"
#include "residue.hpp"
#include "neighbours.hpp"
static long long go(const std::vector<int>& a, std::vector<std::vector<long long>>& memo, int pos, int used, bool tight, int k, int mode) {
    if (pos == (int)a.size()) return used == k;
    bool use = mode == 1 ? true : !tight;  // mode 1: memoise tight states too
    if (use && memo[pos][used] != -1) return memo[pos][used];
    int top = tight ? a[pos] : 9;
    long long t = 0;
    for (int d = 0; d < (mode == 2 && tight ? top : top + 1); ++d)  // mode 2: strict at the limit
        t += go(a, memo, pos + 1, used + (d == 7), mode == 3 ? tight : tight && d == top, k, mode);
    if (use) memo[pos][used] = t;
    return t;
}
static long long broken(long long n, int k, int mode) {
    auto a = digits_of(n);
    std::vector<std::vector<long long>> memo(a.size(), std::vector<long long>(a.size() + 1, -1));
    return go(a, memo, 0, 0, true, k, mode);
}
int main() {
    std::cout << "| Slip | Input | Broken | Correct |\n|---|---|---:|---:|\n";
    for (int mode : {1, 2, 3}) {
        const char* name = mode == 1 ? "memoise tight states" : mode == 2 ? "loop stops below the limit digit" : "tight never cleared";
        long long n = 0;
        for (n = 0; n < 3000; ++n) if (broken(n, 1, mode) != count_sevens(n, 1)) break;
        std::cout << "| " << name << " | n = " << n << ", one 7 | " << broken(n, 1, mode) << " | " << count_sevens(n, 1) << " |\n";
    }
    std::cout << "| f(b) − f(a) | [7, 9], one 7 | " << count_sevens(9, 1) - count_sevens(7, 1) << " | "
              << count_sevens(9, 1) - count_sevens(6, 1) << " |\n";
    // zeros counted while still padding
    long long bad = 0;
    for (int x = 0; x <= 10; ++x) { std::string s = std::to_string(x); s = std::string(2 - s.size(), '0') + s; for (char c : s) bad += c == '0'; }
    std::cout << "| padding zeros counted as written | n = 10 | " << bad << " | " << Zeros(10).count() << " |\n";
    long long distinct_bad = 0;
    for (int x = 0; x <= 10; ++x) { std::string s = std::to_string(x); s = std::string(2 - s.size(), '0') + s; distinct_bad += s[0] != s[1]; }
    std::cout << "| padding zeros treated as digits | n = 10, no repeats | " << distinct_bad << " | " << Distinct(10).go(0, 0, true) << " |\n";
    // digit d not multiplied by the number of completions
    long long sum_bad = 0, sum_ok = 0;
    for (int tens = 0; tens <= 2; ++tens) {
        int c = 0; long long units = 0;
        for (int u = 0; u <= (tens == 2 ? 5 : 9); ++u) if ((tens + u) % 3 == 0) { ++c; units += u; sum_ok += 10 * tens + u; }
        sum_bad += 10 * tens + units;
    }
    std::cout << "| digit weight added once, not once per completion | n = 25, D = 3 | " << sum_bad << " | " << sum_ok << " |\n";
}
