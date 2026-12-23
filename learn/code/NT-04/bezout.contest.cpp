#include <iostream>
#include <utility>
using namespace std;
int main() {
    long long a, b;
    cin >> a >> b;
    // [region snippet]
    long long r0 = a, r1 = b, x0 = 1, x1 = 0;    // invariant: r_i = a*x_i (mod b)
    while (r1 != 0) {
        long long q = r0 / r1;
        r0 -= q * r1; swap(r0, r1);
        x0 -= q * x1; swap(x0, x1);
    }
    long long g = r0, step = b / g;
    long long x = (x0 % step + step) % step, y = (g - a * x) / b;
    // [endregion]
    cout << g << ' ' << x << ' ' << y << "\n";
}
