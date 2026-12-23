#include <bits/stdc++.h>
using namespace std;
// The inverse Ackermann function in numbers. A_0(j) = j + 1 and A_k(j) = A_{k-1} applied j + 1 times, starting from j.
// alpha(n) is the smallest k with A_k(1) >= n. The values A_k(1) grow unbelievably fast.
typedef unsigned __int128 u128;
int main() {
    auto A1 = [](u128 j) { return 2 * j + 1; };
    auto A2 = [](u128 j) { return ((u128)1 << (j + 1)) * (j + 1) - 1; };     // closed form for k = 2, valid while j is small
    printf("| k | A_k(1) | in words |\n|---:|---:|:---|\n");
    printf("| 0 | %d | A_0(1) = 1 + 1 |\n", 2);
    printf("| 1 | %d | A_1(1) = A_0 applied twice to 1 |\n", (int)A1(1));
    printf("| 2 | %d | A_2(1) = A_1 applied twice to 1 |\n", (int)A2(1));
    printf("| 3 | %d | A_3(1) = A_2 applied twice to 1 = A_2(7) |\n", (int)A2(A2(1)));
    printf("| 4 | more than 10^600 | A_4(1) = A_3(2047), a tower of doublings that no machine can write out |\n\n");
    printf("| number of cities n | alpha(n) |\n|---:|---:|\n");
    for (auto [label, n] : vector<pair<string, long double>>{{"2", 2}, {"3", 3}, {"7", 7}, {"1000", 1e3}, {"2047", 2047}, {"2048", 2048}, {"10^6", 1e6}, {"10^9", 1e9}, {"10^18", 1e18}, {"10^80 (atoms in the universe)", 1e80}}) {
        int k = n <= 2 ? 0 : n <= 3 ? 1 : n <= 7 ? 2 : n <= 2047 ? 3 : 4;
        printf("| %s | %d |\n", label.c_str(), k);
    }
}
