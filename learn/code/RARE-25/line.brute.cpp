// The textbook formula for the least-squares line.
#include <iomanip>
#include <iostream>

int main() {
    int n;
    std::cin >> n;
    long double sx = 0, sy = 0, sxx = 0, sxy = 0;
    for (int i = 0; i < n; ++i) {
        long double x, y;
        std::cin >> x >> y;
        sx += x, sy += y, sxx += x * x, sxy += x * y;
    }
    long double den = n * sxx - sx * sx;
    long double a = den != 0 ? (n * sxy - sx * sy) / den : 0;
    long double b = (sy - a * sx) / n;
    std::cout << std::fixed << std::setprecision(9) << double(a) << ' ' << double(b) << '\n';
}
