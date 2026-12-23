#include <iostream>
#include <string>
#include "strings.hpp"

// Count character comparisons on a hostile input: many a, pattern aaa...ab.
int main() {
    std::cout << "| n | m | naive comparisons | KMP comparisons |\n|---|---|---|---|\n";
    for (int n : {1000, 10000, 100000}) {
        int m = n / 2;
        std::string t(n, 'a'), p(m - 1, 'a');
        p += 'b';
        long long naive = 0;
        for (int i = 0; i + m <= n; ++i)
            for (int j = 0; j < m; ++j) {
                ++naive;
                if (t[i + j] != p[j]) break;
            }
        std::vector<int> pi = prefix_function(p);
        long long kmp = 0;
        for (int i = 0, k = 0; i < n; ++i) {
            while (true) {
                ++kmp;
                if (t[i] == p[k]) { ++k; break; }
                if (k == 0) break;
                k = pi[k - 1];
            }
        }
        std::cout << "| " << n << " | " << m << " | " << naive << " | " << kmp << " |\n";
    }
}
