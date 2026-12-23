#include <cstdlib>
#include <iostream>
#include <string>
// k-th smallest positive integer whose neighbouring digits differ by at least 2.
static bool fits(int prev, int d) { return prev == 10 || std::abs(prev - d) >= 2; }
int main() {
    long long k;
    std::cin >> k;
    static long long ways[21][11];
    for (int p = 0; p <= 10; ++p) ways[0][p] = 1;
    for (int len = 1; len <= 20; ++len)
        for (int p = 0; p <= 10; ++p)
            for (int d = 0; d <= 9; ++d)
                if (fits(p, d)) ways[len][p] += ways[len - 1][d];
    for (int len = 1; len <= 20; ++len)
        for (int first = 1; first <= 9; ++first) {
            if (k > ways[len - 1][first]) { k -= ways[len - 1][first]; continue; }
            std::string s(1, char('0' + first));
            int prev = first;
            for (int left = len - 1; left > 0; --left)
                for (int d = 0; d <= 9; ++d) {
                    if (!fits(prev, d)) continue;
                    if (k > ways[left - 1][d]) { k -= ways[left - 1][d]; continue; }
                    s += char('0' + d);
                    prev = d;
                    break;
                }
            std::cout << s << '\n';
            return 0;
        }
}
