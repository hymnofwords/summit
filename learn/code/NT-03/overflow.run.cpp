#include <bits/stdc++.h>
using namespace std;
// For each common modulus: the largest product of two residues, and which types hold it.
int main() {
    printf("| modulus m | largest product (m-1)^2 | fits in 32 bits? | fits in signed 64 bits? | fits in unsigned 64 bits? |\n|---:|---:|:---:|:---:|:---:|\n");
    struct Row { const char* name; unsigned long long m; };
    Row rows[] = {{"1000", 1000ULL}, {"998244353", 998244353ULL}, {"1000000007", 1000000007ULL}, {"2147483647", 2147483647ULL},
                  {"3000000019", 3000000019ULL}, {"1000000000000", 1000000000000ULL}, {"1000000000000000000", 1000000000000000000ULL}};
    for (auto r : rows) {
        unsigned __int128 sq = (unsigned __int128)(r.m - 1) * (r.m - 1);
        string s; unsigned __int128 t = sq; do { s += char('0' + (int)(t % 10)); t /= 10; } while (t); reverse(s.begin(), s.end());
        printf("| %s | %s | %s | %s | %s |\n", r.name, s.c_str(), sq <= 2147483647ULL ? "yes" : "no", sq <= 9223372036854775807ULL ? "yes" : "no", sq <= 18446744073709551615ULL ? "yes" : "no");
    }
}
