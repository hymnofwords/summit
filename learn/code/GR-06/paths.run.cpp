#include <bits/stdc++.h>
using namespace std;
// A ladder of L stages, two towns per stage, every town linked to both towns of the next stage: 2^L routes from the start to the end.
int main() {
    printf("| stages L | true number of routes | in a 64-bit signed integer | modulo 998244353 |\n|---:|---:|---:|---:|\n");
    const long long MOD = 998244353;
    for (int L : {10, 20, 30, 31, 62, 63, 64, 100}) {
        // routes ending in a town of stage k: both towns of a stage always hold the same count
        long long wrapped = 1, mod = 1;
        unsigned long long exact = 1;
        for (int k = 1; k <= L; ++k) {
            wrapped = (long long)((unsigned long long)wrapped * 2ULL);   // wraps around like signed arithmetic does in practice
            mod = mod * 2 % MOD;
            if (k < 64) exact *= 2;
        }
        string truth = L < 64 ? to_string(exact) : (L == 64 ? "18446744073709551616" : "2^" + to_string(L));
        printf("| %d | %s | %lld | %lld |\n", L, truth.c_str(), wrapped, mod);
    }
}
