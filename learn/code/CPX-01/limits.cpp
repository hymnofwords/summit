#include <bits/stdc++.h>
using namespace std;
enum Shape { SQRT_N, LINEAR, N_LOG_N, QUADRATIC, CUBIC, TWO_POWER, FACTORIAL };
long double stepsOf(Shape s, long double n) {
    switch (s) {
        case SQRT_N: return sqrtl(n); case LINEAR: return n; case N_LOG_N: return n * log2l(n);
        case QUADRATIC: return n * n; case CUBIC: return n * n * n; case TWO_POWER: return powl(2, n); case FACTORIAL: return tgammal(n + 1);
    }
    return 0;
}
long long largestN(Shape s, long double budget) {
    long long lo = 1, hi = 1000000000000000000LL;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (stepsOf(s, (long double)mid) <= budget) lo = mid; else hi = mid - 1;
    }
    return lo;
}
int main() {
    const pair<const char*, Shape> rows[] = {{"n!", FACTORIAL}, {"2^n", TWO_POWER}, {"n^3", CUBIC}, {"n^2", QUADRATIC}, {"n log n", N_LOG_N}, {"n", LINEAR}, {"sqrt n", SQRT_N}};
    cout << left << setw(10) << "shape" << right << setw(22) << "10^8 steps" << setw(22) << "10^9 steps" << "\n";
    for (auto [name, s] : rows) cout << left << setw(10) << name << right << setw(22) << largestN(s, 1e8L) << setw(22) << largestN(s, 1e9L) << "\n";
    cout << "\n(log n always fits: even n = 10^18 takes about 60 steps.)\n";
}
