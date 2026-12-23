#include <bits/stdc++.h>
using namespace std;
// The geometric series for the duel, summed round by round, against the closed form a1*b2 / (a1*b2 + a2*b1 - a1*a2).
int main() {
    struct Q { int a1, b1, a2, b2; };
    printf("| a1/b1 | a2/b2 | sum of 3000 rounds | closed form |\n|---|---|---:|---:|\n");
    for (Q q : {Q{1, 2, 1, 2}, Q{1, 6, 1, 6}, Q{1, 3, 1, 2}, Q{99, 100, 98, 100}, Q{1, 100, 1, 99}}) {
        long double p = (long double)q.a1 / q.b1, r = (long double)q.a2 / q.b2, miss = (1 - p) * (1 - r), term = p, sum = 0;
        for (int i = 0; i < 3000; ++i) { sum += term; term *= miss; }
        long double closed = (long double)q.a1 * q.b2 / ((long double)q.a1 * q.b2 + (long double)q.a2 * q.b1 - (long double)q.a1 * q.a2);
        printf("| %d/%d | %d/%d | %.10Lf | %.10Lf |\n", q.a1, q.b1, q.a2, q.b2, sum, closed);
    }
}
