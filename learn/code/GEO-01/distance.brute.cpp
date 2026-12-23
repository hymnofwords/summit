#include <bits/stdc++.h>
using namespace std;
int main() {
    long double px, py, ax, ay, bx, by;
    cin >> px >> py >> ax >> ay >> bx >> by;
    long double lo = 0, hi = 1;
    auto f = [&](long double t) { return hypotl(ax + (bx - ax) * t - px, ay + (by - ay) * t - py); };
    for (int i = 0; i < 200; ++i) {
        long double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2; else lo = m1;
    }
    printf("%.9Lf\n", f(lo));
}
